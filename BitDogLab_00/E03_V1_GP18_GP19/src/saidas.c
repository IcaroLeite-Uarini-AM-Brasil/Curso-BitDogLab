#include "saidas.h"
#include "hardware/gpio.h"

// Números das GPIOs do RP2040. Os pontos de prova são os mesmos do P10.
enum {
    GP_LED_VERDE = 11,  // Verde do LED RGB central.
    GP_LED_AZUL  = 12,  // Azul do LED RGB central.
    GP_CH1       = 18,  // Cópia do comando periódico do verde.
    GP_CH2       = 19,  // Cópia do comando do azul após a leitura de B.

    // O bit de posição n seleciona GPn. Cada comando atua em um par.
    PAR_VERDE = (1u << GP_LED_VERDE) | (1u << GP_CH1),
    PAR_AZUL  = (1u << GP_LED_AZUL)  | (1u << GP_CH2),
    SAIDAS    = PAR_VERDE | PAR_AZUL
};

_Static_assert((PAR_VERDE & PAR_AZUL) == 0u, "Os canais devem ser independentes");
_Static_assert(GP_LED_VERDE != GP_CH1 && GP_LED_AZUL != GP_CH2,
               "O LED e o ponto de prova precisam de GPIOs distintas");

void saidas_iniciar(void)
{
    gpio_init_mask(SAIDAS);
    // O nível baixo deixa os LEDs apagados antes de habilitar as saídas.
    gpio_clr_mask(SAIDAS);
    gpio_set_dir_out_masked(SAIDAS);
}

void verde_inverter(void)
{
    // O registrador de saída conserva o estado do par entre as inversões.
    gpio_xor_mask(PAR_VERDE);
}

void azul_definir(bool aceso)
{
    // Uma leitura repetida de B deve manter o nível, por isso usamos atribuição.
    // Zero apaga o azul e baixa o CH2 sem alterar o par verde.
    gpio_put_masked(PAR_AZUL, aceso ? PAR_AZUL : 0u);
}
