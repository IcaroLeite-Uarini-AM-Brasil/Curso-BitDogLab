// Simulador no computador. As variáveis estáticas representam registradores e tempo.
#include "pico/stdlib.h"
#include "previsto.h"
#include <assert.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>

#ifdef NDEBUG
#error "Use testes com assert ativo"
#endif

int iniciar_firmware(void);

// Dois segundos cobrem a sequência de três cores e o início da repetição.
// O relógio cruza zero aos 100 ms para verificar a contagem na virada.
// O RP2040 tem GPIOs de banco 0 numeradas de 0 a 29.
enum { JANELA_MS = 2000, VIRADA_MS = 100, TOTAL_GPIO = 30 };
static uint32_t saidas, direcao, puxados, instante;
static bool relogio_iniciado;

void gpio_init(unsigned gpio)
{
    assert(gpio < TOTAL_GPIO);
}

void gpio_put(unsigned gpio, bool alto)
{
    if (alto) {
        saidas |= 1u << gpio;
    } else {
        saidas &= ~(1u << gpio);
    }
}

void gpio_set_dir(unsigned gpio, bool saida)
{
    if (saida) {
        direcao |= 1u << gpio;
    } else {
        direcao &= ~(1u << gpio);
    }
}

void gpio_pull_up(unsigned gpio)
{
    puxados |= 1u << gpio;
}

void gpio_xor_mask(uint32_t mascara)
{
    saidas ^= mascara;
}

bool gpio_get(unsigned gpio)
{
    uint32_t entradas = puxados;
    if (instante >= INICIO_A && instante < FIM_A) {
        entradas &= ~MASCARA_A;
    }
    if (instante >= INICIO_B && instante < FIM_B) {
        entradas &= ~MASCARA_B;
    }
    return (entradas & (1u << gpio)) != 0u;
}

static void conferir_e_avancar(void)
{
    const uint32_t previsao = esperado(instante);
    assert(direcao == SAIDAS);
    assert(puxados == ENTRADAS);
    if (saidas != previsao) {
        fprintf(stderr, "Falha em %" PRIu32 " ms. Saida %" PRIu32 ", esperado %" PRIu32 "\n",
                instante, saidas, previsao);
        exit(EXIT_FAILURE);
    }
    ++instante;
    if (instante == JANELA_MS) {
        printf("OK, %" PRIu32 " amostras\n", instante);
        exit(EXIT_SUCCESS);
    }
}

void tight_loop_contents(void)
{
    conferir_e_avancar();
}

void sleep_ms(uint32_t ms)
{
    assert(ms > 0u);
    for (uint32_t i = 0; i < ms; ++i) {
        conferir_e_avancar();
    }
}

uint32_t get_absolute_time(void)
{
    if (relogio_iniciado) {
        conferir_e_avancar();
    }
    relogio_iniciado = true;
    return UINT32_MAX - (VIRADA_MS - 1u) + instante;
}

uint32_t to_ms_since_boot(uint32_t t)
{
    return t;
}

int main(void)
{
    iniciar_firmware();
    return EXIT_FAILURE;
}
