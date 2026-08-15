# Controle PID de Tensão com ESP32-C3 e Conversor Step-Up

Sistema de controle em malha fechada digital (PID) desenvolvido para microcontrolador **ESP32-C3 Supermini**, operando na regulação dinâmica de tensão com conversor Boost / Step-Up modificado por MOSFET de potência externo.

---

## 📌 Versão Atual
**Versão Atual:** `v1.0.0`

Consulte o histórico completo de edições no [CHANGELOG.md](CHANGELOG.md).

---

## 🛠️ Recursos do Projeto
- **PWM em 30 kHz**: Chaveamento de alta eficiência no GPIO 4 via módulo LEDC do ESP32-C3.
- **Divisor de Tensão de Precisão**: Leitura no GPIO 1 com divisor 22k + 1k calibrado.
- **Filtro Exponencial EMA**: Redução de ruído amostral na leitura do ADC de 12 bits.
- **Sintonia Fina PID**: Ganhos ajustados para regulação rápida e sem sobre-sinal.
- **Comunicação Serial em Tempo Real**: Sintonia dinâmica de ganhos e setpoint pelo Monitor Serial e Serial Plotter.
- **Script Gerenciador Git**: Ferramenta `git_manager.bat` para controle de versões e backups.

---

## 📚 Documentações do Repositório
- [Mapa Estrutural do Projeto](MAPA_DO_PROJETO.md)
- [Guia de Modificação de Hardware](modificacao_hardware_stepup.md)
- [Manual de Sintonia PID](guia_sintonia_pid.md)
- [Histórico de Mudanças](CHANGELOG.md)
