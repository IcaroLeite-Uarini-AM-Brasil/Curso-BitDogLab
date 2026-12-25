# P10 • Manter dois ritmos

[Aplicação em C](exemplo.c) · [Constantes](parametros.h) · [Guia geral](../README.md)

## Compilar e gravar

<!-- INICIO-LOCAL -->
**Previsão para P10** — O verde pisca a 2 Hz e o azul a 5 Hz, simultaneamente.

Abra o [código da prática](exemplo.c) e confira os módulos utilizados em [firmware.cmake](firmware.cmake). Esta prática usa C11, um núcleo e o Pico SDK 2.1.1.

- **Extensão Raspberry Pi Pico** — Em **Import Pico Project**, selecione a pasta deste exemplo, onde estão `CMakeLists.txt` e `pico_sdk_import.cmake`. Escolha Pico W (`pico_w`) e SDK 2.1.1. Use **Compile Project**. Com a placa em BOOTSEL, use **Run Project (USB)** da extensão Pico.
- **PowerShell** — Na mesma pasta, execute `cmake -P .\compilar.cmake`. Só avance se aparecer `UF2 pronto em`. O programa compilado fica em `build\P10.elf` e `build\P10.uf2`.

Para gravar pelo terminal, conecte apenas a placa em teste, segurando BOOTSEL ao ligar o USB. Solte BOOTSEL e confira a identificação do RP2040. Se o picotool estiver no PATH, use `picotool info -d` e depois `picotool load -v -x .\build\P10.elf`. Com a variável `$picotool` já definida, use `& $picotool` em lugar de `picotool`. Se aparecer a unidade RPI-RP2, outra opção é copiar somente o UF2 gerado para ela. Cada gravação substitui o programa anterior.
<!-- FIM-LOCAL -->

**Pelo módulo completo** — Na raiz de `BitDogLab_00`, use **Ctrl+Shift+B** e escolha **P10** ou execute o comando abaixo. Nessa modalidade o arquivo vai para a pasta `build` da raiz.

```powershell
cmake -DALVO=P10 -P .\Ferramentas\compilar.cmake
```

[Guia dos dois modos e gravação USB](../COMO_COMPILAR_E_EXECUTAR.md) · [Ficha de conferência](../CONFERENCIA.md)

## Previsão

O verde muda a cada 250 ms (2 Hz) e o azul a cada 100 ms (5 Hz).

## Do P09 ao P10

No P09_GP18, uma espera de 250 ms atende ao único ritmo. O P10 precisa atender também ao canal azul a cada 100 ms. Se o programa esperasse 250 ms antes de consultar o azul, perderia os prazos de 100 ms e 200 ms. Por isso, o laço lê o relógio uma vez por passagem e usa dois testes `if` independentes.

| Canal do LED RGB central | GPIO | Intervalo entre inversões | Período nominal | Frequência |
|---|---|---:|---:|---:|
| Verde | GP11 | 250 ms | 500 ms | 2 Hz |
| Azul | GP12 | 100 ms | 200 ms | 5 Hz |

O verde e o azul partem apagados. Quando os dois estão acesos, podem ser percebidos como uma combinação de cores no mesmo LED. O **P10 original não comanda GP18**. A ponta do ensaio anterior nesse pino não permite observar os dois ritmos.

**Desafio** — Durante o primeiro segundo, anote cada instante em que vence um prazo do verde e cada instante em que vence um prazo do azul. Distinga o primeiro vencimento simultâneo dos dois prazos da primeira repetição completa das duas formas de onda em conjunto.

## Observe e explique

Observe os dois canais. Em qual instante, contado a partir do início das duas temporizações, os dois prazos coincidem pela primeira vez?

## Registro

| Previsão | Observação | Explicação |
|---|---|---|
| | | |

## Medir no conector de expansão

Para acompanhar o verde no GP18 e o azul no GP19, use a [variante de dois canais](../P10_GP18_GP19/README.md). O código desta pasta foi mantido para a comparação.
