// Teste nativo para o computador. Esta pasta fica fora dos dois projetos Pico.
#include <stdio.h>
#include <stdlib.h>
#include "pico/stdlib.h"

static unsigned int iniciado, saidas, niveis, etapa;
static unsigned int tempo;
static const unsigned int ordem[] = {13, 11, 12};

static void conferir(bool ok)
{
    if (!ok) {
        fprintf(stderr, "Falha na etapa %u, t = %u ms.\n", etapa, tempo);
        exit(EXIT_FAILURE);
    }
}

static unsigned int bit(unsigned int pino)
{
    conferir(pino >= 11 && pino <= 13);
    return 1u << pino;
}

void gpio_init(unsigned int pino)
{
    conferir(!(iniciado & bit(pino)));
    iniciado |= bit(pino);
}

void gpio_set_dir(unsigned int pino, bool saida)
{
    conferir(saida && (iniciado & bit(pino)));
    saidas |= bit(pino);
}

void gpio_put(unsigned int pino, bool valor)
{
    conferir((iniciado & bit(pino)) != 0);
    if (valor) {
        conferir(niveis == 0 && (saidas & bit(pino)));
        niveis |= bit(pino);
    } else {
        niveis &= ~bit(pino);
    }
}

void sleep_ms(uint32_t duracao)
{
    unsigned int pino = ordem[etapa % 3];
    conferir(saidas == (bit(11) | bit(12) | bit(13)));
    conferir(niveis == bit(pino) && duracao == 250u);
    printf("%u ms -> GP%u durante %u ms\n", tempo, pino, (unsigned int)duracao);
    tempo += duracao;
    if (++etapa == 12) {
        conferir(tempo == 3000u);
        puts("OK: quatro ciclos simulados em 3000 ms.");
        exit(EXIT_SUCCESS);
    }
}
