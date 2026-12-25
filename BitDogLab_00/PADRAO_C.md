# Como ler os programas em C11

O Módulo 00 adota **programação estruturada e procedural**, com organização modular. As funções podem ter efeitos sobre as saídas da placa. A chamada de um procedimento, por exemplo, pode acender um LED sem devolver um valor ao programa.

## 1. Três formas de controlar o fluxo

| Estrutura | Abra | Observe |
|---|---|---|
| Sequência | [P02](P02/exemplo.c) | Acender, aguardar e apagar, nessa ordem. |
| Seleção | [P07](P07/exemplo.c) | O resultado de uma leitura do botão A escolhe um dos dois ramos de `if/else`. |
| Repetição | [P04](P04/exemplo.c) | O laço repete uma sequência de três chamadas de `mostrar_cor()`. |
| Duas condições independentes | [P10](P10/exemplo.c) | Dois `if` permitem atender aos dois prazos na mesma passagem. Aos 500 ms, os dois vencem juntos pela primeira vez. |

Leia P02 antes de P03. Os dois ligam e desligam o verde. P02 retorna depois de um único pulso. P03 repete a sequência indefinidamente. No código de entrada, o laço após `executar()` mantém o estado de saída dos programas que retornam.

## 2. Divida a tarefa em procedimentos

Em [P07](P07/exemplo.c), o procedimento local cuida da seleção. O laço cuida da repetição e do intervalo entre leituras.

```c
static void atualizar_vermelho(void)
{
    // A decisão tem dois caminhos. O botão é lido apenas uma vez.
    if (pressionado(BOTAO_A)) {
        led_definir(LED_VERMELHO, true);
    } else {
        led_definir(LED_VERMELHO, false);
    }
}
```

A função `pressionado()` devolve um valor lógico. O procedimento `led_definir()` recebe a cor e o comando. O qualificador `static` na função restringe seu uso a este arquivo. Em [P08](P08/exemplo.c) a ação pode ser expressa diretamente por `led_definir(LED_AZUL, pressionado(BOTAO_B))`. Compare as duas formas antes de acrescentar uma variável auxiliar.

## 3. Onde encontrar cada decisão?

| O que observar | Onde conferir |
|---|---|
| Identificar a frequência de 5 Hz | [P06/parametros.h](P06/parametros.h), constante `FREQUENCIA_HZ`. |
| Identificar a ordem das cores | [P04/exemplo.c](P04/exemplo.c), sequência de chamadas. |
| Conferir a GPIO de cada componente | [placa.h](Bibliotecas/inc/placa.h), nome simbólico do sinal. |
| Localizar o acesso à saída física | [placa.c](Bibliotecas/src/placa.c), sem duplicar a escrita em cada prática. |
| Identificar a leitura do relógio | [tempo.c](Bibliotecas/src/tempo.c), mantendo a [interface](Bibliotecas/inc/tempo.h). |
| Verificar se um prazo venceu | [intervalo.c](Bibliotecas/src/intervalo.c), que opera sobre tempo e referência, sem depender de GPIO. |
| Estudar o laço do exemplo de referência | [v1.c](Bibliotecas/execucao/v1.c) chama as duas atividades de [E03](E03/exemplo.c). |

A interface pública de um módulo fica em seu arquivo `.h`. Os detalhes internos ficam em `.c`. Os arquivos `parametros.h` apresentam as constantes de cada prática. P01 dispensa um arquivo vazio de parâmetros. Os fontes são compilados separadamente e ligados pelo CMake. Não se inclui um arquivo `.c` por meio de `#include`.

## 4. Que informação precisa ser guardada?

- **Conhecida na compilação.** Defina constantes inteiras como `LED_VERDE` e `PASSO_AZUL_MS` por meio de `enum`. Use nomes com unidade para as grandezas. Em P06, `_Static_assert` verifica se o meio período é inteiro na escala em milissegundos.
- **Usada uma vez.** Em P08, o resultado da leitura é passado diretamente à função que atualiza o LED. Em P09, o registrador da saída já mantém o nível que será invertido.
- **Consultada por duas decisões.** Em P10, `const uint32_t agora` armazena uma única leitura do relógio para os dois testes. O valor varia de uma passagem para a próxima.
- **Necessária entre passagens.** Em P10, `verde` e `azul` representam os instantes de referência de dois ritmos. Os dois são locais a `executar()` e ficam fora do laço.

Um objeto `const` pode ocupar memória. O número de variáveis escritas no código não revela, por si só, o uso de RAM. Confira as seções dos objetos e do executável em [Verificação](VERIFICACAO.md).

## 5. Leitura guiada

Abra [P06/parametros.h](P06/parametros.h) e leia o comentário que acompanha a frequência. Compare o período medido em P06 com o de P05. As duas práticas já têm parâmetros próprios.

Depois, acompanhe os dois testes de [P10/exemplo.c](P10/exemplo.c). Anote quais cores mudam aos 100, 250 e 500 ms. Confira sua previsão na ficha da [aula 00.10](Aulas/Aula_00_10_Experimentos.pdf).
