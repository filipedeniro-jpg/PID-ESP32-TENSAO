---
trigger: always_on
---

# Regra: Desenvolvimento Embarcado ESP32 / C++

### Mapeamento e Arquitetura:
1. **Isolamento de Arquivos**: Procure em qual arquivo `.cpp` ou `.h` a função está isolada antes de editar. Nunca assuma que todo o código está concentrado no `main.cpp` ou no arquivo principal.
2. **Separação Hardware vs Conectividade**: Mantenha as lógicas de leitura de sensores e acionamento de atuadores isoladas dos arquivos de rede/comunicação (Wi-Fi, Bluetooth, HTTP).
3. **Proteção de Interface (PROGMEM)**: Não altere arquivos que содержаm grandes blocos de strings `PROGMEM` (ex: interfaces HTML salvas em cabeçalhos `.h`), a menos que seja explicitamente solicitado.

### Cabeçalho Obrigatório de Configuração da IDE no Arquivo `.ino` Principal:
1. **Comentário de Configuração Inicial**: Todo arquivo principal `.ino` de projeto ESP32 **DEVE conter obrigatoriamente nas suas primeiras linhas** um bloco formatado de comentários explicando passo a passo como configurar as opções da placa na IDE do Arduino (ou PlatformIO) de acordo com a variante do hardware e o firmware utilizado.
2. **Modelo Padrão de Comentário**:
   ```cpp
   /* =================================================================================
    * CONFIGURAÇÕES DA PLACA NA IDE ARDUINO (ESP32)
    * =================================================================================
    * Placa / Board:                 "ESP32 Dev Module" (ou variante exata: ESP32-C3 Dev Module)
    * CPU Frequency:                "240MHz (WiFi/BT)"
    * Core Debug Level:             "None"
    * Erase All Flash Before Upload:"Disabled"
    * Events Run On:                "Core 1"
    * Flash Frequency:              "80MHz"
    * Flash Mode:                   "QIO"
    * Flash Size:                   "4MB (32Mb)"
    * JTAG Adapter:                 "Disabled"
    * Arduino Runs On:              "Core 1"
    * Partition Scheme:             "Default 4MB with spiffs (1.2MB APP/1.5MB SPIFFS)"
    * PSRAM:                        "Disabled"
    * Upload Speed:                 "921600"
    * =================================================================================
    */
   ```

### Padrão de Codificação e Comentários:
1. **Comentários de Linha Obrigatórios**: No código do microcontrolador (arquivos `.ino` / `.cpp`), todas as linhas de código (exceto chaves isoladas `{` e `}`) devem ser comentadas individualmente com a sua respectiva função.
2. **Idioma e Nomenclatura**: Todos os comentários, mensagens de depuração serial, logs e nomes de variáveis devem estar estritamente em português do Brasil (pt-BR).
