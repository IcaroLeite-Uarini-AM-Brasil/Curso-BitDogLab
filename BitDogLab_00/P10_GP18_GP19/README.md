# P10 • Duas temporizações independentes no osciloscópio

<!-- INICIO-LOCAL -->
**P10_GP18_GP19 · BitDogLab V5.3.1 · Pico W · C11 · um núcleo · sem FreeRTOS**

O verde alterna a cada 250 ms e o azul a cada 100 ms. Como atender o azul aos 100 e 200 ms se o verde só deve mudar aos 250 ms? O programa consulta o relógio e testa cada prazo separadamente. Cada cor tem uma segunda saída para observar o comando no osciloscópio.

| Canal | Ponta | LED que acompanha | Intervalo entre inversões | Período | Frequência |
|---|---|---|---:|---:|---:|
| CH1 | GP18 | Verde, GP11 | 250 ms | 500 ms | 2 Hz |
| CH2 | GP19 | Azul, GP12 | 100 ms | 200 ms | 5 Hz |

### 1. Conferir a montagem antes de ligar

A documentação da equipe BitDogLab identifica estes contatos no item 11 da especificação **V5.3**. A placa em uso tem a inscrição **V5.3.1**. Antes de usar o segundo contato, confira a serigrafia e a continuidade na unidade da bancada. A posição de observação pode inverter a ordem aparente dos contatos. Use os nomes dos sinais.

| Função | Sinal | Contato IDC de referência na V5.3 | Pino físico na Pico W |
|---|---|---:|---:|
| Ponta amarela do CH1 | GP18 | 14 | 24 |
| Ponta verde do CH2 | GP19 | 12 | 25 |
| Referência das pontas | GND comum | 13 ou 1 | 23 ou outro GND digital |

1. Desligue a BitDogLab e desconecte USB, bateria e fontes externas. Deixe GP18 e GP19 livres de FPGA, sensores e outras saídas. Faça a verificação de continuidade somente com o circuito sem tensão.
2. Mantenha o GP18 já identificado no P09. Confirme o GP19 pela continuidade até o pino físico 25 da Pico W. Confirme também o GND. Se houver dúvida, pare antes de energizar.
3. As duas garras de referência do osciloscópio compartilham o terra. Conecte ambas ao mesmo GND confirmado da placa, compatível com o terra do instrumento. Não prenda garras de terra a GPIO, 3V3 ou VSYS.
4. Conecte as pontas aos sinais indicados, com jumpers isolados. **Mantenha as quatro saídas separadas.** O firmware já reproduz o comando do LED em cada saída de medição.

### 2. Compilar e gravar

Se você baixou o repositório, abra diretamente a pasta desta prática em `BitDogLab_00`. Ajuste o caminho inicial se optar por uma cópia individual.

O alvo para medir no conector é **P10_GP18_GP19**. O alvo original **P10** aciona só os canais do LED no GP11 e no GP12.

**Pela extensão Raspberry Pi Pico**

1. Extraia a pasta do exemplo, por exemplo em `C:\BitDogLab\P10_GP18_GP19`. Abra uma nova janela do VS Code.
2. Use **Import Project** no painel Pico ou **Raspberry Pi Pico: Import Pico Project** na paleta. Selecione a pasta que contém `CMakeLists.txt`. Se solicitado, escolha Pico W (`pico_w`), SDK 2.1.1 e Release. A pasta individual tem um alvo e dispensa a integração com CMake Tools.
3. Selecione **Compile Project** e confira `build\P10_GP18_GP19.elf`.
4. Com apenas a placa em teste conectada em BOOTSEL, use **Run Project (USB)** da extensão Pico. A gravação substitui o programa atual.

**Pelo terminal do VS Code**

Na pasta individual, execute o comando abaixo. Se extraiu em outro caminho, ajuste a primeira linha.

```powershell
Set-Location -LiteralPath 'C:\BitDogLab\P10_GP18_GP19'
cmake -P .\compilar.cmake
```

Aguarde a mensagem `UF2 pronto em`. Se a compilação falhar, interrompa a sequência. Para entrar em BOOTSEL, mantenha BOOTSEL pressionado ao conectar o cabo USB de dados à Pico W e solte-o. Na instalação da bancada o executável abaixo já funcionou. Se existir outra versão do picotool, utilize o caminho correspondente.

```powershell
$picotool = "$env:USERPROFILE\.pico-sdk\picotool\2.0.0\picotool\picotool.exe"
& $picotool info -d
```

Confirme que o dispositivo é o RP2040 da placa de teste e permaneça na pasta do projeto. Grave, verifique e inicie a execução.

```powershell
& $picotool load -v -x .\build\P10_GP18_GP19.elf
```

Se o terminal já estiver dentro de `build`, use `.\P10_GP18_GP19.elf`. Se a unidade RPI-RP2 estiver disponível, copiar apenas o UF2 recém-compilado para ela é outra opção de gravação.

### 3. Observar os dois ritmos

| Ajuste inicial no Agilent DSO-X 2012A | Valor |
|---|---|
| Canais | CH1 e CH2 ligados, acoplamento CC |
| Atenuação | Pontas e configuração dos canais em 10× |
| Vertical | 1 V/div nos dois canais. Posicione o CH1 na metade superior e o CH2 na inferior. |
| Horizontal | 100 ms/div, deslocamento horizontal em zero |
| Disparo | Borda de descida no CH1, nível de 1,65 V |
| Aquisição | Comece em Run/Stop. Use Single para congelar uma aquisição. |

Com 1 V/div, cada sinal ocupa cerca de 3,3 divisões. Se os traços se sobrepuserem, ajuste as posições verticais ou use 2 V/div. Conte divisões horizontais entre duas bordas da mesma direção em cada canal.

- CH1 ocupa cinco divisões por período. Em um segundo aparecem dois ciclos.
- CH2 ocupa duas divisões por período. Em um segundo aparecem cinco ciclos.
- Espere cerca de 50% de razão cíclica em ambos. Os níveis altos duram aproximadamente 250 ms e 100 ms, respectivamente. Confira os valores medidos no instrumento.

**Por que o CH2 pode parecer alternar entre duas posições?** Entre duas descidas sucessivas do CH1 passam 500 ms, equivalentes a 2,5 períodos do CH2. Em uma descida do CH1, o CH2 sobe. Na seguinte, o CH2 desce. A combinação completa se repete a cada 1 s. Use **Single** para estudar uma captura por vez. A direção da borda do CH2 no centro pode, portanto, ser diferente da ilustrada.

### 4. Comparar os programas

| Escolha | P09_GP18 | P10 original | P10_GP18_GP19 |
|---|---|---|---|
| Tempo | Espera de 250 ms | Dois prazos e uma leitura do relógio por passagem | Mesmos dois prazos |
| GPIOs | GP11 e GP18 | GP11 e GP12 | GP11 com GP18, GP12 com GP19 |
| Escrita | Um par por inversão | Uma chamada para cada cor que venceu | Uma escrita para todos os pares que venceram |
| Atividade simultânea | Um ritmo | Dois ritmos no mesmo laço | Dois ritmos e duas saídas de medição |

Comece por [inicio.c](src/inicio.c) e [exemplo.c](src/exemplo.c). As constantes de [parametros.h](inc/parametros.h) estão em milissegundos. Cada ciclo exige duas inversões, por isso `1000 / (2 × 250) = 2 Hz` e `1000 / (2 × 100) = 5 Hz`.

O programa conserva só as duas referências de tempo entre passagens. O instante `agora` é lido uma única vez e a `mascara` reúne as saídas que devem mudar naquela passagem. Dois `if` independentes incluem ambos os pares quando os prazos coincidem. A função [saidas_inverter](src/saidas.c) aplica um único XOR ao periférico. O registrador da GPIO conserva os níveis.

[intervalo.c](src/intervalo.c) calcula a diferença sem sinal e avança a referência pelo passo programado. Uma consulta ligeiramente atrasada preserva o próximo prazo. O laço consulta o relógio continuamente e ocupa o núcleo 0. Uma pausa prolongada do depurador pode causar inversões muito próximas na retomada. Para medir, execute livremente.

**Preveja antes de medir** — O que acontece aos 500 ms e aos 1.000 ms? Nos dois instantes os prazos vencem juntos. Começando em zero, aos 500 ms o verde apaga e o azul acende. Aos 1.000 ms os dois apagam. A mistura de verde e azul no LED central pode parecer ciano.

### 5. Primeira captura • calcular o período do CH2 pela grade

O Agilent InfiniiVision DSO-X 2012A mostra dez divisões horizontais de 100 ms. A tela cobre **1 segundo**. A cor de cada traço identifica o canal do instrumento. Na montagem proposta, o traço amarelo acompanha o LED verde e o traço verde acompanha o LED azul.

| Grandeza | CH1 amarelo · GP18 | CH2 verde · GP19 |
|---|---:|---:|
| Frequência | 2,0000 Hz no visor | ≈ 5 Hz pela grade |
| Período | 500,0 ms no visor | ≈ 200 ms pela grade |
| Tensão máxima | 3,27 V no visor | Sem leitura numérica |
| Tempo alto estimado | 250 ms | 100 ms |
| Tempo baixo estimado | 250 ms | 100 ms |
| Razão cíclica estimada | 50% | 50% |

O sufixo **(1)** ao lado das três medições identifica o CH1. Para estimar o período do CH2, escolha duas subidas consecutivas do traço verde. A distância é de aproximadamente duas divisões. Assim, T ≈ 2 × 100 ms = 200 ms e f ≈ 1 / 0,200 s = 5 Hz. Se você medir de uma subida até a descida seguinte, encontrará só o tempo alto.

**Por que as duas linhas laranja da primeira captura mostram situações diferentes?**

1. Na linha vertical da esquerda, o amarelo e o verde descem juntos, dentro da resolução da foto.
2. Cinco divisões depois, na linha da direita, o amarelo desce e o verde sobe.
3. Entre as linhas decorreram 500 ms. Nesse intervalo o CH1 completou um ciclo e o CH2 completou dois ciclos e meio. O meio ciclo adicional explica a troca de sentido.

Os prazos de inversão coincidem a cada **500 ms**, mas a sequência conjunta volta à mesma fase a cada **1 s**. Esse é o menor múltiplo comum de 500 ms e 200 ms. O código usa dois `if` independentes para que ambos os pares possam mudar na mesma passagem. A foto permite comparar os ritmos. Para medir um eventual atraso entre bordas seria preciso ampliar a escala de tempo.

No centro da foto, o CH1 sobe no instante de disparo. A referência é esse disparo, e não a energização da placa. A captura usou 1 V/div nos dois canais, acoplamento CC, indicação de ponta 10× e nível de disparo de 1,65 V no CH1.

### 6. Segunda captura • conferir os dois canais no instrumento

As quatro leituras automáticas na coluna **Medições** confirmam o período e a frequência previstos para cada saída. As cores da tela e as cores do LED são identificadas separadamente na tabela.

| Sinal no osciloscópio | LED da placa | Constante em C | Período medido | Frequência medida |
|---|---|---|---:|---:|
| CH1 amarelo · GP18 | Verde · GP11 | `PASSO_VERDE_MS = 250` | 500,0 ms | 2,0000 Hz |
| CH2 verde · GP19 | Azul · GP12 | `PASSO_AZUL_MS = 100` | 200,0 ms | 5,000 Hz |

As duas linhas verticais laranja agora passam por **duas subidas consecutivas do CH2**. Entre elas há duas divisões de 100 ms. Os 200 ms calculados na primeira captura coincidem com os 200,0 ms indicados em **Período(2)**. A indicação de frequência no quadro DVM, acima das quatro medições, refere-se a um único canal. Leia os índices (1) e (2) na coluna de medições para comparar os dois sinais.

**Por que o passo de 100 ms produz 5 Hz?** Cada passo provoca uma inversão. Após 100 ms o nível se inverte e após mais 100 ms volta ao estado inicial. São duas inversões por ciclo, ou dez inversões em um segundo para cinco ciclos completos. Para o CH1, os mesmos dois passos duram 250 ms cada. No intervalo de 1 s cabem dois ciclos do CH1 e cinco do CH2.

Os tempos em nível alto e baixo e a razão cíclica da seção 5 continuam estimativas pela grade. A tensão máxima de 3,27 V foi registrada apenas no CH1 na primeira foto. Nenhuma das duas capturas exibe a máxima do CH2.

### 7. Como repetir a medição

1. Mantenha a base de tempo em **100 ms/div**. As duas fotos usam **1 V/div**. Se quiser separar os traços, experimente **2 V/div** nos dois canais. Com os controles de posição vertical, leve o amarelo para a metade superior e o verde para a inferior. Mantenha os dois níveis de cada canal visíveis.
2. Pressione **Meas**. Selecione **Source (Fonte) → 2**, **Type (Tipo) → Freq** e **Add Measurement (Adicionar medição)**. Confira se a tela identifica **Freq(2)**.
3. Para obter também **Período(2)**, mantenha a fonte 2 e repita a operação com o tipo **Period**. Se faltar espaço, retire **Máx(1)** após anotar o valor. Use **Single** para capturar uma aquisição se o traço verde parecer alternar de posição.
4. Registre as leituras do aparelho com as casas decimais exibidas e compare com os cálculos da grade.

| Campo para repetir o ensaio | Registro da segunda captura | Sua leitura |
|---|---:|---|
| Freq(1) | 2,0000 Hz | |
| Período(1) | 500,0 ms | |
| Freq(2) | 5,000 Hz | |
| Período(2) | 200,0 ms | |
| Método de compilação e gravação | A confirmar | |
| Observações sobre os dois LEDs | A confirmar | |

[Manual Keysight da série 2000 X, medições automáticas, pp. 204–205](https://www.keysight.com/us/en/assets/9018-03426/user-manuals/9018-03426.pdf#page=204)
<!-- FIM-LOCAL -->

## Registro fotográfico

### 1. Estimativa pela grade

[![Dois ritmos na tela do DSO-X 2012A. À direita, as três leituras do CH1 e a estimativa do CH2.](figuras/P10_GP18_GP19_Osciloscopio.png)](figuras/P10_GP18_GP19_Osciloscopio.png)

[Fotografia original completa](fotos/P10_GP18_GP19_Original.jpeg) · [Painel em 1920 × 1080](figuras/P10_GP18_GP19_Osciloscopio.png)

O painel amplia a grade e a área de medições da mesma fotografia, com correção de perspectiva. A anotação do CH2 é um cálculo pela grade. O arquivo original preserva o enquadramento e os dados visíveis do instrumento.

### 2. Medições automáticas dos dois canais

[![Duas divisões entre subidas do CH2. O visor indica 2,0000 Hz e 500,0 ms para o CH1, e 5,000 Hz e 200,0 ms para o CH2.](figuras/P10_Medicoes_CH1_CH2.png)](figuras/P10_Medicoes_CH1_CH2.png)

[Segunda fotografia original](fotos/P10_Medicoes_CH1_CH2_Original.jpeg) · [Segundo painel em 1920 × 1080](figuras/P10_Medicoes_CH1_CH2.png)

A grade e as quatro leituras foram ampliadas a partir da segunda fotografia. Compare a distância entre as linhas laranja nas duas figuras. Primeiro elas delimitam um período do CH1 e depois um período do CH2. A base de tempo continua em 100 ms/div.

## Diagrama previsto

[![Primeiro segundo de execução. CH1 completa dois ciclos e CH2 completa cinco ciclos.](figuras/P10_Dois_Ritmos.png)](figuras/P10_Dois_Ritmos.png)

A origem do gráfico é o início da temporização do programa. O osciloscópio usa como referência o instante do disparo. A figura representa uma previsão calculada e não uma fotografia da bancada.

## Testes executados antes da distribuição

Em Linux, CMake 3.31.6, Ninja, Pico SDK 2.1.1 e GCC Arm 14.2.1 geraram ELF e UF2 para `pico_w` em Release. A compilação na pasta individual, a compilação na raiz do módulo e a tarefa gerada pelo importador oficial da extensão produziram o mesmo UF2. A compilação local gera o ELF e o UF2 na pasta `build`. As alterações no código só aparecem em `build` depois de nova compilação.

O teste de lógica simula dois segundos, com duas passagens por milissegundo. Espera oito inversões do primeiro par e vinte do segundo. Quatro prazos coincidem, portanto são 24 escritas de inversão ao todo. O teste também verifica a partida em zero, um bit externo à máscara, a virada do contador de 32 bits e uma consulta levemente atrasada. Ele não mede tensão, atraso do circuito ou estabilidade do relógio físico.

Para repetir o teste em um computador com compilador C nativo, use a pasta do exemplo.

```powershell
cmake -S Testes -B build-testes -DCMAKE_BUILD_TYPE=Release
cmake --build build-testes --config Release
ctest --test-dir build-testes -C Release --output-on-failure
```

## Referências da montagem

- [BitDogLab, especificação V5.3, item 11 do conector de expansão](https://github.com/BitDogLab/BitDogLab/blob/main/doc/Bitdoglab%20V6/README.md)
- [Raspberry Pi, mapa físico da Pico W](https://datasheets.raspberrypi.com/picow/PicoW-A4-Pinout.pdf)
- [Keysight, referência de terra e conexão das pontas](https://www.keysight.com/used/us/en/knowledge/guides/how-to-connect-an-oscilloscope-to-a-circuit)
- [Raspberry Pi, GPIO no Pico SDK](https://www.raspberrypi.com/documentation/pico-sdk/hardware.html#gpio_xor_mask)
