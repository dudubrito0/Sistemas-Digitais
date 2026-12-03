#include <iostream>
#include <string>
#include <chrono>
#include <cstdio>
#include <opencv2/opencv.hpp>

int main() {
    int porta = 5000;
    std::string entrada;

    // 1. Configuração única e direta
    std::cout << "=== RECEPTOR DE VIDEO ===\n";
    std::cout << "Porta UDP para escutar (Enter = 5000): ";
    std::getline(std::cin, entrada);
    if (!entrada.empty()) porta = std::stoi(entrada);

    std::string url = "udp://0.0.0.0:" + std::to_string(porta) + "?overrun_nonfatal=1&fifo_size=50000000";

    std::cout << "Aguardando video na porta " << porta << "... (Pressione 'Q' na janela para sair)\n";

    cv::VideoCapture cap(url, cv::CAP_FFMPEG);
    if (!cap.isOpened()) {
        std::cerr << "Erro ao abrir a porta UDP.\n";
        return 1;
    }

    cv::Mat frame;
    int quadros = 0;
    size_t bytes = 0;
    double fps = 0.0, kbps = 0.0;
    auto inicio = std::chrono::steady_clock::now();

    // 2. Loop de recepção, medição e exibição
    while (cap.read(frame) && !frame.empty()) {
        quadros++;
        bytes += frame.total() * frame.elemSize();

        // Calcula FPS e fluxo de dados a cada 1 segundo
        double segundos = std::chrono::duration<double>(std::chrono::steady_clock::now() - inicio).count();
        if (segundos >= 1.0) {
            fps = quadros / segundos;
            kbps = (bytes * 8.0) / (segundos * 1000.0);
            quadros = 0;
            bytes = 0;
            inicio = std::chrono::steady_clock::now();
        }

        // Escreve FPS e Fluxo direto no canto superior do vídeo
        char info[100];
        std::snprintf(info, sizeof(info), "FPS: %.1f | Fluxo: %.0f kbps", fps, kbps);
        cv::putText(frame, info, cv::Point(15, 30), cv::FONT_HERSHEY_SIMPLEX, 0.7, cv::Scalar(0, 255, 0), 2);

        cv::imshow("Receptor (Q para sair)", frame);

        int tecla = cv::waitKey(1) & 0xFF;
        if (tecla == 'q' || tecla == 'Q' || tecla == 27) break;
    }

    // 3. Encerramento seguro
    cap.release();
    cv::destroyAllWindows();

    std::cout << "Receptor encerrado com sucesso.\n";
    return 0;
}