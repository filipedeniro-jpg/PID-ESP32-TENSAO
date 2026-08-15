# [1.0.0] - 15/08/2026 12:35

### Adicionado
- **Firmware de Controle PID para Step-Up (`ControlePID_StepUp.ino`)**:
  - Geração de sinal PWM nativo de alta frequência (30 kHz) no GPIO 4 usando LEDC do ESP32-C3.
  - Leitura e amostragem de alta resolução (12 bits) no GPIO 1 via divisor de tensão 22k/1k.
  - Filtro exponencial EMA (Exponential Moving Average) para atenuação de ruído analógico.
  - Controle em malha fechada PID com ganhos sintonizados (`Kp = 1.2`, `Ki = 0.5`, `Kd = 0.1`) e inicialização em 12,0V.
  - Interface serial interativa em tempo real com suporte a comandos (`V`, `P`, `I`, `D`) e saída formatada para o Serial Plotter da IDE Arduino.
- **Documentação de Engenharia e Guias de Hardware**:
  - `modificacao_hardware_stepup.md`: Guia completo de substituição do CI MT3608 danificado por MOSFET Canal N externo de sucata e divisor de proteção.
  - `guia_sintonia_pid.md`: Metodologia prática de sintonia e diagnóstico visual de curvas no Serial Plotter.
  - `MAPA_DO_PROJETO.md`: Arquitetura estrutural e referências de linhas de código.
- **Ferramental e Versionamento**:
  - `git_manager.bat`: Script interativo automatizado para backup, branches, commits e sincronização no GitHub.
