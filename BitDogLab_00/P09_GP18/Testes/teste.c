#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "hardware/gpio.h"
#include "tempo.h"

int inicio_simulado(void);

// Referência independente. Somente a simulação mantém uma cópia do registrador.
enum { PINOS = (1u << 11) | (1u << 18), OUTRO = 1u << 4,
       PASSO_MS = 250, PERIODO_MS = 500, CICLOS = 10 };
static enum { INICIO, ZERAR, HABILITAR, ESPERAR, INVERTER } etapa;
static uint32_t niveis = PINOS | OUTRO;
static unsigned tempo_ms, inversoes;

void gpio_init_mask(uint32_t mascara)
{
    assert(etapa == INICIO && mascara == PINOS);
    etapa = ZERAR;
}

void gpio_clr_mask(uint32_t mascara)
{
    assert(etapa == ZERAR && mascara == PINOS);
    niveis &= ~mascara;
    etapa = HABILITAR;
}

void gpio_set_dir_out_masked(uint32_t mascara)
{
    assert(etapa == HABILITAR && mascara == PINOS);
    assert(niveis == OUTRO);
    etapa = ESPERAR;
}

void esperar_ms(uint32_t duracao_ms)
{
    assert(etapa == ESPERAR && duracao_ms == PASSO_MS);
    tempo_ms += duracao_ms;
    etapa = INVERTER;
}

void gpio_xor_mask(uint32_t mascara)
{
    assert(etapa == INVERTER && mascara == PINOS);
    niveis ^= mascara;
    ++inversoes;
    assert(niveis == ((inversoes % 2u) ? (OUTRO | PINOS) : OUTRO));
    if (inversoes == 1u) {
        assert(tempo_ms == PASSO_MS);
    }
    if (!(inversoes % 2u)) {
        assert(tempo_ms == (inversoes / 2u) * PERIODO_MS);
    }
    if (inversoes == 2u * CICLOS) {
        puts("OK - inicio em zero, primeira inversao aos 250 ms, 10 ciclos de 500 ms, GP11 e GP18 em fase.");
        exit(EXIT_SUCCESS);
    }
    etapa = ESPERAR;
}

int main(void)
{
    inicio_simulado();
    return EXIT_FAILURE;
}
