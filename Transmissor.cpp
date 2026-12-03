#include <iostream>
#include <string>
#include <cstdio>
#include <opencv2/opencv.hpp>

#ifdef _WIN32
    #define POPEN(cmd) _popen(cmd, "wb")
    #define PCLOSE _pclose
#else
    #define POPEN(cmd) popen(cmd, "w")
    #define PCLOSE pclose
#endif

int main() {
    std::string ip = "127.0.0.1";
    int porta = 5000;
    int largura = 640, altura = 480;
    double fps = 30.0;
    std::string entrada;

    // 1. Apenas as configurações essenciais
    std::cout << "=== TRANSMISSOR DE VIDEO ===\n";

    std::cout << "IP de destino (Enter = 127.0.0.1): ";
    std::getline(std::cin, entrada);
    if (!entrada.empty()) ip = entrada;

    std::cout << "Porta UDP (Enter = 5000): ";
    std::getline(std::cin, entrada);
    if (!entrada.empty()) porta = std::stoi(entrada);

    // Parâmetro de Qualidade 1: Resolução
    std::cout << "Qualidade [1 = 640x480 | 2 = 1280x720] (Enter = 1): ";
    std::getline(std::cin, entrada);
    if (entrada == "2") { largura = 1280; altura = 720; }

    // Parâmetro de Qualidade 2: FPS
    std::cout << "FPS [15 ou 30] (Enter = 30): ";
    std::getline(std::cin, entrada);
    if (!entrada.empty()) fps = std::stod(entrada);

    // Bitrate ajustado automaticamente pela resolução
    std::string bitrate = (largura == 1280) ? "2000k" : "800k";

    // 2. Abre a webcam padrão
    cv::VideoCapture cap(0, cv::CAP_DSHOW);
    if (!cap.isOpened()) {
        std::cerr << "Erro ao abrir a webcam.\n";
        return 1;
    }
    cap.set(cv::CAP_PROP_FRAME_WIDTH, largura);
    cap.set(cv::CAP_PROP_FRAME_HEIGHT, altura);
    cap.set(cv::CAP_PROP_FPS, fps);

    int w = (int)cap.get(cv::CAP_PROP_FRAME_WIDTH);
    int h = (int)cap.get(cv::CAP_PROP_FRAME_HEIGHT);

    // 3. Prepara gravação local e transmissão FFmpeg
    cv::VideoWriter arquivo("video_gravado.mp4", cv::VideoWriter::fourcc('m','p','4','v'), fps, cv::Size(w, h));

    std::string cmd = "ffmpeg -y -f rawvideo -pix_fmt bgr24 -s " + std::to_string(w) + "x" + std::to_string(h) +
                      " -r " + std::to_string(fps) + " -i - -c:v libx264 -preset ultrafast -tune zerolatency " +
                      "-b:v " + bitrate + " -f mpegts udp://" + ip + ":" + std::to_string(porta);

    FILE* stream = POPEN(cmd.c_str());
    if (!stream) {
        std::cerr << "Erro ao iniciar o FFmpeg.\n";
        return 1;
    }

    std::cout << "\nTransmitindo e gravando... Pressione 'Q' na janela do video para sair.\n";

    cv::Mat frame;
    while (cap.read(frame) && !frame.empty()) {
        cv::resize(frame, frame, cv::Size(w, h));

        arquivo.write(frame);                                          // Salva no arquivo
        fwrite(frame.data, 1, frame.total() * frame.elemSize(), stream); // Envia pela rede

        cv::imshow("Transmissor (Q para sair)", frame);
        if ((cv::waitKey(1) & 0xFF) == 'q') break;
    }

    // 4. Encerramento seguro (garante que o MP4 funcione depois)
    cap.release();
    arquivo.release();
    PCLOSE(stream);
    cv::destroyAllWindows();

    std::cout << "Finalizado! Video salvo em 'video_gravado.mp4'.\n";
    return 0;
}