#include "pratica.h"
#include "placa.h"

void preparar_exemplo(void)
{
    // A configuração comum da placa é suficiente.
}

void atividade_principal(void)
{
    // As chamadas a cada 250 ms alternam o verde sem consultar o botão.
    led_inverter(LED_VERDE);
}

void atividade_auxiliar(void)
{
    // Apenas o azul responde a B. Assim é possível medir o verde durante o toque.
    led_definir(LED_AZUL, pressionado(BOTAO_B));
}
