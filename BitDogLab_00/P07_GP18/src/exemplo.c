#include "experimento.h"
#include "parametros.h"
#include "botao.h"
#include "saidas.h"
#include "tempo.h"

static void atualizar_vermelho(void)
{
    // A decisão tem dois caminhos. O botão é lido apenas uma vez.
    if (botao_a_pressionado()) {
        saidas_definir(true);
    } else {
        saidas_definir(false);
    }
}

void executar(void)
{
    for (;;) {
        atualizar_vermelho();
        // A espera limita a consulta a aproximadamente 100 leituras por segundo.
        esperar_ms(INTERVALO_LEITURA_MS);
    }
}
