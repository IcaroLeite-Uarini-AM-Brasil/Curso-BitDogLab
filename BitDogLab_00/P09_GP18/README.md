# P09 • Inverter duas saídas sem duplicar o estado

**BitDogLab V5.3.1 · Pico W · RP2040 · C11 · um núcleo · sem FreeRTOS**

Observe o LED verde e a forma de onda no GP18. A cada 250 ms o programa troca o nível das duas saídas. Quantas inversões são necessárias para voltar ao nível inicial?

## O que muda no código?

| Prática | Quem determina a mudança de nível? | Operação |
|---|---|---|
| P05 e P06 com GP18 | Duas esperas por ciclo | Escrita explícita de cada nível |
| P07 e P08 com GP18 | O programa consulta o botão | A saída acompanha a resposta da leitura |
| P09 original | Uma espera de 250 ms por inversão | Inversão do canal verde no GP11 |
| P09_GP18 | A mesma espera de 250 ms por inversão | Inversão conjunta do GP11 e do GP18 |

A aplicação usa uma constante simbólica em [parametros.h](inc/parametros.h). A escolha de 250 ms permite observar duas inversões em meio segundo.

```c
enum { PASSO_PRINCIPAL_MS = 250 };
```

O laço de [exemplo.c](src/exemplo.c) realiza duas operações por passagem.

```c
void executar(void)
{
    for (;;) {
        // A espera vem antes da primeira inversão para começar com 250 ms apagado.
        esperar_ms(PASSO_PRINCIPAL_MS);
        // O próprio registrador conserva os níveis das saídas.
        saidas_inverter();
    }
}
```

Em [saidas.c](src/saidas.c), `saidas_iniciar()` prepara GP11 e GP18 em zero antes de habilitar as saídas. A máscara `(1u << GP_LED_VERDE) | (1u << GP_MEDICAO)` seleciona os bits 11 e 18. A função `gpio_xor_mask(MASCARA_SAIDAS)` inverte esses dois bits, preservando os demais. Como ambos partiram de zero, continuam em fase. O registrador de saída guarda o estado e dispensa uma variável adicional no programa.

**Previsão a partir do início do laço**

| Tempo nominal | GP11 e GP18 | LED verde |
|---|---|---|
| 0 a 250 ms | Nível baixo | Apagado |
| 250 a 500 ms | Nível alto | Aceso |
| 500 a 750 ms | Nível baixo | Apagado |
| 750 a 1.000 ms | Nível alto | Aceso |

Entre as subidas em 250 ms e 750 ms decorrem 500 ms. Portanto, o programa produz **quatro inversões por segundo** e **dois ciclos por segundo**. O período nominal é 500 ms, a frequência é 2 Hz e a razão cíclica é 50%. O tempo real inclui a execução das chamadas.

## Compilar e gravar

<!-- INICIO-LOCAL -->
**Previsão para P09_GP18** — GP11 e GP18 começam em zero e se invertem juntos a cada 250 ms. O período é 500 ms e a frequência é 2 Hz. Deixe o GP18 livre de outros circuitos que comandem essa linha. Para medir, use o CH1 em GP18 com referência no GND confirmado. Faça a montagem com a placa desligada.

Abra o [código da prática](src/exemplo.c) e confira os módulos utilizados em [firmware.cmake](firmware.cmake). Esta prática usa C11, um núcleo e o Pico SDK 2.1.1.

- **Extensão Raspberry Pi Pico** — Em **Import Pico Project**, selecione a pasta deste exemplo, onde estão `CMakeLists.txt` e `pico_sdk_import.cmake`. Escolha Pico W (`pico_w`) e SDK 2.1.1. Use **Compile Project**. Com a placa em BOOTSEL, use **Run Project (USB)** da extensão Pico.
- **PowerShell** — Na mesma pasta, execute `cmake -P .\compilar.cmake`. Só avance se aparecer `UF2 pronto em`. O programa compilado fica em `build\P09_GP18.elf` e `build\P09_GP18.uf2`.

Para gravar pelo terminal, conecte apenas a placa em teste, segurando BOOTSEL ao ligar o USB. Solte BOOTSEL e confira a identificação do RP2040. Se o picotool estiver no PATH, use `picotool info -d` e depois `picotool load -v -x .\build\P09_GP18.elf`. Com a variável `$picotool` já definida, use `& $picotool` em lugar de `picotool`. Se aparecer a unidade RPI-RP2, outra opção é copiar somente o UF2 gerado para ela. Cada gravação substitui o programa anterior.
<!-- FIM-LOCAL -->

**Pelo módulo completo** — Na raiz de `BitDogLab_00`, use **Ctrl+Shift+B** e escolha **P09_GP18** ou execute o comando abaixo. Nessa modalidade o arquivo vai para a pasta `build` da raiz.

```powershell
cmake -DALVO=P09_GP18 -P .\Ferramentas\compilar.cmake
```

[Guia dos dois modos e gravação USB](../COMO_COMPILAR_E_EXECUTAR.md) · [Ficha de conferência](../CONFERENCIA.md)

## Medir no osciloscópio

Mantenha o CH1 no GP18 e a referência no GND já identificado. Se precisar alterar a montagem, faça isso com a placa desligada e desconectada das fontes. Deixe o GP18 livre de outros circuitos que possam comandá-lo. O programa aciona duas saídas distintas. Não interligue GP11 e GP18.

1. Use o CH1 em CC, 1 V/div e 100 ms/div. Mantenha a atenuação da ponta igual à do canal.
2. Selecione a aquisição contínua com **Run/Stop** e disparo por borda de subida do CH1 em 1,65 V.
3. Selecione as medições de frequência e período. Conte cinco divisões entre duas subidas sucessivas. Cada trecho alto ou baixo ocupa cerca de 2,5 divisões.
4. Observe dois ciclos em dez divisões horizontais. Compare com o P08, em que o trecho alto dependia do toque no botão.

## Registro de bancada • 25/12/2026

O canal CH1 mostra uma onda quadrada de **2,0000 Hz** com período de **500,0 ms**. O instrumento registrou **3,28 V** como tensão máxima. O operador confirmou o funcionamento do P09_GP18 tanto pelo PowerShell com picotool quanto pela extensão Raspberry Pi Pico no VS Code. Uma única foto documenta a medição.

[![Onda quadrada no CH1. Cinco divisões separam as duas bordas de descida. Na lateral aparecem 3,28 V, 2,0000 Hz e 500,0 ms.](figuras/P09_GP18_Osciloscopio.png)](figuras/P09_GP18_Osciloscopio.png)

[Abrir a foto original completa](fotos/IMG_1921.jpeg) · [Ampliar a grade e as leituras](figuras/P09_GP18_Osciloscopio.png)

A figura apresenta duas áreas da mesma fotografia, com perspectiva corrigida para facilitar a leitura. O traço amarelo e as medições vêm do visor. O cálculo lateral explica como conferir o período pela grade.

| Grandeza | Previsão | Resultado | Como foi obtido |
|---|---:|---:|---|
| Frequência | 2 Hz | 2,0000 Hz | Leitura de Freq(1) |
| Período | 500 ms | 500,0 ms | Leitura de Período(1) |
| Tensão máxima | Próxima de 3,3 V | 3,28 V | Leitura de Máx(1) |
| Tempo em nível alto | 250 ms | ≈ 250 ms | Cerca de 2,5 divisões |
| Tempo em nível baixo | 250 ms | ≈ 250 ms | Cerca de 2,5 divisões |
| Razão cíclica | 50% | ≈ 50% | Relação entre largura em alto e período |

**Configuração da captura** — Agilent InfiniiVision DSO-X 2012A, CH1 em CC, atenuação de canal 10×, 1 V/div, 100 ms/div e nível de disparo de 1,65 V.

### Por que 250 ms no código produzem 2 Hz?

1. Localize as duas bordas de descida. Elas estão separadas por cinco divisões. Com 100 ms por divisão, o período é 5 × 100 ms = 500 ms.
2. A subida no centro divide o ciclo em aproximadamente 250 ms baixos e 250 ms altos. São duas inversões para voltar ao estado inicial.
3. Converta o período para segundos. Uma repetição a cada 0,500 s dá 1 ÷ 0,500 = 2 Hz. Assim, quatro inversões por segundo correspondem a dois ciclos completos.

Em [parametros.h](inc/parametros.h), a constante `PASSO_PRINCIPAL_MS` determina o tempo de espera entre inversões. Em [saidas.c](src/saidas.c), `gpio_xor_mask()` inverte GP11 e GP18 na mesma operação. O registro de bancada mostra o sinal do CH1 atribuído a GP18 pela montagem. Para medir a diferença de tempo entre os dois pinos, seria necessária uma captura simultânea de ambos.

## Verificação do projeto

O programa foi compilado para `pico_w` em Release com Pico SDK 2.1.1 e GCC Arm 14.2.1. A compilação local gera o ELF e o UF2 na pasta `build`. O teste de lógica simulou dez ciclos, verificou a espera inicial, o estado baixo na partida, a inversão conjunta e a preservação de um bit externo à máscara. A captura de bancada confirma o período e a frequência previstos na resolução exibida.

Para repetir a simulação com compilador C nativo do computador, execute na pasta da variante.

```powershell
cmake -S Testes -B build-testes -DCMAKE_BUILD_TYPE=Release
cmake --build build-testes --config Release
ctest --test-dir build-testes -C Release --output-on-failure
```

[Referência do Pico SDK para a inversão por máscara](https://www.raspberrypi.com/documentation/pico-sdk/hardware.html#gpio_xor_mask)


**Próximo ensaio** — [P10 • Dois ritmos independentes](../P10/README.md). O P10 original controla GP11 e GP12, sem saída de medição no GP18.

Para usar o mesmo ponto de medição do P09 também no P10, escolha [P10_GP18_GP19](../P10_GP18_GP19/README.md). A segunda ponta vai ao GP19 confirmado e o GP18 permanece no CH1.
