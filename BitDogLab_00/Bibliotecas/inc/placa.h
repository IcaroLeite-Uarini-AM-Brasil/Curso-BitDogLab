#ifndef BITDOGLAB_PLACA_H
#define BITDOGLAB_PLACA_H

#include <stdbool.h>

// Mapa de referência da BitDogLab V5.3.1. Cada valor indica a GPIO do RP2040
// ligada ao componente. A posição física do pino no conector tem outra numeração.
// Os três canais do LED RGB central são ativos em nível alto.
typedef enum { LED_VERDE = 11, LED_AZUL = 12, LED_VERMELHO = 13 } led_t;
// Com pull-up, a tecla pressionada leva a entrada ao nível baixo.
typedef enum { BOTAO_A = 5, BOTAO_B = 6, BOTAO_JOY = 22 } botao_t;

void placa_iniciar(void);
void led_definir(led_t led, bool aceso);
void led_inverter(led_t led);
bool pressionado(botao_t botao);

#endif
