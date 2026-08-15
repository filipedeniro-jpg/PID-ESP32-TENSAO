# Guia de Modificação de Hardware: Step-Up MT3608 com ESP32-C3

Este documento serve como guia detalhado de hardware para substituir o chip queimado de um módulo Step-Up pelo microcontrolador ESP32-C3 Supermini e um MOSFET de sucata.

---

## 1. Contagem Exata de Pontos de Solda na Placa Step-Up (Total: 6 Pontos)

Para fazer toda a modificação na placa do Step-Up sem complicação, você fará exatamente **6 pontos de solda** nos componentes grandes:

| Nº do Ponto | Local na Placa Step-Up | O que é soldado aqui? |
| :--- | :--- | :--- |
| **Ponto 1** | **Perninha do Indutor** (Lado do Diodo) | DRENO do MOSFET (Aba/Pino do meio do MOSFET). |
| **Ponto 2** | **Terminal VIN+** (Entrada Positiva) | Fio que alimenta o pino **5V** do ESP32-C3. |
| **Ponto 3** | **Terminal GND** (Terra Geral) | Perninha **SOURCE** do MOSFET + Fio do **GND** do ESP32-C3. |
| **Ponto 4** | **Terminal VOUT+** (Saída Positiva) | Uma perninha do Resistor de **22k Ohms**. |
| **Ponto 5** | **Junção Externa Resistor 22k + 1k** | Ponto fora da placa onde o **22k** junta com o **1k** -> Fio para **GPIO 1** do ESP32-C3. |
| **Ponto 6** | **Outra perninha do Resistor 1k** | Soldada no **GND** (pode ser junto no Ponto 3). |

---

## 2. Ligações nos Pinos do ESP32-C3 Supermini (Total: 4 Fios)

No microcontrolador ESP32-C3 Supermini, você só precisará conectar **4 fios**:

1. **Pino 5V:** Fio vindo do terminal **VIN+** da placa.
2. **Pino GND:** Fio vindo do terminal **GND** da placa.
3. **Pino GPIO 4:** Fio vindo do **GATE** (pino esquerdo) do MOSFET.
4. **Pino GPIO 1:** Fio vindo da **Junção dos Resistores de 22k e 1k**.

---

## 3. Circuito do Divisor de Tensão de Segurança (22k + 1k)

```
Terminal VOUT+ (Saída Elevada)
        │
       ┌┴┐
       │ │ Resistor de 22 kOhms (Vermelho - Vermelho - Laranja)
       └┬┘
        ├───────────────> Para o pino GPIO 1 do ESP32-C3 (Máximo 1,04V a 24V)
       ┌┴┐
       │ │ Resistor de 1 kOhm (Marrom - Preto - Vermelho)
       └┬┘
        │
Terminal GND (Terra)
```
