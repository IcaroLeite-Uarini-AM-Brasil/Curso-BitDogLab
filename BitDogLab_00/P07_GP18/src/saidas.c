#include "saidas.h"
#include "hardware/gpio.h"

// São números de GPIO do RP2040, não posições no conector de expansão.
enum {
    GP_LED_VERMELHO = 13,    // Canal vermelho do LED RGB central.
    GP_MEDICAO = 18,      // Saída para a ponta de prova no conector IDC.
    MASCARA_SAIDAS = (1u << GP_LED_VERMELHO) | (1u << GP_MEDICAO)
};

void saidas_iniciar(void)
{
    gpio_init_mask(MASCARA_SAIDAS);
    // Preparar zero antes de habilitar as saídas evita um pulso de partida.
    saidas_definir(false);
    gpio_set_dir_out_masked(MASCARA_SAIDAS);
}

void saidas_definir(bool alto)
{
    // Uma escrita no periférico SIO muda os dois bits no mesmo comando.
    // Os demais GPIOs ficam fora da máscara.
    gpio_put_masked(MASCARA_SAIDAS, alto ? MASCARA_SAIDAS : 0u);
}
