#include "tempo.h"
#include "pico/time.h"

uint32_t tempo_ms(void)
{
    // Os dois intervalos da prática são inteiros em milissegundos.
    return to_ms_since_boot(get_absolute_time());
}
