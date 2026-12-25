#include "pratica.h"
#include "parametros.h"
#include "intervalo.h"
#include "tempo.h"

void executar(void)
{
    // Cada atividade guarda a sua própria referência de tempo.
    uint32_t principal = tempo_ms();
    uint32_t auxiliar = principal;
    for (;;) {
        // A leitura comum é importante quando os dois prazos coincidem.
        const uint32_t agora = tempo_ms();
        if (venceu(agora, &principal, PASSO_PRINCIPAL_MS)) {
            atividade_principal();
        }
        // O 25º intervalo de 10 ms coincide com a primeira inversão do verde.
        // O segundo teste independente mantém a leitura de B nessa passagem.
        if (venceu(agora, &auxiliar, PASSO_AUXILIAR_MS)) {
            atividade_auxiliar();
        }
    }
}
