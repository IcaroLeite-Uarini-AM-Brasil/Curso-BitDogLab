#include "experimento.h"
#include "placa.h"

void executar(void)
{
    // Na BitDogLab, true coloca o canal verde em nível alto e o acende.
    // Uma escrita basta, pois a saída mantém o nível até o próximo comando.
    led_definir(LED_VERDE, true);
}
