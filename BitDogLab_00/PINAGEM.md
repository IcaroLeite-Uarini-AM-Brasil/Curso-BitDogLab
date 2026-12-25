# Pinagem usada no Módulo 00

[Índice](README.md) · [Placa fotografada na aula 00.02](Aulas/Aula_00_02.pdf) · [Medições](BANCADA.md)

O código usa o número da GPIO do RP2040. A posição do pino na Pico W e a posição do contato no conector de expansão da BitDogLab têm numerações próprias. O quadro cobre os sinais usados ou inicializados nas práticas do Módulo 00.

| Sinal | GPIO | Pino físico da Pico W | No programa |
|---|---|---:|---|
| Botão A | GP5 | 7 | `BOTAO_A`, pressionado em nível baixo |
| Botão B | GP6 | 9 | `BOTAO_B`, pressionado em nível baixo |
| LED central verde | GP11 | 15 | `LED_VERDE`, liga em nível alto |
| LED central azul | GP12 | 16 | `LED_AZUL`, liga em nível alto |
| LED central vermelho | GP13 | 17 | `LED_VERMELHO`, liga em nível alto |
| Saída para o CH1 | GP18 | 24 | Cópia do comando do LED selecionado na variante |
| Saída para o CH2 | GP19 | 25 | Cópia do azul nas duas variantes com dois canais |
| Botão do joystick | GP22 | 29 | `BOTAO_JOY` é inicializado na biblioteca comum e não é exercitado pelas práticas |
| Referência digital | GND | 23, por exemplo | Referência comum das pontas |

Confira os nomes em [placa.h](Bibliotecas/inc/placa.h) e a configuração em [placa.c](Bibliotecas/src/placa.c). Nas variantes, examine o módulo de saídas. Exemplos em [P10](P10_GP18_GP19/inc/saidas.h) e [E03 V1](E03_V1_GP18_GP19/src/saidas.c).

## Localizar os pontos de prova

A placa fotografada tem a inscrição **V5.3.1**. O item 11 da [referência de expansão da equipe BitDogLab](https://github.com/BitDogLab/BitDogLab/blob/main/doc/Bitdoglab%20V6/README.md) identifica GP18 no contato 14, GP19 no 12 e GND em 1 e 13. Use a identificação dos sinais e confirme a correspondência na unidade que estiver usando. A orientação do conector muda conforme o lado observado.

1. Desligue a placa. Desconecte USB, bateria e outras fontes antes de mudar os cabos ou medir continuidade.
2. Confira os nomes impressos e a continuidade até os [pinos da Pico W](https://datasheets.raspberrypi.com/picow/PicoW-A4-Pinout.pdf). Se houver dúvida, confira a revisão antes de energizar.
3. Deixe as saídas livres de outros dispositivos que possam comandá-las. Mantenha as GPIOs separadas. A reprodução dos níveis já é feita pelo programa.
4. As garras de referência do osciloscópio de bancada compartilham terra. Prenda-as somente ao GND digital comum confirmado e compatível com o terra do instrumento. Mantenha-as longe dos sinais e dos pinos de alimentação.
5. Conecte as pontas aos sinais da prática. Confira a atenuação nas pontas e no instrumento. Alimente a placa por USB para o ensaio.

A tensão medida em GP18 ou GP19 é a tensão do ponto de prova. Um comando comum permite comparar o instante das transições. Para investigar a tensão elétrica no circuito do LED, o ponto de medição é outro.

[Referências de hardware e do fabricante do instrumento](../FONTES.md)
