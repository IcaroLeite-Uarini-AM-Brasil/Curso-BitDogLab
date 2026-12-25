#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "hardware/gpio.h"
#include "tempo.h"
#include "intervalo.h"

int inicio_simulado(void);

// Referências de teste independentes de parametros.h e saidas.h.
enum {
    VERDE = (1u << 11) | (1u << 18),
    AZUL  = (1u << 12) | (1u << 19),
    PINOS = VERDE | AZUL,
    VIZINHO = 1u << 4,      // Deve permanecer intacto do início ao fim.
    PASSO_V = 250, PASSO_A = 100, COMUM = 500,
    DURACAO_MS = 2000, LEITURAS_POR_MS = 2
};

static enum { INICIO, ZERAR, HABILITAR, RODANDO } etapa;
static uint32_t niveis = PINOS | VIZINHO;
static unsigned leituras, escritas, duplas, instante;
static bool escreveu;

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
    assert(etapa == HABILITAR && mascara == PINOS && niveis == VIZINHO);
    etapa = RODANDO;
}

void gpio_xor_mask(uint32_t mascara)
{
    assert(etapa == RODANDO && instante != 0u && !escreveu);
    const uint32_t esperado = ((instante % PASSO_V == 0u) ? VERDE : 0u)
                            | ((instante % PASSO_A == 0u) ? AZUL : 0u);
    assert(mascara == esperado && mascara != 0u);
    if (mascara == PINOS) {
        assert(instante % COMUM == 0u);
        ++duplas;
    }
    escreveu = true;
    ++escritas;
    niveis ^= mascara;
}

static void conferir_niveis(void)
{
    // A paridade do número de inversões determina o nível correto de cada par.
    const uint32_t esperado = VIZINHO
        | ((instante / PASSO_V) % 2u ? VERDE : 0u)
        | ((instante / PASSO_A) % 2u ? AZUL : 0u);
    assert(niveis == esperado);
}

uint32_t tempo_ms(void)
{
    assert(etapa == RODANDO);
    conferir_niveis();
    // A primeira leitura dá a origem. Depois há duas passagens por ms,
    // inclusive no instante de cada transição. Só uma pode inverter a saída.
    if (leituras > 0u) {
        const unsigned proximo = (leituras - 1u) / LEITURAS_POR_MS;
        if (proximo > DURACAO_MS) {
            assert(duplas == DURACAO_MS / COMUM);
            assert(escritas == DURACAO_MS / PASSO_V + DURACAO_MS / PASSO_A - duplas);
            printf("OK: %u ms, %u escritas, %u coincidencias, virada de uint32_t.\n",
                   DURACAO_MS, escritas, duplas);
            exit(EXIT_SUCCESS);
        }
        if (proximo != instante) {
            escreveu = false;
            instante = proximo;
        }
    }
    ++leituras;
    // O contador atravessa zero exatamente no primeiro prazo comum.
    return UINT32_MAX - (COMUM - 1u) + instante;
}

int main(void)
{
    // O atraso de 7 ms em uma consulta não deve deslocar o próximo prazo.
    uint32_t referencia = 0u;
    assert(venceu(PASSO_A + 7u, &referencia, PASSO_A));
    assert(referencia == PASSO_A);
    assert(!venceu(2u * PASSO_A - 1u, &referencia, PASSO_A));
    assert(venceu(2u * PASSO_A, &referencia, PASSO_A));
    inicio_simulado();
    return EXIT_FAILURE;
}
