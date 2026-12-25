#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "hardware/gpio.h"
#include "tempo.h"
#include "intervalo.h"

int inicio_simulado(void);

// Referências independentes do programa. O GP4 deve ficar alto durante o ensaio.
enum {
    VERDE = (1u << 11) | (1u << 18),
    AZUL = (1u << 12) | (1u << 19),
    SAIDAS = VERDE | AZUL, VIZINHO = 1u << 4, BOTAO_B = 6,
    PASSO_V = 250, PASSO_B = 10, DURACAO_MS = 2000,
    VOLTA_MS = 1000, PASSAGENS_POR_MS = 2
};

static enum { INICIO, ZERAR, HABILITAR, ENTRADA, DIRECAO, PUXAR, RODANDO } etapa;
static uint32_t niveis = VIZINHO | SAIDAS;
static unsigned relogio, instante, inversoes, leituras, atribuicoes;

// Os casos incluem partida com B pressionado, toque entre amostras,
// toque comum e duas mudanças coincidentes com inversões do verde.
static bool contato_fechado(unsigned t)
{
    return t < 23u || (t >= 243u && t < 247u)
        || (t >= 897u && t < 1296u) || (t >= 1497u && t < 1747u);
}

void gpio_init_mask(uint32_t mascara)
{
    assert(etapa == INICIO && mascara == SAIDAS);
    etapa = ZERAR;
}

void gpio_clr_mask(uint32_t mascara)
{
    assert(etapa == ZERAR && mascara == SAIDAS);
    niveis &= ~mascara;
    etapa = HABILITAR;
}

void gpio_set_dir_out_masked(uint32_t mascara)
{
    assert(etapa == HABILITAR && mascara == SAIDAS && niveis == VIZINHO);
    etapa = ENTRADA;
}

void gpio_init(unsigned gpio)
{
    assert(etapa == ENTRADA && gpio == BOTAO_B);
    etapa = DIRECAO;
}

void gpio_set_dir(unsigned gpio, bool saida)
{
    assert(etapa == DIRECAO && gpio == BOTAO_B && saida == GPIO_IN);
    etapa = PUXAR;
}

void gpio_pull_up(unsigned gpio)
{
    assert(etapa == PUXAR && gpio == BOTAO_B);
    etapa = RODANDO;
}

bool gpio_get(unsigned gpio)
{
    assert(etapa == RODANDO && gpio == BOTAO_B);
    assert(leituras == atribuicoes && instante == (leituras + 1u) * PASSO_B);
    ++leituras;
    return !contato_fechado(instante);  // O contato fechado leva GP6 a zero.
}

void gpio_xor_mask(uint32_t mascara)
{
    assert(etapa == RODANDO && mascara == VERDE);
    assert(instante == (inversoes + 1u) * PASSO_V);
    ++inversoes;
    niveis ^= mascara;
}

void gpio_put_masked(uint32_t mascara, uint32_t valor)
{
    assert(etapa == RODANDO && mascara == AZUL && leituras == atribuicoes + 1u);
    assert(instante == leituras * PASSO_B);
    assert(valor == (contato_fechado(instante) ? AZUL : 0u));
    ++atribuicoes;
    niveis = (niveis & ~mascara) | valor;
}

static void conferir_saidas(void)
{
    // Tempos esperados calculados à mão. O pulso de 243 a 247 ms deve sumir.
    const bool azul = (instante >= 10u && instante < 30u)
                   || (instante >= 900u && instante < 1300u)
                   || (instante >= 1500u && instante < 1750u);
    const bool verde = (instante / PASSO_V) % 2u != 0u;
    assert(niveis == (VIZINHO | (verde ? VERDE : 0u) | (azul ? AZUL : 0u)));
    assert(leituras == instante / PASSO_B && atribuicoes == leituras);
    assert(inversoes == instante / PASSO_V);
}

uint32_t tempo_ms(void)
{
    assert(etapa == RODANDO);
    conferir_saidas();
    if (relogio > 0u) {
        const unsigned proximo = (relogio - 1u) / PASSAGENS_POR_MS;
        if (proximo > instante) {
            // Em modo de registro, cada linha corresponde a um ms já processado.
            if (getenv("E03_REGISTRAR") != NULL) {
                printf("%u,%u,%u,%u\n", instante, (unsigned)!contato_fechado(instante),
                       (unsigned)((niveis & VERDE) != 0u), (unsigned)((niveis & AZUL) != 0u));
            }
            instante = proximo;
        }
        if (instante > DURACAO_MS) {
            printf("OK: %u ms, %u inversoes, %u leituras, %u comandos do azul.\n",
                   (unsigned)DURACAO_MS, inversoes, leituras, atribuicoes);
            exit(EXIT_SUCCESS);
        }
    }
    ++relogio;
    // O contador de 32 bits passa por zero no meio do pulso maior.
    return UINT32_MAX - (VOLTA_MS - 1u) + instante;
}

int main(void)
{
    uint32_t ref = 0u;
    // Uma leitura 3 ms atrasada deve conservar o próximo prazo em 20 ms.
    assert(venceu(PASSO_B + 3u, &ref, PASSO_B));
    assert(ref == PASSO_B && !venceu(2u * PASSO_B - 1u, &ref, PASSO_B));
    assert(venceu(2u * PASSO_B, &ref, PASSO_B));
    inicio_simulado();
    return EXIT_FAILURE;
}
