#include "pico/stdlib.h"

#define LED_VERMELHO 13u
#define LED_VERDE    11u
#define LED_AZUL     12u
#define TEMPO_MS    250u

static void preparar_cor(unsigned int pino)
{
    gpio_init(pino);
    gpio_put(pino, 0);
    gpio_set_dir(pino, GPIO_OUT);
}

static void mostrar_cor(unsigned int pino)
{
    gpio_put(pino, 1);
    sleep_ms(TEMPO_MS);
    gpio_put(pino, 0);
}

int main(void)
{
    preparar_cor(LED_VERMELHO);
    preparar_cor(LED_VERDE);
    preparar_cor(LED_AZUL);

    while (true) {
        mostrar_cor(LED_VERMELHO);
        mostrar_cor(LED_VERDE);
        mostrar_cor(LED_AZUL);
    }
}
