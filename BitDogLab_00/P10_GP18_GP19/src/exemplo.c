#include "experimento.h"
#include "intervalo.h"
#include "parametros.h"
#include "saidas.h"
#include "tempo.h"

void executar(void)
{
    // Cada ritmo tem sua referência, mas ambos começam no mesmo instante.
    uint32_t verde = tempo_ms();
    uint32_t azul = verde;

    for (;;) {
        // Ler uma só vez evita comparar os prazos em milissegundos diferentes.
        const uint32_t agora = tempo_ms();
        uint32_t mascara = 0u;  // Nenhuma inversão solicitada nesta passagem.

        if (venceu(agora, &verde, PASSO_VERDE_MS)) {
            mascara |= PAR_VERDE;
        }
        // Aos 500 ms vencem o 2º passo do verde e o 5º do azul.
        // Um segundo if independente permite incluir os dois pares na máscara.
        if (venceu(agora, &azul, PASSO_AZUL_MS)) {
            mascara |= PAR_AZUL;
        }
        if (mascara != 0u) {
            saidas_inverter(mascara);
        }
    }
}
