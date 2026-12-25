#include "experimento.h"
#include "parametros.h"
#include "placa.h"
#include "tempo.h"

void executar(void)
{
    // O compilador calcula MEIO_PERIODO_MS a partir de FREQUENCIA_HZ.
    // O mesmo valor determina quanto tempo o LED fica aceso e apagado.
    for (;;) {
        led_definir(LED_VERDE, true);
        esperar_ms(MEIO_PERIODO_MS);
        led_definir(LED_VERDE, false);
        esperar_ms(MEIO_PERIODO_MS);
    }
}
