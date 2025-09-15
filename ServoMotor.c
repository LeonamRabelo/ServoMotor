#include "pico/stdlib.h"
#include "hardware/pwm.h"
#include "ssd1306.h"
#include "buzzer.h"

#define SERVO_PIN 8
#define STOP_PULSE 1500   // parado (~1.5ms)
#define CW_PULSE   1300   // horário (~1.3ms)
#define CCW_PULSE  1700   // anti-horário (~1.7ms)
#define LED_RED    13     // LED vermelho → descida
#define LED_GREEN  12     // LED verde → subida

//Botões
#define BOTAO_A 5      // Botão A → subir
#define BOTAO_B 6      // Botão B → descer
#define BOTAO_STOP 28  // Botão joystick → STOP

#define TEMPO_VOLTA_MS 1000   // tempo de 1 volta (ajuste conforme servo)
#define NUM_VOLTAS     2      // número de voltas simuladas
#define DEBOUNCE_MS    200    // tempo mínimo entre cliques (ms)

//PWM config
#define WRAP 19999
#define CLKDIV 125.0f

static uint slice_num;

//Flags de controle
volatile bool acionar_subida = false;
volatile bool acionar_descida = false;
volatile bool acionar_stop = false;

//Controle de debounce
volatile uint32_t ultimo_tempo_A = 0;
volatile uint32_t ultimo_tempo_B = 0;
volatile uint32_t ultimo_tempo_STOP = 0;

//Estrutura de controle do display
ssd1306_t ssd1306;

//Converte microssegundos em duty
uint16_t pulse_to_level(uint32_t pulse_us){
    return (uint16_t)((pulse_us * (WRAP + 1)) / 20000);
}

//Envia pulso para o servo
void servo_write(uint32_t pulse_us){
    pwm_set_gpio_level(SERVO_PIN, pulse_to_level(pulse_us));
}

//Callback de interrupção para botões com debounce
void gpio_irq_handler(uint gpio, uint32_t events){
    uint32_t agora = to_ms_since_boot(get_absolute_time());

    if(gpio == BOTAO_A){
        if(agora - ultimo_tempo_A > DEBOUNCE_MS){
            ultimo_tempo_A = agora;
            acionar_subida = true;
        }
    } 
    else if(gpio == BOTAO_B){
        if(agora - ultimo_tempo_B > DEBOUNCE_MS){
            ultimo_tempo_B = agora;
            acionar_descida = true;
        }
    } 
    else if(gpio == BOTAO_STOP){
        if(agora - ultimo_tempo_STOP > DEBOUNCE_MS){
            ultimo_tempo_STOP = agora;
            acionar_stop = true;
        }
    }
}

//Inicializa GPIOs e PWM
void inicializar_componentes(){
    stdio_init_all();

    //Botões
    gpio_init(BOTAO_A);
    gpio_set_dir(BOTAO_A, GPIO_IN);
    gpio_pull_up(BOTAO_A);

    gpio_init(BOTAO_B);
    gpio_set_dir(BOTAO_B, GPIO_IN);
    gpio_pull_up(BOTAO_B);

    gpio_init(BOTAO_STOP);
    gpio_set_dir(BOTAO_STOP, GPIO_IN);
    gpio_pull_up(BOTAO_STOP);

    //LEDs
    gpio_init(LED_RED);
    gpio_set_dir(LED_RED, GPIO_OUT);
    gpio_put(LED_RED, 0);

    gpio_init(LED_GREEN);
    gpio_set_dir(LED_GREEN, GPIO_OUT);
    gpio_put(LED_GREEN, 0);

    //PWM para o servo
    gpio_set_function(SERVO_PIN, GPIO_FUNC_PWM);
    slice_num = pwm_gpio_to_slice_num(SERVO_PIN);
    pwm_config config = pwm_get_default_config();
    pwm_config_set_clkdiv(&config, CLKDIV);
    pwm_config_set_wrap(&config, WRAP);
    pwm_init(slice_num, &config, true);

    //Servo parado no início
    servo_write(STOP_PULSE);

    //Interrupções
    gpio_set_irq_enabled_with_callback(BOTAO_A, GPIO_IRQ_EDGE_FALL, true, &gpio_irq_handler);
    gpio_set_irq_enabled_with_callback(BOTAO_B, GPIO_IRQ_EDGE_FALL, true, &gpio_irq_handler);
    gpio_set_irq_enabled_with_callback(BOTAO_STOP, GPIO_IRQ_EDGE_FALL, true, &gpio_irq_handler);

    display_init(&ssd1306);
}

int main(){
    inicializar_componentes();
    display_inicio(&ssd1306);

    while(true){
        if(acionar_subida){
            play_success_sound();
            display_horario(&ssd1306);
            acionar_subida = false;
            gpio_put(LED_GREEN, 1);
            servo_write(CW_PULSE); // gira horário

            for(int t = 0; t < TEMPO_VOLTA_MS * NUM_VOLTAS / 20; t++){
                sleep_ms(20);
                if (acionar_stop) break;
            }

            servo_write(STOP_PULSE);
            gpio_put(LED_GREEN, 0);
            acionar_stop = false;
        }

        if(acionar_descida){
            play_success_sound();
            display_anti_horario(&ssd1306);
            acionar_descida = false;
            gpio_put(LED_RED, 1);
            servo_write(CCW_PULSE); // gira anti-horário

            for(int t = 0; t < TEMPO_VOLTA_MS * NUM_VOLTAS / 20; t++){
                sleep_ms(20);
                if (acionar_stop) break;
            }

            servo_write(STOP_PULSE);
            gpio_put(LED_RED, 0);
            acionar_stop = false;
        }

        if(acionar_stop){
            servo_write(STOP_PULSE);
            gpio_put(LED_RED, 0);
            gpio_put(LED_GREEN, 0);
            acionar_stop = false;
        }
        display_inicio(&ssd1306);
        sleep_ms(10);
    }
}