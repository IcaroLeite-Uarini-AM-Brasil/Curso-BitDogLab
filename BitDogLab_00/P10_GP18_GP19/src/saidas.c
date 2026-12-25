#include "saidas.h"
#include "hardware/gpio.h"

void saidas_iniciar(void)
{
    gpio_init_mask(TODAS_AS_SAIDAS);
    // Preparamos zero antes de habilitar os pinos para que os dois pares
    // comecem em nível baixo, sem um pulso alto na inicialização.
    gpio_clr_mask(TODAS_AS_SAIDAS);
    gpio_set_dir_out_masked(TODAS_AS_SAIDAS);
}

void saidas_inverter(uint32_t mascara)
{
    // O XOR só inverte os bits selecionados. O próprio periférico conserva
    // os níveis e uma única escrita atende inclusive aos prazos coincidentes.
    gpio_xor_mask(mascara & TODAS_AS_SAIDAS);
}
