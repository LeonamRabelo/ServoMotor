#ifndef BUZZER_H
#define BUZZER_H

#include "pico/stdio.h"
#include "pico/stdlib.h"
#include "hardware/pwm.h"
#include "hardware/clocks.h"

#define BUZZER_A_PIN 10 // Define o pino do buzzer A
#define BUZZER_B_PIN 21 // Define o pino do buzzer B

void buzzer_init(uint gpio); // Inicializa o buzzer
void buzzer_init_all(); // Inicializa todos os buzzers
void set_buzzer_frequency(uint pin, uint frequency); // Configura a frequência do buzzer
void play_buzzer(uint pin, uint frequency, uint duration_ms); // Toca o buzzer
void play_success_sound(); // Toca o som de sucesso

#endif