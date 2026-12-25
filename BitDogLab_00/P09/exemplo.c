#include "experimento.h"
#include "parametros.h"
#include "placa.h"
#include "tempo.h"

void executar(void)
{
    for (;;) {
        // A espera vem antes da primeira inversão para começar com 250 ms apagado.
        esperar_ms(PASSO_PRINCIPAL_MS);
        // O próprio registrador conserva o estado do bit.
        led_inverter(LED_VERDE);
    }
}
