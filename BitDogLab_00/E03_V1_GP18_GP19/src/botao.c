#include "botao.h"
#include "hardware/gpio.h"

// Na BitDogLab, o botão B conecta o GP6 ao GND quando pressionado.
enum { GP_BOTAO_B = 6 };

void botao_b_iniciar(void)
{
    gpio_init(GP_BOTAO_B);
    gpio_set_dir(GP_BOTAO_B, GPIO_IN);
    // O pull-up mantém a entrada em nível alto com o contato aberto.
    gpio_pull_up(GP_BOTAO_B);
}

bool botao_b_pressionado(void)
{
    // A entrada é ativa em zero. O operador ! converte 0 em true.
    return !gpio_get(GP_BOTAO_B);
}
