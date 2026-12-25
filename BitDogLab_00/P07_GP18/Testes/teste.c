#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "hardware/gpio.h"
#include "tempo.h"

int inicio_simulado(void);

// As referências são independentes da implementação. Cada bit do vetor
// indica uma tecla pressionada. Incluímos uma pressão longa e A + B.
enum { A = 1u, B = 2u, PINOS = (1u << 13) | (1u << 18), ESPERA_MS = 10 };
static const unsigned teclas[] = { 0, A, A, A, 0, B, A | B, B, 0, A, 0 };
static unsigned indice;
static enum { INICIO, ZERAR, HABILITAR, PREPARAR, ENTRADA, PUXAR, LER, ESCREVER, ESPERAR } etapa;

void gpio_init_mask(uint32_t mascara)
{
    assert(etapa == INICIO && mascara == PINOS);
    etapa = ZERAR;
}

void gpio_set_dir_out_masked(uint32_t mascara)
{
    assert(etapa == HABILITAR && mascara == PINOS);
    etapa = PREPARAR;
}

void gpio_init(unsigned gpio)
{
    assert(etapa == PREPARAR && gpio == 5);
    etapa = ENTRADA;
}

void gpio_set_dir(unsigned gpio, bool saida)
{
    assert(etapa == ENTRADA && gpio == 5 && saida == GPIO_IN);
    etapa = PUXAR;
}

void gpio_pull_up(unsigned gpio)
{
    assert(etapa == PUXAR && gpio == 5);
    etapa = LER;
}

bool gpio_get(unsigned gpio)
{
    assert(etapa == LER && (gpio == 5 || gpio == 6));
    etapa = ESCREVER;
    return !(teclas[indice] & (gpio == 5 ? A : B));
}

void gpio_put_masked(uint32_t mascara, uint32_t niveis)
{
    assert(mascara == PINOS);
    if (etapa == ZERAR) {
        assert(niveis == 0u);
        etapa = HABILITAR;
        return;
    }
    assert(etapa == ESCREVER);
    assert(niveis == ((teclas[indice] & A) ? PINOS : 0u));
    etapa = ESPERAR;
}

void esperar_ms(uint32_t duracao_ms)
{
    assert(etapa == ESPERAR && duracao_ms == ESPERA_MS);
    etapa = LER;
    if (++indice == sizeof(teclas) / sizeof(teclas[0])) {
        puts("OK - solto, A, A mantido, B, A+B e soltura. GP13 e GP18, espera de 10 ms.");
        exit(EXIT_SUCCESS);
    }
}

int main(void)
{
    inicio_simulado();
    return EXIT_FAILURE;
}
