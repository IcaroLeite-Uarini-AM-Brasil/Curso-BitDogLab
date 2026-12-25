#include "experimento.h"
#include "parametros.h"
#include "placa.h"
#include "tempo.h"

static void mostrar_cor(led_t cor)
{
    led_definir(cor, true);
    esperar_ms(DURACAO_COR_MS);
    // Apagamos a cor atual antes da próxima para evitar a mistura de canais.
    led_definir(cor, false);
}

void executar(void)
{
    for (;;) {
        mostrar_cor(LED_VERMELHO);
        mostrar_cor(LED_VERDE);
        mostrar_cor(LED_AZUL);
    }
}
