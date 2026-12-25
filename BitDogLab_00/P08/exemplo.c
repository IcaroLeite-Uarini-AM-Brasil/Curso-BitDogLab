#include "experimento.h"
#include "parametros.h"
#include "placa.h"
#include "tempo.h"

static void atualizar_azul(void)
{
    // A própria resposta booleana de pressionado() serve como comando.
    led_definir(LED_AZUL, pressionado(BOTAO_B));
}

void executar(void)
{
    for (;;) {
        atualizar_azul();
        // Uma nova leitura a cada 10 ms permite acompanhar tanto o toque quanto a soltura.
        esperar_ms(INTERVALO_LEITURA_MS);
    }
}
