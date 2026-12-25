#include "experimento.h"
#include "parametros.h"
#include "placa.h"
#include "tempo.h"

static void manter_nivel(bool alto)
{
    led_definir(LED_VERDE, alto);
    esperar_ms(MEIO_PERIODO_MS);
}

void executar(void)
{
    for (;;) {
        // As duas chamadas usam a mesma espera e formam um ciclo completo.
        manter_nivel(true);
        manter_nivel(false);
    }
}
