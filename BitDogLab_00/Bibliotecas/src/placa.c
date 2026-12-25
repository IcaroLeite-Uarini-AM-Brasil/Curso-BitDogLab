#include "placa.h"
#include "pico/stdlib.h"

static void preparar_led(led_t led)
{
    gpio_init(led);
    // Preparar o nível baixo antes de habilitar a saída mantém o LED apagado na partida.
    gpio_put(led, false);
    gpio_set_dir(led, GPIO_OUT);
}

static void preparar_botao(botao_t botao)
{
    gpio_init(botao);
    gpio_set_dir(botao, GPIO_IN);
    // O pull-up mantém a entrada em nível alto quando o contato está aberto.
    gpio_pull_up(botao);
}

void placa_iniciar(void)
{
    preparar_led(LED_VERDE);
    preparar_led(LED_AZUL);
    preparar_led(LED_VERMELHO);
    preparar_botao(BOTAO_A);
    preparar_botao(BOTAO_B);
    preparar_botao(BOTAO_JOY);
}

void led_definir(led_t led, bool aceso)
{
    gpio_put(led, aceso);
}

void led_inverter(led_t led)
{
    // Deslocar 1u pelo número da GPIO seleciona somente o bit dessa cor.
    // O XOR inverte esse bit no hardware e dispensa uma cópia do nível em RAM.
    gpio_xor_mask(1u << led);
}

bool pressionado(botao_t botao)
{
    // O contato fechado fornece 0. A negação converte essa leitura em true.
    return !gpio_get(botao);
}
