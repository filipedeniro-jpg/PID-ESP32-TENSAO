---
trigger: always_on
---

# Regra: Proibição Absoluta do Uso de LaTeX em Respostas do Chat

### 1. Diretriz Universal
- **PROIBIDO USO DE LATEX OU SÍMBOLOS MATEMÁTICOS DE SINTAXE (`$`, `$$`, `\text{}`, `\Omega`, `\times`)**: O agente está **ESTRITAMENTE PROIBIDO** de utilizar formatação LaTeX ou símbolos delimitados por cifrão (`$`) nas mensagens de texto do chat.
- **MOTIVO**: Essa formatação prejudica a leitura e a compreensão do usuário.

### 2. Padrão Obrigatorio de Substituição de Texto Limpo

- **Unidades de Medida e Valores**:
  - Escreva sempre em texto simples (ex: `10 kOhms`, `2,2 kOhms`, `500 mA`, `4,2 Volts`, `3,3 Volts`, `1,65 Volts`).
  - NUNCA escreva `$10\text{ k}\Omega$`, `$4,2\text{ V}$` ou `$500\text{ mA}$`.

- **Expressões e Fórmulas Matemáticas**:
  - Escreva todas as fórmulas usando texto simples e símbolos normais de teclado (ex: `Tensao_Saida = 12 * (2,2 / (10 + 2,2)) = 2,16 Volts`).
  - NUNCA use `\frac{}{}`, `\times` ou blocos delimitados por cifrão `$$`.

- **Variáveis de Código e Nome de Componentes**:
  - Use texto normal ou destaque simples com crases se for código (ex: `VOUT`, `GND`, `GPIO 1`, `RDS(on)`).
