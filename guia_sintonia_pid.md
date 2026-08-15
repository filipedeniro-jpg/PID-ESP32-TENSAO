# Guia Prático de Sintonia PID (Tuning Guide)

Este guia ensina a analisar o gráfico do Serial Plotter e ajustar os valores do PID (Kp, Ki, Kd) em tempo real via Monitor Serial/Serial Plotter.

---

## 🕹️ Comandos Rápidos no Monitor Serial / Serial Plotter

Digite o comando na caixa de envio de texto (`Type Message`) e aperte **Enter**:

- `V12` -> Define a tensão de saída alvo para **12 Volts** (SetPoint).
- `P3` -> Ajusta o ganho Proporcional (Kp) para **3.0**.
- `I0.8` -> Ajusta o ganho Integral (Ki) para **0.8**.
- `D0.2` -> Ajusta o ganho Derivativo (Kd) para **0.2**.

---

## 📊 Matriz de Análise Visual e Diagnóstico

### 1. Ajuste do Kp (Proporcional - Reação Instantânea)
- **Como testar:** Zere o Ki e Kd (`I0` e `D0`). Aumente o Kp gradativamente (`P0.5`, `P1`, `P2`, `P4`...).
- **Sintoma de Kp Fraco:** Tensão demora muito a subir.
- **Sintoma de Kp Forte:** O gráfico vira uma onda triangular oscilando sem parar.
- **Regra de Ouro:** Encontre o Kp que faz o gráfico oscilar e **divida esse valor por 2**.

---

### 2. Ajuste do Ki (Integral - Corretor de Erro Residual / Offset)
- **Como testar:** Com o Kp ajustado, observe se a tensão estabilizou em uma linha reta abaixo do alvo (ex: travou em 9,6V quando o alvo era 12V).
- **Diagnóstico:** Essa diferença constante é o *Erro em Regime Permanente*.
- **Ação:** Aumente o Ki de pouco em pouco (`I0.1`, `I0.3`, `I0.8`, `I1.5`).
- **Resultado Esperado:** A linha do gráfico começará a "escorregar" para cima até colar exatamente na linha dos 12 Volts.

---

### 3. Ajuste do Kd (Derivativo - O Freio Amortecedor)
- **Como testar:** Observe se ao mudar o SetPoint a tensão dá um "pico" acima do alvo (ex: sobe até 14V antes de cair para 12V - chamado de *Overshoot*).
- **Diagnóstico:** O sistema está subindo rápido demais e passando do ponto.
- **Ação:** Aumente o Kd levemente (`D0.1`, `D0.3`, `D0.5`).
- **Resultado Esperado:** O Kd atua como um freio hidráulico, amortecendo a subida e fazendo a tensão chegar suave aos 12 Volts sem ultrapassar.

---

## 🛠️ Resumo de Tomada de Decisão

| O que você vê no Gráfico | Causa Técnica | Comando a Enviar no Serial |
| :--- | :--- | :--- |
| Subida muito lenta | Kp baixo | Aumentar Kp (ex: `P3`) |
| Oscilação triangular constante | Kp muito alto | Reduzir Kp pela metade (ex: `P1.5`) |
| Linha reta travada abaixo dos 12V | Falta acumulador Integral | Aumentar Ki (ex: `I0.8`) |
| Pico acima de 12V antes de estabilizar | Falta amortecimento | Aumentar Kd (ex: `D0.2`) |
