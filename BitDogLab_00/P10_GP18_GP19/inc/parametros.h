#ifndef PARAMETROS_P10_H
#define PARAMETROS_P10_H

// A cada duas inversões, a cor retorna ao nível inicial. Os passos de
// 250 e 100 ms permitem observar dois ritmos e um prazo em comum a cada 500 ms.
enum {
    PASSO_VERDE_MS = 250,  // Período de 500 ms, frequência de 2 Hz.
    PASSO_AZUL_MS = 100    // Período de 200 ms, frequência de 5 Hz.
};

_Static_assert(PASSO_VERDE_MS > 0 && PASSO_AZUL_MS > 0,
               "Cada intervalo precisa ser positivo");

#endif
