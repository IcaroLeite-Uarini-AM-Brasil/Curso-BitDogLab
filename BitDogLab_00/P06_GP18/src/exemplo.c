#include "experimento.h"
#include "parametros.h"
#include "saidas.h"
#include "tempo.h"

void executar(void)
{
    // O compilador calcula MEIO_PERIODO_MS a partir de FREQUENCIA_HZ.
    // O mesmo valor determina quanto tempo o LED fica aceso e apagado.
    for (;;) {
        saidas_definir(true);
        esperar_ms(MEIO_PERIODO_MS);
        saidas_definir(false);
        esperar_ms(MEIO_PERIODO_MS);
    }
}
