# P06 • Configurar a frequência de 5 Hz e medir no GP18

Prática independente para a BitDogLab com Pico W e RP2040. Mantém o LED verde central no GP11 e gera uma cópia digital do comando no GP18 do conector preto de expansão. O P06 original do módulo envia a forma de onda apenas ao GP11. A forma de onda no GP18 permite conferir a temporização do programa. A tensão do próprio circuito do LED deve ser medida no GP11.

## Por que o período dobra?

No P05, a constante de tempo estabelece 50 ms para cada nível. No P06, a constante simbólica `FREQUENCIA_HZ` vale 5. Um segundo contém 1.000 ms. Cada ciclo tem um trecho alto e um baixo de mesma duração. O compilador calcula `1000 / (2 × 5) = 100 ms` por trecho. As verificações com `_Static_assert` exigem que o meio período seja inteiro em milissegundos.

Mantenha a mesma escala horizontal por alguns instantes ao trocar de programa. A distância entre duas subidas consecutivas deve dobrar. Para ver vários ciclos do P06, use 50 ms/div.

| Referência nominal | Frequência | Intervalo em alto | Período | Divisões por ciclo a 20 ms/div |
|---|---:|---:|---:|---:|
| P05_GP18 | 10 Hz | 50 ms | 100 ms | 5 |
| P06_GP18 | 5 Hz | 100 ms | 200 ms | 10 |

## Ligação do canal 1

O conector de expansão IDC tem duas fileiras de sete contatos, logo abaixo do LED RGB central. A numeração do IDC é diferente da numeração física do módulo Pico W. Use os nomes dos sinais e confirme a continuidade. A referência de projeto é a BitDogLab V5.3. Para a revisão V5.3.1, confirme os contatos na sua unidade.

| Conexão | Sinal | Contato IDC na V5.3 | Pino físico equivalente na Pico W |
|---|---|---:|---:|
| Ponta do CH1 | GP18 | 14 | 24 |
| Garra de referência | GND | 13 | 23 ou outro GND digital |
| Para medir diretamente o P06 original, se houver acesso seguro | GP11 | Ausente no IDC | 15 |

1. Desligue a placa e desconecte USB, bateria e fontes externas. Deixe o GP18 livre de FPGA, sensores ou outros circuitos que possam dirigir essa linha.
2. Com o circuito sem tensão, confirme com multímetro a continuidade entre os pontos da tabela. Se houver dúvida sobre a orientação ou o contato de terra, interrompa a montagem até identificar os sinais. O contato 2 do IDC é de alimentação, identificado como 5V.
3. Use jumpers individuais isolados para evitar encostar a ponta em dois contatos. Conecte a garra somente ao GND comum, compatível com a referência do osciloscópio. Conecte a ponta do CH1 ao GP18. Mantenha GP11 e GP18 separados, pois são duas saídas independentes.
4. Ajuste canal e ponta para a mesma atenuação, por exemplo 10×. Comece com acoplamento DC, entrada de alta impedância, 1 V/div, 20 ms/div e disparo na subida, perto de 1,65 V.

## Compilar e gravar

<!-- INICIO-LOCAL -->
**Previsão para P06_GP18** — GP11 e GP18 alternam juntos a 5 Hz. Cada nível dura 100 ms. Deixe o GP18 livre de outros circuitos que comandem essa linha. Para medir, use o CH1 em GP18 com referência no GND confirmado. Faça a montagem com a placa desligada.

Abra o [código da prática](src/exemplo.c) e confira os módulos utilizados em [firmware.cmake](firmware.cmake). Esta prática usa C11, um núcleo e o Pico SDK 2.1.1.

- **Extensão Raspberry Pi Pico** — Em **Import Pico Project**, selecione a pasta deste exemplo, onde estão `CMakeLists.txt` e `pico_sdk_import.cmake`. Escolha Pico W (`pico_w`) e SDK 2.1.1. Use **Compile Project**. Com a placa em BOOTSEL, use **Run Project (USB)** da extensão Pico.
- **PowerShell** — Na mesma pasta, execute `cmake -P .\compilar.cmake`. Só avance se aparecer `UF2 pronto em`. O programa compilado fica em `build\P06_GP18.elf` e `build\P06_GP18.uf2`.

Para gravar pelo terminal, conecte apenas a placa em teste, segurando BOOTSEL ao ligar o USB. Solte BOOTSEL e confira a identificação do RP2040. Se o picotool estiver no PATH, use `picotool info -d` e depois `picotool load -v -x .\build\P06_GP18.elf`. Com a variável `$picotool` já definida, use `& $picotool` em lugar de `picotool`. Se aparecer a unidade RPI-RP2, outra opção é copiar somente o UF2 gerado para ela. Cada gravação substitui o programa anterior.
<!-- FIM-LOCAL -->

**Pelo módulo completo** — Na raiz de `BitDogLab_00`, use **Ctrl+Shift+B** e escolha **P06_GP18** ou execute o comando abaixo. Nessa modalidade o arquivo vai para a pasta `build` da raiz.

```powershell
cmake -DALVO=P06_GP18 -P .\Ferramentas\compilar.cmake
```

[Guia dos dois modos e gravação USB](../COMO_COMPILAR_E_EXECUTAR.md) · [Ficha de conferência](../CONFERENCIA.md)

[Comparação de 10 Hz e 5 Hz com fotografias da bancada](../Ensaios_P05_P06/README.md)

## O que medir

- O LED verde acompanha o sinal do GP18. A rotina pede 100 ms em nível alto e 100 ms em nível baixo. Os valores nominais são 200 ms de período, 5 Hz e 50% de razão cíclica. Em 50 ms/div, duas subidas consecutivas ficam separadas por quatro divisões.
- A saída digital em vazio deve alternar aproximadamente entre 0 V e 3,3 V. A mudança de nível é programada em software e o tempo real inclui a execução das chamadas.
- Meça entre duas bordas de subida consecutivas e determine a frequência por `1000 / período_em_ms`. Para a razão cíclica em porcentagem, use `100 × tempo_alto / período`.

| Período medido | Tempo em alto | Frequência medida | Razão cíclica | Observações |
|---|---|---|---|---|
| | | | | |

## Organização do código e conferência

- `inc/parametros.h` calcula o meio período a partir da frequência. `src/exemplo.c` alterna os níveis. `src/tempo.c` concentra a espera.
- `src/saidas.c` inicializa os pinos e usa uma máscara para mudar GP11 e GP18 em uma mesma escrita no SIO. Cada bit selecionado corresponde ao número da GPIO.
- O teste a seguir usa um compilador C do computador e substitui o hardware por funções de teste. Confere a inicialização, os bits alterados e as esperas solicitadas por dez ciclos. Veja as [medições e as fotografias dos dois ensaios](../Ensaios_P05_P06/README.md).

```sh
gcc -std=c11 -Wall -Wextra -Werror -Iinc -ITestes Testes/teste.c src/exemplo.c src/saidas.c -o teste_p06
./teste_p06
```

## Referências

- [BitDogLab, especificação V5.3, item 11 do conector de expansão](https://github.com/BitDogLab/BitDogLab/blob/main/doc/Bitdoglab%20V6/README.md)
- [Raspberry Pi, pinagem do módulo Pico W](https://datasheets.raspberrypi.com/picow/PicoW-A4-Pinout.pdf)
- [Pico SDK, escrita nas GPIOs por máscara](https://www.raspberrypi.com/documentation/pico-sdk/hardware.html#gpio_put_masked)
- [Keysight, conexão de pontas de prova e referência](https://www.keysight.com/used/it/en/knowledge/guides/how-to-use-an-oscilloscope)
- [Fluke, teste de continuidade com o circuito desligado, página 21 do PDF](https://media.fluke.com/c76bf351-08cb-414e-90f8-b10800c17061_original%20file.pdf#page=21)
