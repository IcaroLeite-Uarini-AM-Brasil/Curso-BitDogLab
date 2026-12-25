# P07 • Ler o botão A e observar a saída no GP18

**BitDogLab V5.3.1 · Pico W · C11 · um núcleo · sem FreeRTOS**

Mantenha o botão A pressionado e observe o LED vermelho central. Solte A e o LED se apagará na próxima atualização. A duração do pulso depende do toque. Nos ensaios P05 e P06, o programa determinava a duração de cada nível.

## O que muda na versão com GP18?

O P07 original usa a biblioteca compartilhada do Módulo 00 para ler A e comandar o LED vermelho. Esta variante mantém a decisão com `if` e `else` e acrescenta o GP18 para acompanhar o comando no osciloscópio. O projeto da variante fica em uma pasta própria e preserva o original.

| Entrada ou saída | GPIO | Função |
|---|---|---|
| Botão A | GP5 | Entrada com resistor de pull-up interno, ativa em nível baixo |
| Canal vermelho do LED central | GP13 | Saída ativa em nível alto |
| CH1 do osciloscópio | GP18 | Saída que acompanha o comando do canal vermelho |

O GP18 mostra a resposta do programa ao botão. O sinal elétrico bruto do botão está no GP5. O programa atualiza GP13 e GP18 em uma única escrita com máscara. Mantenha esses dois pinos separados.

## Como a decisão funciona

Em [botao.c](src/botao.c), a função `botao_a_pressionado()` retorna `!gpio_get(GP_BOTAO_A)`. O pull-up mantém a entrada em 1 com o botão solto. Pressionar A fecha o contato para o terra e leva a entrada a 0. O operador `!` converte esse zero em verdadeiro.

[exemplo.c](src/exemplo.c) usa a leitura uma vez por iteração. A função [saidas_definir](src/saidas.c) recebe o nível desejado. Ao soltar A, o comando volta a zero, sem guardar um estado de alternância.

Em [parametros.h](inc/parametros.h), a constante simbólica `INTERVALO_LEITURA_MS = 10` resulta em cerca de 100 consultas por segundo. A entrada pode mudar entre consultas, de modo que um toque muito curto pode passar despercebido. Esse intervalo, por si só, não garante a eliminação do repique mecânico.

## Compilar e gravar

<!-- INICIO-LOCAL -->
**Previsão para P07_GP18** — O botão A coloca o vermelho e GP18 em nível alto enquanto permanece pressionado. Deixe o GP18 livre de outros circuitos que comandem essa linha. Para medir, use o CH1 em GP18 com referência no GND confirmado. Faça a montagem com a placa desligada.

Abra o [código da prática](src/exemplo.c) e confira os módulos utilizados em [firmware.cmake](firmware.cmake). Esta prática usa C11, um núcleo e o Pico SDK 2.1.1.

- **Extensão Raspberry Pi Pico** — Em **Import Pico Project**, selecione a pasta deste exemplo, onde estão `CMakeLists.txt` e `pico_sdk_import.cmake`. Escolha Pico W (`pico_w`) e SDK 2.1.1. Use **Compile Project**. Com a placa em BOOTSEL, use **Run Project (USB)** da extensão Pico.
- **PowerShell** — Na mesma pasta, execute `cmake -P .\compilar.cmake`. Só avance se aparecer `UF2 pronto em`. O programa compilado fica em `build\P07_GP18.elf` e `build\P07_GP18.uf2`.

Para gravar pelo terminal, conecte apenas a placa em teste, segurando BOOTSEL ao ligar o USB. Solte BOOTSEL e confira a identificação do RP2040. Se o picotool estiver no PATH, use `picotool info -d` e depois `picotool load -v -x .\build\P07_GP18.elf`. Com a variável `$picotool` já definida, use `& $picotool` em lugar de `picotool`. Se aparecer a unidade RPI-RP2, outra opção é copiar somente o UF2 gerado para ela. Cada gravação substitui o programa anterior.
<!-- FIM-LOCAL -->

**Pelo módulo completo** — Na raiz de `BitDogLab_00`, use **Ctrl+Shift+B** e escolha **P07_GP18** ou execute o comando abaixo. Nessa modalidade o arquivo vai para a pasta `build` da raiz.

```powershell
cmake -DALVO=P07_GP18 -P .\Ferramentas\compilar.cmake
```

[Guia dos dois modos e gravação USB](../COMO_COMPILAR_E_EXECUTAR.md) · [Ficha de conferência](../CONFERENCIA.md)

## Conferir na placa

Mantenha a conexão confirmada nos ensaios anteriores, com a ponta do CH1 no GP18 e a garra no GND. Se precisar modificar a montagem, desligue a placa e desconecte as fontes antes de alterar as ligações. Mantenha o GP18 livre de outros dispositivos que possam comandar a linha.

| Ação | GP5 | Resultado de botao_a_pressionado() | LED vermelho | GP18 esperado |
|---|---|---|---|---|
| Soltar os dois botões | 1 | falso | Apagado | ≈ 0 V |
| Pressionar e manter A | 0 | verdadeiro | Aceso | ≈ 3,3 V |
| Pressionar somente B | 1 | falso | Apagado | ≈ 0 V |
| Pressionar A e B | 0 | verdadeiro | Aceso | ≈ 3,3 V |
| Soltar A mantendo B | 1 | falso | Apagado | ≈ 0 V |

## Capturar um toque no Agilent DSO-X 2012A

1. Selecione CH1, acoplamento CC, 1 V/div e 100 ms/div. Mantenha a atenuação do canal igual à da ponta.
2. Use disparo por borda de subida do CH1 em 1,65 V e referência de tempo central.
3. Com A solto, pressione **Single** no osciloscópio. Aguarde o instrumento ficar pronto para o disparo.
4. Dê um toque breve em A e solte. Se a descida ficar fora da tela, use 200 ms/div e repita a captura com **Single**.
5. Meça da subida à descida do pulso. Por exemplo, três divisões a 100 ms/div correspondem a 300 ms em nível alto. Este é um exemplo de leitura, sem duração obrigatória para o toque.

## Registro de bancada • GP18

[![Pulso positivo observado no GP18. A largura é de aproximadamente uma divisão a 100 ms/div, e a tensão máxima indicada é de 3,28 V.](figuras/P07_GP18_Osciloscopio.png)](figuras/P07_GP18_Osciloscopio.png)

[Conferir a fotografia original do Agilent DSO-X 2012A](fotos/P07_GP18_Botao_A.jpeg)

A figura amplia a grade e a área de medições do mesmo registro, com ajustes de perspectiva e contraste. A anotação de largura foi calculada pela grade. O osciloscópio exibiu diretamente a tensão máxima.

| Informação | Resultado | Como conferir |
|---|---|---|
| Tensão máxima | 3,28 V | Leitura de Máx(1) |
| Escala horizontal | 100 ms/div | Ajuste da base de tempo |
| Largura positiva | ≈ 100 ms | Aproximadamente uma divisão entre subida e descida |
| Frequência e período | Sem bordas | A captura mostra um pulso isolado |
| LED vermelho, B isolado e A + B | A confirmar em bancada | Observar a placa e testar as combinações |

### Por que aparece “Sem bordas”?

Há uma subida e uma descida. Para determinar o período, seria preciso encontrar duas subidas consecutivas ou duas descidas consecutivas. O intervalo de uma subida até a descida seguinte mede a **largura positiva**. A partir dessa largura, sozinha, não se pode atribuir frequência ou razão cíclica ao sinal.

No P05, os 100 ms correspondiam ao período completo de uma onda de 10 Hz. No P07, cerca de 100 ms representam o tempo em que a saída permaneceu em nível alto durante este toque. Outro toque pode produzir uma duração diferente.

A espera de 10 ms determina a cadência aproximada de leitura do botão. Como a entrada é consultada em instantes discretos, a largura no GP18 pode diferir um pouco do tempo físico de fechamento do contato em GP5.

### Como conferir a largura no instrumento

No menu **Meas**, escolha o CH1 como fonte e use **Type** para selecionar **+ Width** (largura positiva). Pressione **Entry** ou **Add Measurement**. Se a aquisição anterior ainda estiver disponível, meça sobre ela. Em seguida, repita o ensaio com um toque mais longo e compare as larguras.

[Guia prático da Keysight, série 2000 X, página 20](https://www.keysight.com/zz/en/assets/9018-03863/training-materials/9018-03863.pdf#page=20)

## Testes de lógica e firmware

O projeto foi compilado para pico_w em Release, Pico SDK 2.1.1 e GCC Arm 14.2.1. A compilação local gera o ELF e o UF2 na pasta `build`. A captura documenta o pulso de saída de um acionamento. As demais combinações podem ser registradas com a tabela acima.

O teste simulado verifica a inicialização, a polaridade do GP5, as duas saídas, a espera solicitada e a sequência de botões. Para repetir o teste com um compilador C nativo do computador e o gerador CMake disponível, use os comandos abaixo na pasta do projeto.

```powershell
cmake -S Testes -B build-testes -DCMAKE_BUILD_TYPE=Release
cmake --build build-testes --config Release
ctest --test-dir build-testes -C Release --output-on-failure
```

[Manual do osciloscópio, capítulo de controle da aquisição](https://www.keysight.com/br/pt/assets/9018-03426/user-manuals/9018-03426.pdf)
