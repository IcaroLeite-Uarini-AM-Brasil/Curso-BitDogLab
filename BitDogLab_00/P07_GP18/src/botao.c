#include "botao.h"
#include "hardware/gpio.h"

// Na BitDogLab, o botão A conecta o GP5 ao GND quando pressionado.
enum { GP_BOTAO_A = 5 };

void botao_a_iniciar(void)
{
    gpio_init(GP_BOTAO_A);
    gpio_set_dir(GP_BOTAO_A, GPIO_IN);
    // O pull-up mantém a entrada em nível alto com o contato aberto.
    gpio_pull_up(GP_BOTAO_A);
}

bool botao_a_pressionado(void)
{
    // A entrada é ativa em zero. O operador ! converte 0 em true.
    return !gpio_get(GP_BOTAO_A);
}
