#include "experimento.h"
#include "parametros.h"
#include "placa.h"
#include "tempo.h"

static void atualizar_vermelho(void)
{
    // A decisão tem dois caminhos. O botão é lido apenas uma vez.
    if (pressionado(BOTAO_A)) {
        led_definir(LED_VERMELHO, true);
    } else {
        led_definir(LED_VERMELHO, false);
    }
}

void executar(void)
{
    for (;;) {
        atualizar_vermelho();
        // O intervalo de 10 ms evita consultar o botão continuamente entre dois toques.
        esperar_ms(INTERVALO_LEITURA_MS);
    }
}
