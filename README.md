# Curso BitDogLab • Do código ao osciloscópio

## Módulo I · Unidade 00 — Configuração da BitDogLab no VS Code

[![Configuração da BitDogLab](01_00/Ciclo_RGB_BitDogLab.png)](01_00/README.md)

**Comece aqui!** Esta unidade independente ensina a construir o ambiente de desenvolvimento em C desde uma pasta vazia até a execução do primeiro programa na BitDogLab.

Aprenda a configurar o VS Code, construir o CMakeLists.txt, instalar as ferramentas, compilar e gravar a Raspberry Pi Pico W.

| Material | Acesso |
|---|---|
| Configuração completa do zero | [Iniciar a unidade](01_00/README.md) |
| Guia detalhado de bancada | [Consultar o guia](01_00/GUIA.md) |
| Projeto independente | [Código-fonte](01_00/Independente/rgb_250) |
| Import Project | [Projeto para importação](01_00/Extensao/rgb_250) |
| Apostila de 29 páginas | [Abrir PDF](01_00/M01_U00_RGB_250.pdf) |
| Caderno interativo | [Acessar o caderno HTML](01_00/M01_U00_RGB_250.html) · Clique em **Download raw file** e abra o arquivo baixado no navegador. |
| Migração do SDK 2.1.1 para 2.3.1 | [Resultados experimentais](01_00/README.md#o-que-a-bancada-mostrou) |

> **Prática validada em bancada** com BitDogLab V5.3.1, Raspberry Pi Pico W, Windows e VS Code.

---

## Módulo 00 · Do código ao osciloscópio

**Como fazer dois LEDs piscarem em frequências diferentes usando um único núcleo?** Na BitDogLab, o LED verde completa dois ciclos por segundo e o azul completa cinco. A captura abaixo mostra os dois sinais medidos no conector de expansão.

[Começar as 12 aulas](BitDogLab_00/README.md#aulas) · [Escolher um programa](#os-18-programas) · [Abrir o guia do VS Code](BitDogLab_00/Guia_BitDogLab_00_VSCode.pdf) · [Consultar os arquivos](ARQUIVOS.md)

[![Bancada do P10. O canal amarelo mede 2 Hz e o verde mede 5 Hz.](BitDogLab_00/P10_GP18_GP19/figuras/P10_Medicoes_CH1_CH2.png)](BitDogLab_00/P10_GP18_GP19/README.md)

*P10 na BitDogLab V5.3.1. A cor do traço identifica o canal do instrumento. CH1, amarelo, acompanha o LED verde em GP18. CH2, verde, acompanha o LED azul em GP19.*

No [código do P10](BitDogLab_00/P10_GP18_GP19/src/exemplo.c), dois `if` independentes verificam o mesmo instante. O primeiro pede uma inversão a cada **250 ms** e o segundo, a cada **100 ms**. Aos 500 ms os dois prazos vencem juntos. A máscara reúne as duas mudanças em uma única escrita. Duas inversões formam um ciclo, daí os períodos de **500 ms** e **200 ms**.

[Ver a fotografia original](BitDogLab_00/P10_GP18_GP19/fotos/P10_Medicoes_CH1_CH2_Original.jpeg) · [Ler as constantes](BitDogLab_00/P10_GP18_GP19/inc/parametros.h) · [Comparar as sete medições](BitDogLab_00/BANCADA.md)

## Primeira prática

O Módulo 00 apresenta o RP2040 da Raspberry Pi Pico W com **C11 estruturado e procedural, um núcleo e o Pico SDK, sem FreeRTOS**. Para começar, use a BitDogLab e um cabo USB de dados. A primeira prática dispensa o osciloscópio.

1. Instale o VS Code e a extensão **Raspberry Pi Pico**. Consulte o [guia de preparação](BitDogLab_00/COMO_COMPILAR_E_EXECUTAR.md) para configurar o SDK 2.1.1 e as ferramentas de compilação.
2. Baixe o curso em **Code → Download ZIP** e extraia o conteúdo. Abra a pasta **BitDogLab_00** no VS Code. Pressione **Ctrl+Shift+B** e selecione **P01**. Confira se apareceu `build/P01.uf2`.
3. Siga as [instruções de gravação por USB](BitDogLab_00/COMO_COMPILAR_E_EXECUTAR.md#4-gravar-e-executar). A gravação substitui o programa da placa. O verde do LED central deverá permanecer aceso.

**Pela extensão Pico** abra uma janela nova, use **Import Project** em `BitDogLab_00/P01` e escolha **Compile Project**. Com a placa em BOOTSEL, use **Run Project (USB)**. Preserve a pasta do módulo ou [exporte a prática independente](BitDogLab_00/COMO_COMPILAR_E_EXECUTAR.md#8-distribuir-um-projeto).

**Pelo PowerShell** abra o terminal na pasta `BitDogLab_00` com o CMake disponível. O comando a seguir compila o mesmo P01.

```powershell
cmake -DALVO=P01 -P .\Ferramentas\compilar.cmake
```

## Os 18 programas

Cada nome abre um roteiro. A coluna da direita leva ao código adaptado e às instruções para medir. Antes de ligar as pontas, confira a [pinagem, o terra comum e a montagem](BitDogLab_00/PINAGEM.md). As variantes comandam as saídas de prova pelo programa.

| Prática | O que investigar | Versão para o osciloscópio |
|---|---|---|
| [P01](BitDogLab_00/P01/README.md) | O que mantém o LED verde aceso depois que a função retorna? | — |
| [P02](BitDogLab_00/P02/README.md) | Como produzir um único pulso de um segundo na partida? | — |
| [P03](BitDogLab_00/P03/README.md) | Por que duas esperas de 500 ms produzem 1 Hz? | — |
| [P04](BitDogLab_00/P04/README.md) | Como repetir a sequência vermelho, verde e azul com uma função? | — |
| [P05](BitDogLab_00/P05/README.md) | O que muda ao reduzir cada espera para 50 ms? | [P05_GP18 • 10 Hz](BitDogLab_00/P05_GP18/README.md) |
| [P06](BitDogLab_00/P06/README.md) | Como o compilador calcula o meio período a partir da frequência? | [P06_GP18 • 5 Hz](BitDogLab_00/P06_GP18/README.md) |
| [P07](BitDogLab_00/P07/README.md) | Como o botão A seleciona um dos dois caminhos de um `if`? | [P07_GP18 • botão A](BitDogLab_00/P07_GP18/README.md) |
| [P08](BitDogLab_00/P08/README.md) | Como passar a leitura de B diretamente à função de saída? | [P08_GP18 • botão B](BitDogLab_00/P08_GP18/README.md) |
| [P09](BitDogLab_00/P09/README.md) | Por que quatro inversões por segundo produzem dois ciclos? | [P09_GP18 • 2 Hz](BitDogLab_00/P09_GP18/README.md) |
| [P10](BitDogLab_00/P10/README.md) | Como atender a dois prazos na mesma passagem pelo laço? | [P10_GP18_GP19 • 2 e 5 Hz](BitDogLab_00/P10_GP18_GP19/README.md) |
| [E03_V1](BitDogLab_00/E03/README.md) | O LED verde mantém o ritmo enquanto o botão B controla o azul? | [E03_V1_GP18_GP19 • 2 Hz e toque](BitDogLab_00/E03_V1_GP18_GP19/README.md) |

São **dez práticas, um exemplo de referência e sete variantes de medição**. A pasta `E03` corresponde ao alvo `E03_V1`. A opção `TODOS` compila o conjunto. Grave apenas um firmware de cada vez.

## Do P10 ao E03

[![Experiência E03. O traço amarelo sobe durante um pulso isolado do botão B no canal verde.](BitDogLab_00/E03_V1_GP18_GP19/figuras/E03_V1_Pulso_B.png)](BitDogLab_00/E03_V1_GP18_GP19/README.md)

No P10, o segundo canal segue o relógio. No [E03](BitDogLab_00/E03_V1_GP18_GP19/src/exemplo.c), ele acompanha o botão B, lido a cada 10 ms. O primeiro canal mantém o período de 500 ms.

**Desafio de bancada** · Com apenas um pulso visível no CH2, qual medida descreve o toque? A grade indica cerca de 1,4 divisão de 100 ms, ou **140 ms por estimativa**. Repita com **+Largura** no CH2, varie o tempo de pressão e confira o período do CH1. [Registre seu resultado na ficha](BitDogLab_00/CONFERENCIA.md).

## Como estudar e conferir o projeto

| Quero… | Onde começar |
|---|---|
| Conhecer a placa e o RP2040 | [Aulas 00.01 a 00.06](BitDogLab_00/README.md#aulas) e [fotografia da placa na aula 00.02](BitDogLab_00/Aulas/Aula_00_02.pdf) |
| Ler um programa modular em C | [Aula 00.08](BitDogLab_00/Aulas/Aula_00_08_C_Modular.pdf), [funções e constantes](BitDogLab_00/PADRAO_C.md) e [bibliotecas](ARQUIVOS.md#bibliotecas) |
| Resolver um erro de compilação ou gravação | [Guia do VS Code](BitDogLab_00/Guia_BitDogLab_00_VSCode.pdf) e [aula 00.12](BitDogLab_00/Aulas/Aula_00_12_Diagnostico.pdf) |
| Comparar previsões e medições | [Aula 00.11](BitDogLab_00/Aulas/Aula_00_11_Osciloscopio.pdf), [fotos originais e painéis](BitDogLab_00/BANCADA.md) |
| Reproduzir os testes | [Resultados e comandos](BitDogLab_00/VERIFICACAO.md), [testes em C](BitDogLab_00/Testes/teste.c) e [previsões](BitDogLab_00/Testes/previsto.c) |
| Localizar qualquer arquivo | [Índice comentado](ARQUIVOS.md) e [fontes e créditos](FONTES.md) |

**Verificação desta edição** · Os 18 programas compilaram para a Pico W e os 18 testes de lógica passaram no computador. Há registros de bancada para as sete variantes. A [verificação](BitDogLab_00/VERIFICACAO.md) detalha os ambientes usados e o alcance de cada teste.

Para relatar um problema, indique a prática, a revisão da placa, o sistema, o SDK, a forma de compilação e a primeira mensagem de erro. Remova dados pessoais e credenciais das capturas e dos registros antes de compartilhar.
