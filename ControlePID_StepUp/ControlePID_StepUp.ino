/* =================================================================================
 * CONFIGURAÇÕES DA PLACA NA IDE ARDUINO (ESP32-C3)
 * =================================================================================
 * Placa / Board:                 "ESP32C3 Dev Module" (ou "NVS ESP32-C3 Supermini")
 * CPU Frequency:                "160MHz (WiFi/BT)"
 * Core Debug Level:             "None"
 * Erase All Flash Before Upload:"Disabled"
 * Flash Frequency:              "80MHz"
 * Flash Mode:                   "QIO"
 * Flash Size:                   "4MB (32Mb)"
 * USB CDC On Boot:              "Enabled" (Importante para ver a Serial no Supermini)
 * Upload Speed:                 "921600"
 * =================================================================================
 */

// Inclusao das bibliotecas nativas do Arduino
#include <Arduino.h>

// Definicao dos Pinos de Hardware
const int PINO_PWM_MOSFET = 4; // GPIO 4 conectado ao Gate do MOSFET Canal N
const int PINO_ADC_LEITURA = 1; // GPIO 1 conectado ao meio do divisor 22k + 1k

// Configuracoes do PWM (LEDC nativo do ESP32)
const int CANAL_PWM = 0; // Canal 0 do gerador PWM
const int FREQUENCIA_PWM = 30000; // Frequencia de 30 kHz para o Step-Up
const int RESOLUCAO_PWM = 8; // Resolucao de 8 bits (Valores de PWM entre 0 e 255)
const int PWM_MAXIMO = 180; // Trava de seguranca (Maximo 70% de duty cycle para evitar saturacao do indutor)

// Fator de conversao do Divisor de Tensao (22k + 1k) calibrado com precisao multi-ponto (5V, 9V, 12V)
const float FATOR_DIVISOR = 20.88;

// Variaveis de Controle PID sintonizadas para estabilidade perfeita com capacitor eletrolitico
float setpoint_tensao = 12.0; // Tensao Inicial Desejada de 12.0 Volts
float Kp = 1.2; // Ganho Proporcional suave ideal
float Ki = 0.5; // Ganho Integral para eliminacao do erro residual
float Kd = 0.1; // Ganho Derivativo leve

// Variaveis internas do loop PID
float erro_atual = 0.0;
float erro_anterior = 0.0;
float soma_integral = 0.0;
float duty_cycle_pwm = 0.0;

// Controle de tempo de amostragem no modo normal (10 ms)
unsigned long tempo_anterior = 0;
const int INTERVALO_AMOSTRAGEM_MS = 10; // 10 milissegundos

// String para acumular os comandos recebidos pela Serial
String comando_serial = "";

// Funcao para processar comandos de texto enviados pelo usuario no Monitor Serial
void processarComandoSerial(String cmd) {
  cmd.trim();
  if (cmd.length() == 0) return;

  char tipo = cmd.charAt(0);
  float valor = cmd.substring(1).toFloat();

  if (tipo == 'V' || tipo == 'v') {
    setpoint_tensao = valor;
  } else if (tipo == 'P' || tipo == 'p') {
    Kp = valor;
  } else if (tipo == 'I' || tipo == 'i') {
    Ki = valor;
  } else if (tipo == 'D' || tipo == 'd') {
    Kd = valor;
  }
}

void setup() {
  Serial.begin(115200);

  // Configura a resolucao do leitor analogico ADC do ESP32-C3 para 12 bits (0 a 4095)
  analogReadResolution(12);

  // Configura o gerador de PWM nativo no GPIO 4
  ledcSetup(CANAL_PWM, FREQUENCIA_PWM, RESOLUCAO_PWM);
  ledcAttachPin(PINO_PWM_MOSFET, CANAL_PWM);
  ledcWrite(CANAL_PWM, 0);
}

void loop() {
  // Leitura de comandos via Serial
  while (Serial.available() > 0) {
    char c = Serial.read();
    if (c == '\n' || c == '\r') {
      if (comando_serial.length() > 0) {
        processarComandoSerial(comando_serial);
        comando_serial = "";
      }
    } else {
      comando_serial += c;
    }
  }

  // Loop PID (10 ms)
  unsigned long tempo_atual = millis();
  if (tempo_atual - tempo_anterior >= INTERVALO_AMOSTRAGEM_MS) {
    tempo_anterior = tempo_atual;

    // Leitura Analogica com Filtro Exponencial EMA (Exponential Moving Average)
    long soma_adc = 0;
    for (int i = 0; i < 10; i++) {
      soma_adc += analogRead(PINO_ADC_LEITURA);
    }
    float leitura_instantanio = soma_adc / 10.0;
    
    // Filtro EMA: 80% do valor anterior + 20% do valor novo (suaviza oscilacoes)
    static float leitura_raw_adc = 0.0;
    if (leitura_raw_adc == 0.0) leitura_raw_adc = leitura_instantanio;
    leitura_raw_adc = (0.8 * leitura_raw_adc) + (0.2 * leitura_instantanio);

    float tensao_pino_adc = (leitura_raw_adc / 4095.0) * 3.3;
    float tensao_saida_real = tensao_pino_adc * FATOR_DIVISOR;

    // Calculo do Erro PID
    erro_atual = setpoint_tensao - tensao_saida_real;

    float termo_P = Kp * erro_atual;

    soma_integral += erro_atual * (INTERVALO_AMOSTRAGEM_MS / 1000.0);
    if (soma_integral > 50.0) soma_integral = 50.0;
    if (soma_integral < -50.0) soma_integral = -50.0;
    float termo_I = Ki * soma_integral;

    float derivada = (erro_atual - erro_anterior) / (INTERVALO_AMOSTRAGEM_MS / 1000.0);
    float termo_D = Kd * derivada;
    erro_anterior = erro_atual;

    // Saida continua regulada via PID
    duty_cycle_pwm = termo_P + termo_I + termo_D;

    // Limites de operacao continua do PWM (Entre 0 e 150)
    if (duty_cycle_pwm > 150) duty_cycle_pwm = 150;
    if (duty_cycle_pwm < 0) duty_cycle_pwm = 0;

    // Aplica a saida PWM regulada pelo algoritmo PID
    ledcWrite(CANAL_PWM, (int)duty_cycle_pwm);

    // Impressao formatada para o Serial Plotter
    Serial.print("Setpoint:");
    Serial.print(setpoint_tensao);
    Serial.print(",");
    Serial.print("Tensao_Saida:");
    Serial.print(tensao_saida_real);
    Serial.print(",");
    Serial.print("PWM_Aplicado:");
    Serial.println(duty_cycle_pwm);
  }
}
