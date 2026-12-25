# Do código à tela do osciloscópio

[Índice](README.md) · [Pinagem e montagem](PINAGEM.md) · [Ficha de laboratório](CONFERENCIA.md) · [Ensaios no computador](VERIFICACAO.md)

As sete variantes abaixo mantêm o comportamento didático dos exemplos e enviam uma cópia do comando a uma ou duas saídas acessíveis. Cada fotografia corresponde a uma captura. O símbolo ≈ identifica uma estimativa pela grade. A duração de um toque depende do operador.

## Sete comparações

| Exemplo original | Variante com roteiro | O que mudou no código | Resultado na bancada |
|---|---|---|---|
| [P05](P05/exemplo.c) | [P05_GP18](P05_GP18/README.md) | A mesma escrita comanda verde e GP18. Espera de 50 ms por nível. | [10,000 Hz e 3,30 V](Ensaios_P05_P06/figuras/P05_GP18_Osciloscopio.png) |
| [P06](P06/exemplo.c) | [P06_GP18](P06_GP18/README.md) | O meio período é calculado a partir de 5 Hz. A máscara inclui GP18. | [5,000 Hz e 3,28 V](Ensaios_P05_P06/figuras/P06_GP18_Osciloscopio.png) |
| [P07](P07/exemplo.c) | [P07_GP18](P07_GP18/README.md) | A seleciona o nível do vermelho e de GP18. | [Pulso ≈ 100 ms e máxima de 3,28 V](P07_GP18/figuras/P07_GP18_Osciloscopio.png) |
| [P08](P08/exemplo.c) | [P08_GP18](P08_GP18/README.md) | A leitura de B define diretamente azul e GP18. | [Pulso ≈ 210 ms e máxima de 3,27 V](P08_GP18/figuras/P08_GP18_Osciloscopio.png) |
| [P09](P09/exemplo.c) | [P09_GP18](P09_GP18/README.md) | Um XOR inverte verde e GP18 a cada 250 ms. | [2,0000 Hz, 500,0 ms e máxima de 3,28 V](P09_GP18/figuras/P09_GP18_Osciloscopio.png) |
| [P10](P10/exemplo.c) | [P10_GP18_GP19](P10_GP18_GP19/README.md) | A máscara reúne os pares cujos prazos venceram. | [CH1 a 2,0000 Hz e CH2 a 5,000 Hz](P10_GP18_GP19/figuras/P10_Medicoes_CH1_CH2.png) |
| [E03_V1](E03/exemplo.c) | [E03_V1_GP18_GP19](E03_V1_GP18_GP19/README.md) | GP18 acompanha o verde e GP19 acompanha o azul após a leitura de B. | [CH1 a 2,0000 Hz e pulso do CH2 ≈ 140 ms](E03_V1_GP18_GP19/figuras/E03_V1_Pulso_B.png) |

## 1. Qual é o tempo de um ciclo?

A frequência em hertz é `1000 / período_em_ms`. Em P05, dois intervalos de 50 ms formam 100 ms. Em P06, a espera dobra e a frequência cai pela metade. Em P09, a saída precisa inverter duas vezes para formar um ciclo de 500 ms. Compare [P05 e P06 lado a lado](Ensaios_P05_P06/README.md).

## 2. O que se mede quando há um só pulso?

Em P07 e P08 a subida indica que o programa reconheceu o toque. Para medir o tempo em nível alto, escolha **+Largura**. Compare a subida com a descida seguinte. Os tempos de 100 e 210 ms vieram de toques diferentes. Esses valores não permitem comparar o tempo de execução de duas construções da linguagem C.

## 3. Por que as bordas mudam de sentido?

[![CH1 e CH2 na segunda captura do P10](P10_GP18_GP19/figuras/P10_Medicoes_CH1_CH2.png)](P10_GP18_GP19/README.md)

O amarelo representa o canal 1 e acompanha o LED verde. O traço verde representa o canal 2 e acompanha o LED azul. Em 500 ms o CH1 executa um ciclo e o CH2 executa dois ciclos e meio. Os dois ritmos voltam à mesma fase após 1 s. A [primeira captura](P10_GP18_GP19/figuras/P10_GP18_GP19_Osciloscopio.png) indica máxima de 3,27 V no CH1. A segunda traz os períodos de 500,0 e 200,0 ms.

## 4. O botão altera o ritmo do verde?

[![Uma transição do CH1 durante o pulso do botão B](E03_V1_GP18_GP19/figuras/E03_V1_Pulso_B.png)](E03_V1_GP18_GP19/README.md)

Na captura, o traço amarelo sobe enquanto o verde está alto. O período registrado no CH1 é de 500,0 ms. O pulso do CH2 ocupa cerca de 1,4 divisões de 100 ms. A mensagem “Sem bordas” se refere à tentativa de calcular a frequência e o período de um único pulso. A medição automática da largura e a repetição com outro toque ficam como atividade de laboratório.

Compare com a [simulação de 400 ms](E03_V1_GP18_GP19/figuras/E03_V1_Botao_B.png). A saída GP19 reproduz o resultado do programa após a leitura do botão. Para medir o atraso desde o contato físico seria preciso observar também a entrada GP6.

## Fotografias originais

[P05](Ensaios_P05_P06/fotos/P05_GP18_10Hz.jpeg) · [P06](Ensaios_P05_P06/fotos/P06_GP18_5Hz.jpeg) · [P07](P07_GP18/fotos/P07_GP18_Botao_A.jpeg) · [P08](P08_GP18/fotos/P08_GP18_Botao_B.jpeg) · [P09](P09_GP18/fotos/IMG_1921.jpeg) · [P10, primeira captura](P10_GP18_GP19/fotos/P10_GP18_GP19_Original.jpeg) · [P10, segunda captura](P10_GP18_GP19/fotos/P10_Medicoes_CH1_CH2_Original.jpeg) · [E03 V1](E03_V1_GP18_GP19/fotos/E03_V1_Pulso_B_Original.jpeg)
