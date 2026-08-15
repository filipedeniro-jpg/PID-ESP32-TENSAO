# Mapa do Projeto - Controle PID ESP32 & Step-Up

## 📚 Stack e Dependências Principais
- **Microcontrolador / Firmware**: ESP32-C3 Supermini (C++ / Arduino IDE)
- **Hardware Periférico**: Módulo Step-Up (MT3608), MOSFET Canal N (sucata), Divisor de Tensão (22k + 1k)
- **Interface / Visualização**: Serial Plotter & Monitor Serial da IDE do Arduino (115200 baud)

---

## 📟 Firmware Embarcado (`/ControlePID_StepUp`)

- [ControlePID_StepUp.ino](file:///d:/Documentos/Controle%20PID%20ESP32/ControlePID_StepUp/ControlePID_StepUp.ino#L1-L150) - **[FIRMWARE]** Código principal de controle PID e amostragem do ESP32-C3
  - [Cabeçalho IDE Arduino](file:///d:/Documentos/Controle%20PID%20ESP32/ControlePID_StepUp/ControlePID_StepUp.ino#L1-L14) - Configurações recomendadas da placa
  - [Configuração de Pinos & Ganhos PID](file:///d:/Documentos/Controle%20PID%20ESP32/ControlePID_StepUp/ControlePID_StepUp.ino#L20-L40) - Atribuição do GPIO 4 (PWM), GPIO 1 (ADC) e constantes Kp, Ki, Kd
  - [processarComandoSerial()](file:///d:/Documentos/Controle%20PID%20ESP32/ControlePID_StepUp/ControlePID_StepUp.ino#L50-L75) - Processador de comandos via Serial em tempo real (V, P, I, D)
  - [setup()](file:///d:/Documentos/Controle%20PID%20ESP32/ControlePID_StepUp/ControlePID_StepUp.ino#L77-L87) - Inicialização de hardware, ADC 12-bit e gerador PWM LEDC (30 kHz)
  - [loop()](file:///d:/Documentos/Controle%20PID%20ESP32/ControlePID_StepUp/ControlePID_StepUp.ino#L89-L151) - Loop de amostragem rápida (10ms), regulação contínua PID e saída Serial Plotter

---

## 📄 Documentação Técnica e Guias de Hardware

- [README.md](file:///d:/Documentos/Controle%20PID%20ESP32/README.md#L1-L30) - **[APRESENTAÇÃO]** Apresentação do projeto e link para histórico de versões
- [CHANGELOG.md](file:///d:/Documentos/Controle%20PID%20ESP32/CHANGELOG.md#L1-L25) - **[HISTÓRICO]** Histórico de versões e alterações acumuladas
- [modificacao_hardware_stepup.md](file:///d:/Documentos/Controle%20PID%20ESP32/modificacao_hardware_stepup.md#L1-L60) - **[GUIA HARDWARE]** Passo a passo de soldagem e conexão do MOSFET externo no Step-Up
- [guia_sintonia_pid.md](file:///d:/Documentos/Controle%20PID%20ESP32/guia_sintonia_pid.md#L1-L50) - **[GUIA PID]** Manual prático de análise gráfica e comandos via Serial (Kp, Ki, Kd)
- [git_manager.bat](file:///d:/Documentos/Controle%20PID%20ESP32/git_manager.bat) - **[SCRIPT GIT]** Script interativo para commit e push do repositório
