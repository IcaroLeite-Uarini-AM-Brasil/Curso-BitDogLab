#ifndef BITDOGLAB_TEMPO_H
#define BITDOGLAB_TEMPO_H

#include <stdint.h>

// O contador de milissegundos retorna a zero após 2^32 incrementos.
uint32_t tempo_ms(void);
void esperar_ms(uint32_t duracao_ms);

#endif
