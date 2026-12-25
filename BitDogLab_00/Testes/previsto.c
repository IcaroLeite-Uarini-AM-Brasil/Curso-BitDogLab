#include "previsto.h"
#include <stdlib.h>

enum {
    P01 = 1, P02, P03, P04, P05, P06, P07, P08, P09, P10, E03_V1,
    APAGADO = 0, PULSO_MS = 1000, COR_MS = 500,
    // Os períodos nominais em milissegundos são 1000 dividido pela frequência em hertz.
    CICLO_1_HZ = 1000, CICLO_2_HZ = 500, CICLO_5_HZ = 200, CICLO_10_HZ = 100,
    // A é lido em 130 e 590 ms após mudar em 123 e 589 ms.
    // B é lido em 240 e 1620 ms após mudar em 233 e 1615 ms.
    A_LIDO = 130, A_SOLTO = 590, B_LIDO = 240, B_SOLTO = 1620
};

static uint32_t cor_da_etapa(uint32_t t)
{
    enum { TOTAL_CORES = 3, PRIMEIRA = 0, SEGUNDA = 1 };
    switch ((t / COR_MS) % TOTAL_CORES) {
        case PRIMEIRA: return VERMELHO;
        case SEGUNDA: return VERDE;
        default: return AZUL;
    }
}

static uint32_t verde_2_hz(uint32_t t)
{
    return t % CICLO_2_HZ >= CICLO_2_HZ / 2u ? VERDE : APAGADO;
}

static uint32_t azul_com_b(uint32_t t)
{
    return t >= B_LIDO && t < B_SOLTO ? AZUL : APAGADO;
}

uint32_t esperado(uint32_t t)
{
    switch (CASO) {
        case P01: return VERDE;
        case P02: return t < PULSO_MS ? VERDE : APAGADO;
        case P03: return t % CICLO_1_HZ < CICLO_1_HZ / 2u ? VERDE : APAGADO;
        case P04: return cor_da_etapa(t);
        case P05: return t % CICLO_10_HZ < CICLO_10_HZ / 2u ? VERDE : APAGADO;
        case P06: return t % CICLO_5_HZ < CICLO_5_HZ / 2u ? VERDE : APAGADO;
        case P07: return t >= A_LIDO && t < A_SOLTO ? VERMELHO : APAGADO;
        case P08: return azul_com_b(t);
        case P09: return verde_2_hz(t);
        case P10:
            return verde_2_hz(t) | (t % CICLO_5_HZ >= CICLO_5_HZ / 2u ? AZUL : APAGADO);
        case E03_V1: return verde_2_hz(t) | azul_com_b(t);
        default: abort();
    }
}
