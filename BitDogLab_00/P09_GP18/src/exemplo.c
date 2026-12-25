#include "experimento.h"
#include "parametros.h"
#include "saidas.h"
#include "tempo.h"

void executar(void)
{
    for (;;) {
        // A espera vem antes da primeira inversão para começar com 250 ms apagado.
        esperar_ms(PASSO_PRINCIPAL_MS);
        // O próprio registrador conserva os níveis das saídas.
        saidas_inverter();
    }
}
