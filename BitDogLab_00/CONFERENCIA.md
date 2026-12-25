# Ficha individual de conferência • Módulo 00

[Guia de compilação e gravação](COMO_COMPILAR_E_EXECUTAR.md) · [Todos os alvos](COMO_COMPILAR_E_EXECUTAR.md#5-escolher-outro-programa)

Na pasta do módulo, crie uma cópia local para anotar os resultados no VS Code. A cópia e o diretório `Evidencias` estão no arquivo de exclusão do Git.

```powershell
Set-Location -LiteralPath 'C:\BitDogLab\Curso-BitDogLab\BitDogLab_00'
if (-not (Test-Path -LiteralPath '.\CONFERENCIA_local.md')) {
    Copy-Item -LiteralPath '.\CONFERENCIA.md' -Destination '.\CONFERENCIA_local.md'
}
```

Data ________  •  Revisão da placa ________  •  VS Code ________  •  SDK ________  •  GCC Arm ________

Escreva **OK**, **rever** ou **pendente** em cada etapa. Em observações, anote o resultado visto ou medido e o nome da evidência. Use a última coluna para indicar o que ainda precisa de revisão. Use os valores fornecidos e registre o nome do alvo compilado.

A tabela traz as evidências de referência do curso. Célula vazia significa que a etapa não foi registrada separadamente. Use a cópia local para os seus resultados. A compilação e o CTest no computador estão em [Verificação](VERIFICACAO.md). O uso de uma variante com pontos de prova não comprova a execução do programa original.

## Firmware

| Alvo | O que conferir na placa | PowerShell | Extensão Pico | Placa e medição | Revisão |
|---|---|---|---|---|---|
| [P01](P01/README.md) | Verde contínuo, outros canais apagados | OK | | Verde aceso, confirmado na bancada. | |
| [P02](P02/README.md) | Pulso verde de 1 s na partida, depois apagado | | | | |
| [P03](P03/README.md) | Verde com 500 ms alto e 500 ms baixo, 1 Hz | | | | |
| [P04](P04/README.md) | Vermelho, verde, azul, 500 ms por cor | | | | |
| [P05](P05/README.md) | Verde a 10 Hz, T de 100 ms, razão cíclica de 50% | | | | |
| [P06](P06/README.md) | Verde a 5 Hz, T de 200 ms, razão cíclica de 50% | | | | |
| [P07](P07/README.md) | Vermelho acompanha A. Testar B isolado e A+B | | | | |
| [P08](P08/README.md) | Azul acompanha B. Testar A isolado e A+B | | | | |
| [P09](P09/README.md) | Verde inicia apagado, muda a cada 250 ms, 2 Hz | | | | |
| [P10](P10/README.md) | Verde a 2 Hz e azul a 5 Hz simultaneamente | | | | |
| [E03_V1](E03/README.md) | B comanda azul sem mudar o período de 500 ms do verde | | | | |
| [P05_GP18](P05_GP18/README.md) | GP11 e GP18 alternam juntos a 10 Hz. Cada nível dura 50 ms. | | | [10,000 Hz e 3,30 V](Ensaios_P05_P06/README.md) | |
| [P06_GP18](P06_GP18/README.md) | GP11 e GP18 alternam juntos a 5 Hz. Cada nível dura 100 ms. | | | [5,000 Hz e 3,28 V](Ensaios_P05_P06/README.md) | |
| [P07_GP18](P07_GP18/README.md) | O botão A coloca o vermelho e GP18 em nível alto enquanto permanece pressionado. | | | [Pulso de A ≈ 100 ms pela grade](P07_GP18/README.md) | |
| [P08_GP18](P08_GP18/README.md) | O botão B coloca o azul e GP18 em nível alto enquanto permanece pressionado. | | | [Pulso de B ≈ 210 ms pela grade](P08_GP18/README.md) | |
| [P09_GP18](P09_GP18/README.md) | Conferir 2 Hz e período de 500 ms no GP18 | OK | OK | [CH1 • 2,0000 Hz, 500,0 ms, máxima de 3,28 V](P09_GP18/figuras/P09_GP18_Osciloscopio.png) | |
| [P10_GP18_GP19](P10_GP18_GP19/README.md) | CH1 em GP18 a 2 Hz, CH2 em GP19 a 5 Hz. Conferir período conjunto de 1 s | | | [CH1 • 2,0000 Hz e 500,0 ms. CH2 • 5,000 Hz e 200,0 ms](P10_GP18_GP19/figuras/P10_Medicoes_CH1_CH2.png) · [Máx(1) • 3,27 V](P10_GP18_GP19/figuras/P10_GP18_GP19_Osciloscopio.png) | |
| [E03_V1_GP18_GP19](E03_V1_GP18_GP19/README.md) | Conferir CH1 a 2 Hz com B solto e pressionado. Medir dois pulsos diferentes no CH2. | | | [CH1 • 2,0000 Hz e 500,0 ms. Primeiro pulso no CH2 • ≈ 140 ms pela grade](E03_V1_GP18_GP19/figuras/E03_V1_Pulso_B.png). Faltam a leitura de +Largura e a comparação com outro toque. | |

Para medir, siga a [aula 00.11](Aulas/Aula_00_11_Osciloscopio.pdf). Anote o ponto usado e a referência de terra confirmada. Registre período e tempo em nível alto em unidades iguais. Calcule a frequência em hertz com `1000 / T_ms` e a razão cíclica em porcentagem com `100 × t_alto / T`. Os valores da tabela são nominais.

## Material didático

| Aula | Conferência individual | Ajustes | Revisão |
|---|---|---|---|
| 00.01 | [Sistemas embarcados](Aulas/Aula_00_01.pdf) | | |
| 00.02 | [A BitDogLab de perto](Aulas/Aula_00_02.pdf) | | |
| 00.03 | [Raspberry Pi Pico W](Aulas/Aula_00_03.pdf) | | |
| 00.04 | [Arquitetura do RP2040](Aulas/Aula_00_04.pdf) | | |
| 00.05 | [Memória e estado](Aulas/Aula_00_05_Memoria.pdf) | | |
| 00.06 | [Mapa das GPIOs](Aulas/Aula_00_06_GPIOs.pdf) | | |
| 00.07 | [Ambiente de desenvolvimento](Aulas/Aula_00_07_Ambiente.pdf) | | |
| 00.08 | [Projeto modular em C](Aulas/Aula_00_08_C_Modular.pdf) | | |
| 00.09 | [Da compilação à execução](Aulas/Aula_00_09_Gravacao.pdf) | | |
| 00.10 | [Experimentos de bancada](Aulas/Aula_00_10_Experimentos.pdf) | | |
| 00.11 | [Osciloscópio e medição](Aulas/Aula_00_11_Osciloscopio.pdf) | | |
| 00.12 | [Diagnóstico de problemas](Aulas/Aula_00_12_Diagnostico.pdf) | | |

## Registro opcional de divergência observada

- Alvo, revisão e nome exato do UF2 gravado
- Etapa em que surgiu a divergência
- Previsão e resultado obtido
- Primeira mensagem de erro ou captura do osciloscópio
- Conferência do arquivo gravado e resultado da repetição

**Observações sobre o conjunto** ____________________   **Data** ____________________
