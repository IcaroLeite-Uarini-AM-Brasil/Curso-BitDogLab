#ifndef BITDOGLAB_PREVISTO_H
#define BITDOGLAB_PREVISTO_H

#include <stdint.h>

// Especificação independente dos valores programados em placa.h e parametros.h.
enum {
    VERDE = 1u << 11, AZUL = 1u << 12, VERMELHO = 1u << 13,
    MASCARA_A = 1u << 5, MASCARA_B = 1u << 6, MASCARA_JOY = 1u << 22,
    ENTRADAS = MASCARA_A | MASCARA_B | MASCARA_JOY,
    SAIDAS = VERDE | AZUL | VERMELHO,
    // Os contatos mudam entre leituras de 10 ms. Os intervalos se sobrepõem
    // para conferir também o caso em que A e B estão pressionados juntos.
    INICIO_A = 123, FIM_A = 589, INICIO_B = 233, FIM_B = 1615
};

uint32_t esperado(uint32_t t);

#endif
