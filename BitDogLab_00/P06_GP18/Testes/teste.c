#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "experimento.h"
#include "saidas.h"
#include "tempo.h"
#include "hardware/gpio.h"

// O teste usa referências independentes das constantes da aplicação.
enum { PINOS = (1u << 11) | (1u << 18), DURACAO_MS = 100, CICLOS = 10 };
static enum { INICIO, PREPARAR, HABILITAR, ESCREVER, ESPERAR } etapa;
static unsigned intervalos;

void gpio_init_mask(uint32_t mascara)
{
    assert(etapa == INICIO && mascara == PINOS);
    etapa = PREPARAR;
}

void gpio_set_dir_out_masked(uint32_t mascara)
{
    assert(etapa == HABILITAR && mascara == PINOS);
    etapa = ESCREVER;
}

void gpio_put_masked(uint32_t mascara, uint32_t niveis)
{
    assert(mascara == PINOS);
    if (etapa == PREPARAR) {
        assert(niveis == 0u);
        etapa = HABILITAR;
        return;
    }
    assert(etapa == ESCREVER);
    assert(niveis == ((intervalos % 2u == 0u) ? PINOS : 0u));
    etapa = ESPERAR;
}

void esperar_ms(uint32_t duracao_ms)
{
    assert(etapa == ESPERAR && duracao_ms == DURACAO_MS);
    etapa = ESCREVER;
    if (++intervalos == 2u * CICLOS) {
        puts("OK - 10 ciclos simulados em GP11 e GP18, 100 ms por nivel.");
        exit(EXIT_SUCCESS);
    }
}

int main(void)
{
    saidas_iniciar();
    executar();
    return EXIT_FAILURE;
}
