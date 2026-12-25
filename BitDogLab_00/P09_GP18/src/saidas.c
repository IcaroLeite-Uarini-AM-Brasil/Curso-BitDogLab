#include "saidas.h"
#include "hardware/gpio.h"

// Estes números identificam GPIOs do RP2040, não contatos físicos do conector.
enum {
    GP_LED_VERDE = 11,   // Canal verde do LED RGB central da BitDogLab.
    GP_MEDICAO = 18,     // Saída acessível no conector usado pelo CH1.
    MASCARA_SAIDAS = (1u << GP_LED_VERDE) | (1u << GP_MEDICAO)
};

void saidas_iniciar(void)
{
    gpio_init_mask(MASCARA_SAIDAS);
    // Começar com as duas saídas em zero garante que as inversões sejam em fase.
    gpio_clr_mask(MASCARA_SAIDAS);
    gpio_set_dir_out_masked(MASCARA_SAIDAS);
}

void saidas_inverter(void)
{
    // O XOR com 1 inverte o bit. Os zeros da máscara preservam as demais saídas.
    // O registrador do RP2040 já guarda os níveis, dispensando uma cópia em RAM.
    gpio_xor_mask(MASCARA_SAIDAS);
}
