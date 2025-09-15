
# Projeto: Controle de Servo Motor com Raspberry Pi Pico

![C](https://img.shields.io/badge/c-%2300599C.svg?style=for-the-badge&logo=c&logoColor=white)
![CMake](https://img.shields.io/badge/CMake-%23008FBA.svg?style=for-the-badge&logo=cmake&logoColor=white)
![Raspberry Pi](https://img.shields.io/badge/-Raspberry_Pi-C51A4A?style=for-the-badge&logo=Raspberry-Pi)
![Windows 11](https://img.shields.io/badge/Windows%2011-%230079d5.svg?style=for-the-badge&logo=Windows%2011&logoColor=white)

## Descrição do Projeto

Este projeto implementa o controle de um **servo motor** utilizando o microcontrolador **Raspberry Pi Pico**. O sistema permite acionar o servo para girar em sentido horário, anti-horário ou parar, utilizando botões físicos, com indicação visual por LEDs.

O código é escrito em **C** usando o **Pico SDK** e faz uso de PWM para controlar o servo motor. O projeto é ideal para aplicações de automação, robótica ou demonstrações didáticas de controle de atuadores.


## Componentes Utilizados

- **Microcontrolador Raspberry Pi Pico (RP2040)**
- **Servo Motor**: Controle de posição via PWM (GPIO 8)
- **Display OLED SSD1306**: Exibição do estado do servo e mensagens (exemplo: GPIOs 14 e 15)
- **Buzzer**: Alertas sonoros (exemplo: GPIO 10)
- **Botão A**: GPIO 5 — Aciona subida (giro horário)
- **Botão B**: GPIO 6 — Aciona descida (giro anti-horário)
- **Botão STOP**: GPIO 28 — Interrompe o movimento
- **LED Verde**: GPIO 12 — Indica subida
- **LED Vermelho**: GPIO 13 — Indica descida

## Ambiente de Desenvolvimento

- **VS Code** com extensão Raspberry Pi Pico
- **Linguagem C** utilizando o **Pico SDK**
- **CMake** para configuração de build


## Funcionalidades

### 🎛️ Controle do Servo Motor
- Giro horário (subida) ao pressionar Botão A
- Giro anti-horário (descida) ao pressionar Botão B
- Parada imediata ao pressionar Botão STOP
- Indicação visual do estado por LEDs

### �️ Indicação Visual no Display
- Exibição do estado atual do servo motor e mensagens no display OLED (ex: "Parado", "Horário", "Anti-horário")

### 🔔 Alertas Sonoros
- Emissão de alerta sonoro pelo buzzer em eventos como início de movimento ou sucesso na operação

### �🛡️ Segurança e Robustez
- Debounce por software para evitar múltiplos acionamentos
- Controle de tempo de giro configurável

## Guia de Instalação

1. **Clone o repositório**
   ```bash
   git clone [URL_DO_REPOSITORIO]
   ```

2. **Configure o ambiente**
   - Instale VS Code com extensão Raspberry Pi Pico
   - Configure Pico SDK e toolchain

3. **Compile o projeto**
   - Use Ctrl+Shift+P → "Raspberry Pi Pico: Compile Project"

4. **Grave o firmware no dispositivo**
   - Conecte a Pico com o botão BOOTSEL pressionado
   - Copie o arquivo `.uf2` gerado para o dispositivo


## Guia de Uso

1. Conecte a Raspberry Pi Pico e alimente o circuito
2. Pressione **Botão A** para girar o servo no sentido horário (LED verde aceso, mensagem no display, alerta sonoro)
3. Pressione **Botão B** para girar o servo no sentido anti-horário (LED vermelho aceso, mensagem no display, alerta sonoro)
4. Pressione **Botão STOP** para interromper o movimento, apagar os LEDs e exibir "Parado" no display

## Testes e Validação

- ✅ Controle preciso do servo motor via PWM
- ✅ Debounce eficiente nos botões
- ✅ Indicação visual clara do estado
- ✅ Parada imediata do servo

## Estrutura do Projeto

```
├── ServoMotor.c         # Arquivo principal do firmware
├── CMakeLists.txt       # Configuração de build
├── pico_sdk_import.cmake
└── build/               # Arquivos gerados pela compilação
```