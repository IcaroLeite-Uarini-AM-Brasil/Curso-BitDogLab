#include "experimento.h"
#include "parametros.h"
#include "placa.h"
#include "tempo.h"
#include "intervalo.h"

void executar(void)
{
    // Cada prazo precisa de sua referência. A origem é a mesma.
    uint32_t verde = tempo_ms();
    uint32_t azul = verde;

    for (;;) {
        // Um único instante torna a comparação dos dois prazos consistente.
        const uint32_t agora = tempo_ms();
        if (venceu(agora, &verde, PASSO_VERDE_MS)) {
            led_inverter(LED_VERDE);
        }
        // Aos 500 ms, vencem o 2º passo do verde e o 5º do azul.
        // Dois if independentes atendem ambos na mesma passagem.
        // Um else if adiaria o segundo atendimento para a próxima passagem.
        if (venceu(agora, &azul, PASSO_AZUL_MS)) {
            led_inverter(LED_AZUL);
        }
    }
}
