#include "experimento.h"
#include "parametros.h"
#include "placa.h"
#include "tempo.h"

void executar(void)
{
    // A repetição transforma o pulso isolado de P02 em uma onda periódica.
    for (;;) {
        led_definir(LED_VERDE, true);
        esperar_ms(MEIO_PERIODO_MS);
        led_definir(LED_VERDE, false);
        esperar_ms(MEIO_PERIODO_MS);
    }
}
