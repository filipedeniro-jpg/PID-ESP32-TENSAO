---
trigger: always_on
---

# Regra: Padrão de Idioma (pt-BR), Formatação de Dados e Sistema Internacional de Unidades (SI / ABNT)

Esta é uma regra universal obrigatória para o projeto **Controle PID ESP32** (Web & Embarcado).

---

### 1. Nomenclatura Estrita de Arquivos e Código em Português do Brasil (pt-BR)
- **NOMES DE ARQUIVOS E COMPONENTES EM PORTUGUÊS**: Toda criação de novo arquivo (`.tsx`, `.ts`, `.js`, `.cpp`, `.h`, `.ino`, etc.) DEVE ter seu nome obrigatoriamente em **Português do Brasil (pt-BR)**.
  - *Exemplo de Nomes de Arquivos Corretos:* `PainelControlePID.tsx`, `GerenciadorPID.cpp`, `LeituraSensor.h`, `ServicoConexao.ts`.
- **Nomes de Código**: Variáveis, funções, métodos, classes, interfaces, tipos, constantes, parâmetros, logs e mensagens de erro DEVEM ser nomeados em **pt-BR**.
- **Exceção Única de Sintaxe**: Apenas palavras-chave nativas da linguagem/framework (`useEffect`, `useState`, `props`, `className`, `function`, `class`, `return`, `onClick`) ou bibliotecas de terceiros são mantidas na sintaxe original.

---

### 2. Padrão Estrito de Formatação BR & Sistema Internacional (SI / ABNT)

1. **Formato de Datas**:
   - Padrão **`DD/MM/AAAA`** (ex: `15/08/2026`).
   - Com horário: **`DD/MM/AAAA HH:mm:ss`** (ex: `15/08/2026 14:30:00`).

2. **Separadores Numéricos e Decimais (Norma ABNT NBR 5891 / ISO 80000)**:
   - **Separador Decimal**: Utilizar obrigatoriamente a **vírgula (`,`)** na interface do usuário para separar a parte inteira da parte decimal.
   - **Separador de Milhar**: Utilizar o **ponto (`.`)** para agrupar milhares (ex: `1.500,50`).

3. **Supressão de Zeros Desnecessários**:
   - **Sem Decimais em Números Inteiros**: Se o valor for um número inteiro exato, NUNCA exibir decimal nem zeros à direita (`.00` ou `,00`). Debe ser formatado limpo como número inteiro.

4. **Unidades de Medida Oficiais do Sistema Internacional (SI / ABNT NBR ISO 80000)**:
   - **Tensão Elétrica**: `V` (Volts), `mV` (Milivolts).
   - **Corrente Elétrica**: `A` (Ampères), `mA` (Miliampères).
   - **Temperatura**: `°C` (Graus Celsius).
   - **Frequência / Ciclo PWM**: `Hz` (Hertz), `%` (Duty cycle / Porcentagem de saída do PID).
   - **Tempo**: `s` (Segundos), `ms` (Milissegundos), `min` (Minutos), `h` (Horas).

---

### 3. Comentários Frequentes e Didáticos
- **Comentários de Linha/Bloco**: No microcontrolador ESP32 e na interface Web, todas as funções, cálculos de erro PID, rotinas de interrupção e chamadas de rede devem ter comentários explicativos em pt-BR.
