#include "tempo.h"
#include "pico/stdlib.h"

uint32_t tempo_ms(void)
{
    return to_ms_since_boot(get_absolute_time());
}

void esperar_ms(uint32_t duracao_ms)
{
    // As práticas com uma só sequência podem aguardar aqui. P10 e E03_V1
    // consultam o relógio para atender dois ritmos no mesmo núcleo.
    sleep_ms(duracao_ms);
}
