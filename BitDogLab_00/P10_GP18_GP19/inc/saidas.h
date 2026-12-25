#ifndef P10_SAIDAS_H
#define P10_SAIDAS_H

#include <stdint.h>

// Números GP do RP2040. A numeração do conector de expansão é diferente.
enum {
    GP_LED_VERDE = 11,  // Canal verde do LED central da BitDogLab.
    GP_LED_AZUL  = 12,  // Canal azul do mesmo LED.
    GP_CH1       = 18,  // Mantém a ponta do ensaio P09_GP18.
    GP_CH2       = 19,  // Segundo ponto de medição no conector de expansão.

    // Cada bit 1 seleciona uma GPIO. O LED e a saída de medida mudam juntos.
    PAR_VERDE = (1u << GP_LED_VERDE) | (1u << GP_CH1),
    PAR_AZUL  = (1u << GP_LED_AZUL)  | (1u << GP_CH2),
    TODAS_AS_SAIDAS = PAR_VERDE | PAR_AZUL
};

_Static_assert((PAR_VERDE & PAR_AZUL) == 0u, "Os canais precisam de GPIOs distintas");
_Static_assert(GP_LED_VERDE != GP_CH1 && GP_LED_AZUL != GP_CH2,
               "Cada par precisa de duas GPIOs distintas");

void saidas_iniciar(void);
void saidas_inverter(uint32_t mascara);

#endif
