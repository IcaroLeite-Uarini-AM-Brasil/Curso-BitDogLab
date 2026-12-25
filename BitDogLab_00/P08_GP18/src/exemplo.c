#include "experimento.h"
#include "parametros.h"
#include "botao.h"
#include "saidas.h"
#include "tempo.h"

static void atualizar_azul(void)
{
    // A própria resposta booleana de botao_b_pressionado() serve como comando.
    saidas_definir(botao_b_pressionado());
}

void executar(void)
{
    for (;;) {
        atualizar_azul();
        // Uma nova leitura a cada 10 ms permite acompanhar tanto o toque quanto a soltura.
        esperar_ms(INTERVALO_LEITURA_MS);
    }
}
