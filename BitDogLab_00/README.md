# Módulo 00 • Conhecendo a BitDogLab

**BitDogLab V5.3.1 · Pico W · RP2040 · C11 · um núcleo · sem FreeRTOS**

[Início do curso](../README.md) · [Guia ilustrado](Guia_BitDogLab_00_VSCode.pdf) · [Mapa das GPIOs](PINAGEM.md) · [Medições da bancada](BANCADA.md)

[Guia de compilação e gravação](COMO_COMPILAR_E_EXECUTAR.md) · [Como ler os programas](PADRAO_C.md) · [Conferência individual](CONFERENCIA.md) · [Testes desta edição](VERIFICACAO.md)

As 12 aulas usam dez práticas, o exemplo de referência E03_V1 e sete variantes para o osciloscópio. Você pode abrir o módulo inteiro ou importar um único programa. Os dois modos compilam os mesmos arquivos C.

| Objetivo | Pasta escolhida | Como fazer |
|---|---|---|
| Gravar um exemplo com a extensão Raspberry Pi Pico | A pasta da prática, por exemplo `P09_GP18` | **Import Pico Project → Compile Project → Run Project (USB)** |
| Escolher o programa em uma lista do VS Code | `BitDogLab_00` | **Ctrl+Shift+B** e escolha o alvo |
| Usar o PowerShell para um alvo do módulo | `BitDogLab_00` | `cmake -DALVO=P09_GP18 -P Ferramentas/compilar.cmake` |
| Compilar a partir da pasta da prática | `P09_GP18` ou qualquer outra prática | `cmake -P compilar.cmake` |
| Preparar uma cópia independente para um aluno | `BitDogLab_00` | **Terminal → Executar Tarefa → Módulo 00 \| Exportar ZIP independente** |

**Primeira experiência** — Escolha [P01](P01/README.md) para deixar o LED verde aceso. Para medir o sinal de 2 Hz no conector de expansão, use [P09_GP18](P09_GP18/README.md). Com a placa em BOOTSEL, o botão de gravação fica no painel da extensão Pico.

Cada firmware representa uma experiência separada. **TODOS** compila os 18 programas e não grava a placa. Consulte a [tabela de pastas e alvos](COMO_COMPILAR_E_EXECUTAR.md#5-escolher-outro-programa) antes de selecionar o arquivo.

## Caminho de estudo

1. Comece pelas [12 aulas](#aulas). Na primeira leitura, identifique a placa e diferencie o número da GPIO do pino físico.
2. Execute [P01 a P10](#dez-experimentos-da-aula-0010). Em cada prática, registre o que espera observar antes de gravar.
3. Compare o [E03 original](E03/README.md) com a [versão para dois canais](E03_V1_GP18_GP19/README.md). A partir do P05, cada prática também tem uma versão para medição.

## Experimentos com osciloscópio

**Do P10 ao botão B** — Conserve as pontas em GP18 e GP19. Use [E03_V1_GP18_GP19](E03_V1_GP18_GP19/README.md) para observar o pulso que acompanha B enquanto o verde mantém 2 Hz. A [figura da simulação](E03_V1_GP18_GP19/figuras/E03_V1_Botao_B.png) ajuda a preparar a captura com disparo no CH2.

Na [primeira captura do E03 V1](E03_V1_GP18_GP19/figuras/E03_V1_Pulso_B.png), o CH1 indica 2,0000 Hz e 500,0 ms. A grade permite estimar a largura do pulso isolado no CH2 em 140 ms. Compare a captura com a simulação e confira por que a medição adequada para o CH2 é **+Largura**.

**Dois sinais na mesma tela** — Importe [P10_GP18_GP19](P10_GP18_GP19/README.md) para usar os dois canais. Veja o [diagrama previsto](P10_GP18_GP19/figuras/P10_Dois_Ritmos.png) antes de medir. O P10 original aciona apenas os canais verde e azul do LED.

| Variante | Como o programa controla GP18 | Comparação proposta |
|---|---|---|
| [P05_GP18](P05_GP18/README.md) | Verde e GP18 em fase a 10 Hz | Contar 50 ms em cada nível |
| [P06_GP18](P06_GP18/README.md) | Verde e GP18 em fase a 5 Hz | Calcular o meio período a partir da frequência |
| [P07_GP18](P07_GP18/README.md) | Vermelho e GP18 seguem o botão A | Medir a largura do pulso de um toque |
| [P08_GP18](P08_GP18/README.md) | Azul e GP18 seguem o botão B | Comparar os botões e os tempos de acionamento |
| [P09_GP18](P09_GP18/README.md) | Verde e GP18 invertidos em conjunto a 2 Hz | Distinguir quatro inversões de dois ciclos por segundo |
| [P10_GP18_GP19](P10_GP18_GP19/README.md) | GP18 acompanha o verde e GP19 acompanha o azul | Ver dois ciclos de CH1 e cinco de CH2 no mesmo segundo |
| [E03_V1_GP18_GP19](E03_V1_GP18_GP19/README.md) | Verde em GP18 e resposta ao botão B em GP19 | Comparar o período no CH1 com a largura do pulso no CH2 |

Os registros de [P05 e P06](Ensaios_P05_P06/README.md), [P07](P07_GP18/README.md), [P08](P08_GP18/README.md), [P09](P09_GP18/README.md) e [P10 de dois canais](P10_GP18_GP19/README.md) incluem as fotos originais e figuras de leitura. No [P09_GP18](P09_GP18/figuras/P09_GP18_Osciloscopio.png), o CH1 indicou 2,0000 Hz, 500,0 ms e máxima de 3,28 V. No [P10](P10/README.md), o verde mantém os 2 Hz e o azul introduz o segundo ritmo.

O [primeiro registro do P10](P10_GP18_GP19/figuras/P10_GP18_GP19_Osciloscopio.png) traz a máxima de 3,27 V do CH1 e permite estimar o período do CH2. O [segundo registro](P10_GP18_GP19/figuras/P10_Medicoes_CH1_CH2.png) mostra as quatro medições automáticas. O CH1 indica **2,0000 Hz e 500,0 ms** e o CH2 indica **5,000 Hz e 200,0 ms**. Compare quantas divisões separam as linhas laranja em cada foto.

## Aulas

| Aula | PDF | Material de apoio |
|---|---|---|
| 00.01 | [Sistemas embarcados](Aulas/Aula_00_01.pdf) | Plano de aula · entrada, processamento e saída |
| 00.02 | [A BitDogLab de perto](Aulas/Aula_00_02.pdf) | Plano de aula · reconhecimento físico |
| 00.03 | [Raspberry Pi Pico W](Aulas/Aula_00_03.pdf) | Plano de aula · módulo e placa de desenvolvimento |
| 00.04 | [Arquitetura do RP2040](Aulas/Aula_00_04.pdf) | Plano de aula · processador e periféricos |
| 00.05 | [Memória e estado](Aulas/Aula_00_05_Memoria.pdf) | [Parâmetros do E03](E03/parametros.h) |
| 00.06 | [Mapa das GPIOs](Aulas/Aula_00_06_GPIOs.pdf) | [Mapa do programa](Bibliotecas/inc/placa.h) |
| 00.07 | [Ambiente de desenvolvimento](Aulas/Aula_00_07_Ambiente.pdf) | [Configuração](CMakeLists.txt) |
| 00.08 | [Projeto modular em C](Aulas/Aula_00_08_C_Modular.pdf) | [Programa principal do E03](Bibliotecas/src/main.c) |
| 00.09 | [Da compilação à execução](Aulas/Aula_00_09_Gravacao.pdf) | [Exemplo de referência](E03/README.md) |
| 00.10 | [Experimentos de bancada](Aulas/Aula_00_10_Experimentos.pdf) | [Primeiro experimento](P01/README.md) |
| 00.11 | [Osciloscópio e medição](Aulas/Aula_00_11_Osciloscopio.pdf) | [Medição em dois canais](E03_V1_GP18_GP19/README.md) |
| 00.12 | [Diagnóstico de problemas](Aulas/Aula_00_12_Diagnostico.pdf) | [Simulação no computador](Testes/teste.c) |

## Dez experimentos da aula 00.10

Os identificadores P01 a P10 são próprios desta aula. [E03_V1](E03/README.md) é a referência para as aulas sobre memória, funções, medição e diagnóstico. P03 e E03_V1 têm comportamentos diferentes.

| Pasta | Aplicação | Resultado previsto |
|---|---|---|
| [P01](P01/README.md) | [Acender o verde](P01/exemplo.c) | O verde fica aceso até reiniciar ou gravar outro programa. |
| [P02](P02/README.md) | [Apagar após um segundo](P02/exemplo.c) | O verde acende na partida e se apaga após cerca de um segundo. |
| [P03](P03/README.md) | [Piscar o verde](P03/exemplo.c) | 500 ms aceso e 500 ms apagado dão um ciclo nominal de 1 s. |
| [P04](P04/README.md) | [Percorrer as três cores](P04/exemplo.c) | Vermelho, verde e azul se sucedem. Cada cor permanece ativa por 500 ms. |
| [P05](P05/README.md) | [Gerar uma onda quadrada](P05/exemplo.c) | 50 ms em cada nível. A frequência nominal é 10 Hz e a razão cíclica é 50%. |
| [P06](P06/README.md) | [Configurar por frequência](P06/exemplo.c) | A frequência de 5 Hz resulta em duas esperas de 100 ms por ciclo. |
| [P07](P07/README.md) | [Ler o botão A](P07/exemplo.c) | O vermelho acende enquanto A está pressionado. O driver converte o nível baixo em verdadeiro. |
| [P08](P08/README.md) | [Comandar o azul com B](P08/exemplo.c) | O azul acompanha o botão B. O botão A não participa desta regra. |
| [P09](P09/README.md) | [Inverter sem duplicar o estado](P09/exemplo.c) | O verde começa apagado e troca de nível a cada 250 ms. A frequência nominal é 2 Hz. |
| [P10](P10/README.md) | [Manter dois ritmos](P10/exemplo.c) | O verde muda a cada 250 ms (2 Hz) e o azul a cada 100 ms (5 Hz). |

## Como acompanhar o código

Nas práticas P01 a P10, comece em [inicio.c](Bibliotecas/src/inicio.c). A função `main()` chama a inicialização da placa e o procedimento `executar()` do exemplo selecionado. [Placa](Bibliotecas/src/placa.c) reúne o acesso aos GPIOs. [Tempo](Bibliotecas/src/tempo.c) separa a leitura do relógio e a espera. [Intervalo](Bibliotecas/src/intervalo.c) decide se um prazo venceu.

No [E03_V1](E03/README.md), acompanhe [main.c](Bibliotecas/src/main.c), o [laço V1](Bibliotecas/execucao/v1.c) e as [duas atividades](E03/exemplo.c). A preparação específica deste exemplo é vazia porque `placa_iniciar()` já fez a inicialização necessária. O verde pisca a 2 Hz e o azul acompanha B, amostrado a cada 10 ms.

O mapa adotado no código usa GP11 para verde, GP12 para azul, GP13 para vermelho, GP5 para A, GP6 para B e GP22 para o botão do joystick. As entradas têm pull-up e são ativas em nível baixo. O botão do joystick é inicializado, mas sua ação não é exercitada nestas práticas. A confirmação física das cores e dos botões A e B integra a bancada. Os números GP designam GPIOs do RP2040, sem relação direta com a numeração física do conector.

## Registro dos ensaios

Preencha a ficha por programa e por aula. A compilação cruzada e a simulação estão documentadas em [Verificação](VERIFICACAO.md). Registre as medições observadas na sua unidade separadamente das previsões.

## Referências

- [Pico SDK 2.1.1](https://github.com/raspberrypi/pico-sdk/tree/2.1.1)
- [GPIO e periféricos no Pico SDK](https://www.raspberrypi.com/documentation/pico-sdk/hardware.html)
- [Extensão Raspberry Pi Pico para VS Code](https://github.com/raspberrypi/pico-vscode)
- [Tarefas do VS Code](https://code.visualstudio.com/docs/debugtest/tasks)
- [Projetos de hardware da equipe BitDogLab](https://github.com/BitDogLab/BitDogLab/blob/main/pcb-prototyping/README.md)
