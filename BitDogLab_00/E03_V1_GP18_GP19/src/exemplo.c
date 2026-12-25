#include "pratica.h"
#include "botao.h"
#include "saidas.h"

void preparar_exemplo(void)
{
    // A variante independente inicializa apenas os pinos usados na prática.
    saidas_iniciar();
    botao_b_iniciar();
}

void atividade_principal(void)
{
    // Duas inversões de 250 ms formam um ciclo de 500 ms no verde e no CH1.
    verde_inverter();
}

void atividade_auxiliar(void)
{
    // A cada 10 ms a amostra de B comanda o azul e o CH2 até a próxima consulta.
    // Dispensa guardar uma cópia do estado do botão em outra variável.
    azul_definir(botao_b_pressionado());
}
