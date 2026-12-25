#ifndef PARAMETROS_E03_H
#define PARAMETROS_E03_H

// O verde deve piscar a 2 Hz. Duas inversões de 250 ms completam 500 ms.
// A leitura de B a cada 10 ms permite atualizar o azul 25 vezes por
// intervalo do verde, sem bloquear a execução por 250 ms.
enum {
    PASSO_PRINCIPAL_MS = 250,
    PASSO_AUXILIAR_MS = 10
};

// Um passo positivo faz cada prazo avançar após o atendimento.
_Static_assert(PASSO_PRINCIPAL_MS > 0 && PASSO_AUXILIAR_MS > 0, "Passo invalido");
#endif
