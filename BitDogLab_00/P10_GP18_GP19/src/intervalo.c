#include "intervalo.h"

bool venceu(uint32_t agora, uint32_t *referencia, uint32_t passo_ms)
{
    // A diferença sem sinal mede o tempo decorrido mesmo na virada do contador,
    // desde que se faça a verificação antes de transcorrer uma volta inteira.
    if (agora - *referencia < passo_ms) {
        return false;
    }
    // Somar o intervalo ao prazo previsto evita acumular o atraso de cada passagem.
    *referencia += passo_ms;
    return true;
}
