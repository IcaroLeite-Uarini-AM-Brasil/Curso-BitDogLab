# P08 • O botão B controla o LED azul e a saída GP18

**BitDogLab V5.3.1 · Pico W · C11 · um núcleo · sem FreeRTOS**

Pressione B e mantenha-o pressionado. O canal azul do LED central acende e o GP18 vai para nível alto. Solte B e observe o retorno ao nível baixo. Teste A isoladamente e depois com B pressionado.

## O que muda em relação ao P07?

| Característica | P07_GP18 | P08_GP18 |
|---|---|---|
| Entrada com pull-up | A no GP5 | B no GP6 |
| Saída visual | Vermelho no GP13 | Azul no GP12 |
| Comando da saída | Decisão explícita com `if` e `else` | Uso direto do valor booleano |
| Saída para o CH1 | GP18 | GP18 |
| Espera entre consultas | 10 ms | 10 ms |

O P08 original do módulo controla o canal azul com `led_definir(LED_AZUL, pressionado(BOTAO_B))`. Nesta variante, a função de saída escreve também no GP18. O sinal no osciloscópio acompanha a resposta do programa. O contato elétrico do botão está no GP6.

## Da entrada à saída

Em [botao.c](src/botao.c), o resistor de pull-up mantém a entrada alta com B solto. Ao pressionar B, o nível elétrico passa a zero. A expressão `!gpio_get(GP_BOTAO_B)` devolve verdadeiro quando B está pressionado.

Em [exemplo.c](src/exemplo.c), a função que atualiza a cor passa essa resposta diretamente à função de saída.

```c
static void atualizar_azul(void)
{
    // A própria resposta booleana de botao_b_pressionado() serve como comando.
    saidas_definir(botao_b_pressionado());
}
```

O botão é consultado uma vez por iteração. Como os dois caminhos do P07 apenas escolhiam entre verdadeiro e falso, a função pode transmitir diretamente o resultado lógico. Essa forma dispensa uma variável intermediária. A função [saidas_definir](src/saidas.c) atualiza GP12 e GP18 com uma única escrita mascarada. Mantenha os dois pinos separados.

A constante `INTERVALO_LEITURA_MS`, definida em [parametros.h](inc/parametros.h), mantém uma pausa de 10 ms como no P07. O programa consulta o botão cerca de 100 vezes por segundo. A duração do pulso na saída depende do toque. Uma pausa simples não garante a eliminação do repique mecânico.

## Compilar e gravar

<!-- INICIO-LOCAL -->
**Previsão para P08_GP18** — O botão B coloca o azul e GP18 em nível alto enquanto permanece pressionado. Deixe o GP18 livre de outros circuitos que comandem essa linha. Para medir, use o CH1 em GP18 com referência no GND confirmado. Faça a montagem com a placa desligada.

Abra o [código da prática](src/exemplo.c) e confira os módulos utilizados em [firmware.cmake](firmware.cmake). Esta prática usa C11, um núcleo e o Pico SDK 2.1.1.

- **Extensão Raspberry Pi Pico** — Em **Import Pico Project**, selecione a pasta deste exemplo, onde estão `CMakeLists.txt` e `pico_sdk_import.cmake`. Escolha Pico W (`pico_w`) e SDK 2.1.1. Use **Compile Project**. Com a placa em BOOTSEL, use **Run Project (USB)** da extensão Pico.
- **PowerShell** — Na mesma pasta, execute `cmake -P .\compilar.cmake`. Só avance se aparecer `UF2 pronto em`. O programa compilado fica em `build\P08_GP18.elf` e `build\P08_GP18.uf2`.

Para gravar pelo terminal, conecte apenas a placa em teste, segurando BOOTSEL ao ligar o USB. Solte BOOTSEL e confira a identificação do RP2040. Se o picotool estiver no PATH, use `picotool info -d` e depois `picotool load -v -x .\build\P08_GP18.elf`. Com a variável `$picotool` já definida, use `& $picotool` em lugar de `picotool`. Se aparecer a unidade RPI-RP2, outra opção é copiar somente o UF2 gerado para ela. Cada gravação substitui o programa anterior.
<!-- FIM-LOCAL -->

**Pelo módulo completo** — Na raiz de `BitDogLab_00`, use **Ctrl+Shift+B** e escolha **P08_GP18** ou execute o comando abaixo. Nessa modalidade o arquivo vai para a pasta `build` da raiz.

```powershell
cmake -DALVO=P08_GP18 -P .\Ferramentas\compilar.cmake
```

[Guia dos dois modos e gravação USB](../COMO_COMPILAR_E_EXECUTAR.md) · [Ficha de conferência](../CONFERENCIA.md)

## Conferir na placa

Mantenha a conexão confirmada nos ensaios anteriores, com a ponta do CH1 no GP18 e a garra no GND. Se precisar modificar a montagem, desligue a placa e desconecte as fontes antes de alterar as ligações. Mantenha o GP18 livre de outros dispositivos que possam comandar a linha.

| Ação | GP6 | Resultado de botao_b_pressionado() | LED azul | GP18 esperado |
|---|---|---|---|---|
| Soltar os dois botões | 1 | falso | Apagado | ≈ 0 V |
| Pressionar e manter B | 0 | verdadeiro | Aceso | ≈ 3,3 V |
| Pressionar somente A | 1 | falso | Apagado | ≈ 0 V |
| Pressionar A e B | 0 | verdadeiro | Aceso | ≈ 3,3 V |
| Soltar B mantendo A | 1 | falso | Apagado | ≈ 0 V |

## Capturar um toque no Agilent DSO-X 2012A

1. Selecione CH1, acoplamento CC, 1 V/div e 100 ms/div. Mantenha a atenuação do canal igual à da ponta.
2. Use disparo por borda de subida do CH1 em 1,65 V e referência de tempo central.
3. Com B solto, pressione **Single** no osciloscópio. Aguarde o instrumento ficar pronto para o disparo.
4. Dê um toque breve em B e solte. Se a descida ficar fora da tela, use 200 ms/div e repita a captura com **Single**.
5. Meça da subida à descida do pulso. Por exemplo, três divisões a 100 ms/div correspondem a 300 ms em nível alto. Este é um exemplo de leitura, sem duração obrigatória para o toque.

Para medir um único pulso, selecione **Meas**, fonte CH1 e **Type → + Width** (largura positiva). Confirme em **Entry**. Compare a duração de dois toques diferentes. Se apenas um pulso estiver visível, o período e a frequência podem ficar indisponíveis.

## Registro de bancada • Pulso no GP18

[![P08. Pulso de cerca de 210 ms, com tensão máxima de 3,27 V no canal 1. A grade e as leituras vêm da fotografia do ensaio.](figuras/P08_GP18_Osciloscopio.png)](figuras/P08_GP18_Osciloscopio.png)

[Conferir a fotografia original do Agilent DSO-X 2012A](fotos/P08_GP18_Botao_B.jpeg)

A figura apresenta a grade alinhada e o quadro de medições ampliado. A leitura de **3,27 V** aparece em Máx(1). A largura de **aproximadamente 210 ms** é uma estimativa pela grade. A distância entre a subida e a descida ocupa cerca de 2,1 divisões a 100 ms/div.

| Ensaio | Máxima no CH1 | Divisões em nível alto | Largura estimada |
|---|---:|---:|---:|
| P07_GP18 • botão A | 3,28 V | ≈ 1 | ≈ 100 ms |
| P08_GP18 • botão B | 3,27 V | ≈ 2,1 | ≈ 210 ms |

A espera programada entre consultas é de 10 ms nas duas práticas. Os toques tiveram durações diferentes. Essa comparação não mede o tempo de execução do `if/else` do P07 nem o da expressão booleana do P08.

### Por que aparece “Sem bordas”?

O visor mostra uma subida e uma descida. Podemos medir o intervalo em nível alto. Para obter um período seriam necessárias duas subidas ou duas descidas consecutivas. A captura de um pulso isolado não determina frequência nem razão cíclica.

No CH1, selecione a largura positiva (**+ Width**) para comparar a medição automática com a estimativa pela grade. O sinal observado é a resposta no GP18, amostrada pelo programa a partir de B. Por isso a largura pode diferir ligeiramente do tempo de fechamento do contato mecânico no GP6.

### Conferência complementar

- [x] Registrar um pulso de saída e a tensão máxima no CH1.
- [ ] Conferir se o LED azul acompanha B enquanto ele fica pressionado.
- [ ] Verificar se A isolado deixa a saída baixa e se, com A e B pressionados, soltar B apaga o LED mesmo com A ainda pressionado.

## Testes de lógica e firmware

O projeto foi compilado para pico_w em Release, Pico SDK 2.1.1 e GCC Arm 14.2.1. A compilação local gera o ELF e o UF2 na pasta `build`. A fotografia documenta uma captura do pulso de saída. As verificações adicionais dos botões e do LED constam da lista de conferência.

O teste simulado verifica a inicialização, a polaridade do GP6, as duas saídas, a espera solicitada e a sequência de botões. Para repetir o teste com um compilador C nativo do computador e o gerador CMake disponível, use os comandos abaixo na pasta do projeto.

```powershell
cmake -S Testes -B build-testes -DCMAKE_BUILD_TYPE=Release
cmake --build build-testes --config Release
ctest --test-dir build-testes -C Release --output-on-failure
```

[Manual do osciloscópio, capítulo de controle da aquisição](https://www.keysight.com/br/pt/assets/9018-03426/user-manuals/9018-03426.pdf)

[Guia prático da Keysight, medição de largura positiva, página 20](https://www.keysight.com/zz/en/assets/9018-03863/training-materials/9018-03863.pdf#page=20)
