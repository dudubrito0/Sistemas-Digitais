# Sistema de Transmissão e Recepção de Vídeo em Tempo Real via UDP

Aplicação desenvolvida em **C++** para captura de fluxo de vídeo a partir de uma fonte única, armazenamento simultâneo em arquivo local (`.mp4`) e transmissão em tempo real via rede (UDP) para um destinatário, acompanhada de uma aplicação receptora com monitoramento de métricas de desempenho.

---

## Arquitetura das Pipelines

```text
┌────────────────────────────────────────────────────────────────────────────┐
│                     APLICAÇÃO TRANSMISSORA (Transmissor.cpp)               │
│                                                                            │
│   ┌──────────────┐      ┌──────────────────────────────┐                   │
│   │ Fonte Única  │─────▶│        Loop Principal        │                   │
│   │   (Webcam)   │      │  (Captura frame por frame)   │                   │
│   └──────────────┘      └──────┬────────────────┬──────┘                   │
│                                │                │                          │
│                 (Simultâneo 1) │                │ (Simultâneo 2 - Pipe)    │
│                                ▼                ▼                          │
│                     ┌────────────────┐   ┌──────────────┐                  │
│                     │  VideoWriter   │   │    FFmpeg    │                  │
│                     │ (Grava MP4 no  │   │  (Codifica   │                  │
│                     │  disco local)  │   │  H.264/UDP)  │                  │
│                     └────────────────┘   └──────┬───────┘                  │
└─────────────────────────────────────────────────┼──────────────────────────┘
                                                  │
                                           Rede (UDP / IP)
                                           Porta (ex: 5000)
                                                  │
┌─────────────────────────────────────────────────┼──────────────────────────┐
│                     APLICAÇÃO RECEPTORA (Receptor.cpp)                     │
│                                                 ▼                          │
│   ┌───────────────────────────┐      ┌──────────────────────────┐          │
│   │   VideoCapture (UDP)      │─────▶│  Cálculo de Estatísticas │          │
│   │ (Recebe e decodifica H264)│      │  (FPS Real e Fluxo kbps) │          │
│   └───────────────────────────┘      └────────────┬─────────────┘          │
│                                                   │                        │
│                                                   ▼                        │
│                                      ┌──────────────────────────┐          │
│                                      │   Janela de Reprodução   │          │
│                                      │  (Exibe vídeo + métricas │          │
│                                      │   e encerra com Q/ESC)   │          │
│                                      └──────────────────────────┘          │
└────────────────────────────────────────────────────────────────────────────┘
