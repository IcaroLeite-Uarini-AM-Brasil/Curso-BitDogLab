#include "experimento.h"
#include "placa.h"
#include "pico/stdlib.h"

int main(void)
{
    placa_iniciar();
    executar();

    // Apenas P01 e P02 retornam. Preservamos a última saída até o reinício.
    for (;;) {
        tight_loop_contents();
    }
}
