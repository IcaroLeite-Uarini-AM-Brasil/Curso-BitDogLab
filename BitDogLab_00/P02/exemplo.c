#include "experimento.h"
#include "parametros.h"
#include "placa.h"
#include "tempo.h"

void executar(void)
{
    // Uma única sequência permite ver o pulso de 1 s na partida.
    // Ao retornar, a saída conserva o nível baixo escrito por último.
    led_definir(LED_VERDE, true);
    esperar_ms(TEMPO_ACESO_MS);
    led_definir(LED_VERDE, false);
}
