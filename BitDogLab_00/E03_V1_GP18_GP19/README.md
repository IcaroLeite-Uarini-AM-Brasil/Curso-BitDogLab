# E03 V1 • O botão B altera o ritmo do verde?

<!-- INICIO-LOCAL -->
**E03_V1_GP18_GP19 · BitDogLab V5.3.1 · Pico W · C11 · um núcleo · sem FreeRTOS**

**Objetivo.** Verificar se o LED verde continua piscando a 2 Hz enquanto o botão B comanda o azul. O osciloscópio permite medir o período do verde antes, durante e depois do toque, mesmo quando a mistura de cores dificulta a observação direta do LED.

| Canal e cor na tela | Ponta de prova | Comando reproduzido | Previsão |
|---|---|---|---|
| CH1 amarelo | GP18 | Verde do RGB, GP11 | Inversão a cada 250 ms, período de 500 ms |
| CH2 verde | GP19 | Azul do RGB, GP12 | Nível alto enquanto a amostra de B indicar contato fechado |

### 1. Conservar a montagem do P10

Use os mesmos dois pontos de prova já identificados no P10 de dois canais. A referência das duas pontas é o GND digital comum da placa. Se precisar alterar os cabos, desligue a alimentação e desconecte a USB antes de mexer nas ligações. Use apenas GND compatível com o terra do osciloscópio para as duas garras. Nunca coloque uma garra em uma GPIO ou alimentação.

- **CH1** no GP18 e **CH2** no GP19. Deixe essas saídas livres de outros circuitos que possam dirigir os sinais.
- Use o botão B da própria BitDogLab. Ele atua no GP6, configurado como entrada com resistor interno de elevação (*pull-up*).
- Mantenha GP6, GP11, GP12, GP18 e GP19 separados. O programa já reproduz os comandos nas saídas de medição.
- A documentação da placa cita GP18 no contato 14, GP19 no 12 e GND nos contatos 1 e 13 do conector de expansão. Prefira as identificações confirmadas na sua placa. Se houver dúvida sobre a orientação, confira a continuidade com a placa sem alimentação antes de conectar as pontas.

### 2. Compilar e gravar um único programa

Se você baixou o repositório, pode importar diretamente a pasta desta prática em `BitDogLab_00`. Os caminhos a seguir exemplificam o uso de uma cópia individual.

O nome completo do alvo é **E03_V1_GP18_GP19**. O exemplo original **E03_V1** controla o LED sem reproduzir seus comandos em GP18 e GP19. Para manter intacto o curso que já está em uso, extraia o ZIP individual diretamente em `C:\BitDogLab`. Confira se o arquivo `CMakeLists.txt` está na pasta indicada abaixo. Escolha uma das duas alternativas.

#### A. Extensão Raspberry Pi Pico

1. Abra uma nova janela do VS Code. Em **Raspberry Pi Pico → Import Project**, escolha `C:\BitDogLab\E03_V1_GP18_GP19`.
2. Se solicitado, selecione Pico W (`pico_w`), SDK 2.1.1 e Release. A pasta individual tem um único alvo. A integração com CMake Tools é opcional.
3. Use **Compile Project**. Confira a geração de `build\E03_V1_GP18_GP19.elf`.
4. Para gravar, mantenha BOOTSEL pressionado ao conectar a Pico W via USB de dados. Solte o botão e use **Run Project (USB)** da extensão Pico. Mantenha apenas a placa de teste conectada. A gravação substitui o P10 que estiver na memória.

#### B. PowerShell no terminal do VS Code

Na pasta individual, compile com o CMake. O trecho procura também a versão da extensão usada nesta bancada caso o comando esteja fora do PATH.

```powershell
Set-Location -LiteralPath 'C:\BitDogLab\E03_V1_GP18_GP19'
$cmakeExe = (Get-Command cmake.exe -CommandType Application -ErrorAction SilentlyContinue | Select-Object -First 1).Source
if (-not $cmakeExe) {
    $cmakeExe = "$env:USERPROFILE\.pico-sdk\cmake\v3.31.5\bin\cmake.exe"
}
& $cmakeExe -P .\compilar.cmake
```

Espere a mensagem **UF2 pronto em**. Se ocorrer um erro, interrompa e confira a instalação. Sem entrar em `build`, coloque a placa em BOOTSEL e identifique o RP2040 pelo picotool instalado na bancada.

```powershell
$picotool = "$env:USERPROFILE\.pico-sdk\picotool\2.0.0\picotool\picotool.exe"
& $picotool info -d
```

Com o RP2040 correto identificado, grave, verifique e inicie o programa. A gravação substitui o firmware anterior. O reconhecimento por picotool dispensa localizar uma letra de unidade RPI-RP2.

```powershell
& $picotool load -v -x .\build\E03_V1_GP18_GP19.elf
```

Se o terminal já estiver em `build`, o arquivo é `.\E03_V1_GP18_GP19.elf`. O ELF é executado pela Pico W. Se usar a nova edição integrada, escolha **Ctrl+Shift+B → E03_V1_GP18_GP19** ou, na raiz `BitDogLab_00`, use `cmake -DALVO=E03_V1_GP18_GP19 -P Ferramentas/compilar.cmake`. Cada pasta tem seu próprio diretório de compilação.

### 3. Primeiro teste com o LED

1. Deixe B solto. O verde deve piscar duas vezes por segundo.
2. Segure B por cerca de dois segundos. O azul fica aceso. Quando o verde também acende, a mistura pode parecer ciano. Ao apagar o verde, permanece o azul.
3. Solte B. O azul deve apagar na próxima leitura que detectar a soltura. O verde continua seu ritmo.
4. Com B solto, pressione apenas A. A saída do azul deve permanecer baixa.

### 4. Capturar um toque no Agilent InfiniiVision DSO-X 2012A

| Ajuste | Valor inicial |
|---|---|
| CH1 e CH2 | Acoplamento CC. Pontas e canais com a mesma atenuação, 10× na bancada |
| Vertical | 2 V/div nos dois canais. Posicione o CH1 acima e o CH2 abaixo |
| Horizontal | 100 ms/div, referência no centro e deslocamento zero |
| Disparo para o toque | Borda de subida do **CH2**, nível de 1,65 V |
| Medições do CH1 | Frequência e período |
| Medição do CH2 | Largura positiva do pulso (`+ Width`) |

**Primeiro confira o CH1.** Com B solto, use Run/Stop em aquisição contínua e disparo pelo CH1. Confira 2 Hz e 500 ms. Segure B e observe se o período se mantém. Solte B. O CH2 deve voltar ao nível baixo.

**Agora capture o toque.** Troque a fonte de disparo para CH2, em borda de subida. No menu **Meas**, mantenha frequência e período no canal 1. Remova as medidas de frequência e período do canal 2 usadas no P10. Selecione **Fonte 2 → Tipo +Largura (+ Width) → Adicionar Medição**. O nome pode variar com o idioma do instrumento.

1. Com B solto, pressione **Single** no osciloscópio. Aguarde o instrumento ficar armado.
2. Dê um toque curto em B e solte, tentando manter o toque entre 0,2 e 0,4 s. As duas bordas verdes devem ficar visíveis.
3. Conte as divisões entre duas subidas ou duas descidas consecutivas do amarelo. Cinco divisões de 100 ms correspondem a 500 ms.
4. No verde, conte da subida à descida seguinte. Multiplique por 100 ms/div e compare com a largura positiva medida no CH2.
5. Repita com outro tempo de toque. O pulso verde deve mudar de largura enquanto o período amarelo se mantém. Fotografe os dois traços com as escalas e a coluna de medições visíveis.

**Se o pulso sair da tela**, com o disparo ao centro só há 500 ms à direita. Dê um toque mais curto ou amplie a janela para 200 ms/div e repita a captura. Se o instrumento esperar indefinidamente, solte B, confira a fonte CH2, o nível de disparo e a borda, rearme e pressione novamente. Um toque isolado pode gerar “Sem bordas” em Freq(2) ou Período(2), pois não há um segundo ciclo. A largura positiva requer apenas uma subida e a descida seguinte.

### 5. Explicar o programa em C

| Arquivo | Função na prática |
|---|---|
| [inicio.c](src/inicio.c) | Chama a preparação e entrega o controle ao laço V1. |
| [parametros.h](inc/parametros.h) | Declara os dois intervalos como constantes simbólicas e verifica se são positivos. |
| [v1.c](src/v1.c) | Mantém uma referência para cada prazo e lê o relógio uma vez por passagem. |
| [intervalo.c](src/intervalo.c) e [tempo.c](src/tempo.c) | Verificam os prazos e obtêm o tempo em milissegundos. |
| [exemplo.c](src/exemplo.c) | Separa a inicialização e as duas atividades em procedimentos. |
| [botao.c](src/botao.c) | Converte o nível baixo do GP6 em verdadeiro quando B está pressionado. |
| [saidas.c](src/saidas.c) | Inverte o par verde e atribui ao par azul o estado lido. |

**Por que dois testes independentes?** A cada 250 ms ocorre também a 25ª leitura de B daquele intervalo. Os dois `if` permitem executar as duas atividades na mesma passagem. A primeira inverte o verde. A segunda consulta B e atualiza o azul. O programa usa um núcleo, com execução sequencial e sem espera bloqueante. A consulta contínua ocupa o núcleo 0.

**Por que comandos diferentes?** O verde precisa inverter seu estado anterior. Um único XOR seleciona o verde e GP18. Para o azul, a mesma leitura repetida deve manter a luz estável. Uma atribuição com máscara atualiza simultaneamente o azul e GP19. O periférico conserva os níveis. O código dispensa variáveis adicionais para memorizar as cores.

| Programa | Verde | Azul | Pontos de prova |
|---|---|---|---|
| P10_GP18_GP19 | 2 Hz | 5 Hz fixos | GP18 e GP19 |
| E03_V1 original | 2 Hz | Acompanha B | Apenas os canais do LED |
| E03_V1_GP18_GP19 | 2 Hz | Acompanha B | GP18 e GP19 |

**O que o CH2 mede?** A saída do programa depois de ler GP6. O botão físico é ativo em nível baixo e o GP19 fica alto quando o programa reconhece o toque. Em funcionamento regular, uma mudança estável pode aguardar quase 10 ms até a próxima consulta, mais o tempo de execução. Um pulso que comece e termine entre consultas pode passar despercebido. A amostragem periódica por si só não garante a eliminação de repiques. Para medir diretamente o atraso da leitura, seria necessário observar também o GP6.

### 6. Primeira captura na BitDogLab

Na janela de 1 s, o CH1 amarelo sobe enquanto o CH2 verde está alto. As duas descidas consecutivas do CH1, uma antes do pulso e outra depois, estão separadas por cinco divisões. O intervalo que contém o toque conserva o período de 500 ms dentro da resolução da captura.

| Grandeza | Leitura | Origem |
|---|---:|---|
| Frequência no CH1, GP18 | 2,0000 Hz | Freq(1) no visor |
| Período no CH1, GP18 | 500,0 ms | Período(1) no visor |
| Largura positiva no CH2, GP19 | ≈ 140 ms | Cerca de 1,4 divisões × 100 ms/div |
| Frequência e período do CH2 | Sem bordas | Só um pulso completo no trecho visível |

**Como interpretar “Sem bordas”.** O CH2 tem uma subida e uma descida. Para calcular um período é preciso observar uma repetição, por exemplo, duas subidas consecutivas. A distância da subida à descida seguinte mede quanto tempo o GP19 ficou alto. Esse intervalo corresponde ao comando do LED azul amostrado a cada 10 ms. A foto não permite medir a duração exata do contato mecânico nem o atraso entre GP6 e GP19.

**Como aproveitar a tela parada.** O instrumento mostra **Fonte 2** no menu de medição inferior e **1** junto ao nível de disparo de 1,65 V, no alto. São seleções independentes. Os dois canais estão em 1 V/div e a base horizontal em 100 ms/div. Não é preciso alterar as escalas ou regravar o programa para ler a captura.

1. Mantenha a aquisição parada e abra **Limpar Medição**. Retire apenas **Freq(2)** e **Período(2)**, uma de cada vez. Preserve as duas leituras do canal 1.
2. Com **Fonte 2**, pressione a tecla abaixo de **Tipo**. Gire o seletor até **+Largura** e pressione **Adicionar Medição**. Anote a largura indicada e compare com os 140 ms estimados.
3. Se precisar usar os cursores de tempo, posicione X1 no meio da subida e X2 no meio da descida do traço verde. Leia a diferença de tempo.
4. Para um segundo toque, selecione o disparo por borda de subida no CH2 a 1,65 V. Com B solto, pressione **Single**, aguarde o instrumento armar e dê um toque um pouco mais longo. Mantenha a descida visível. Compare a nova largura com o período do CH1.

Os 400 ms da simulação vêm de um toque definido no teste. Na placa, a largura depende do operador. O objetivo é verificar se o CH1 mantém seu ritmo quando a largura do pulso do CH2 muda.

### 7. Ficha para a conferência individual

| Ensaio | Período CH1 | Frequência CH1 | CH2 ou largura positiva | Observação |
|---|---|---|---|---|
| B solto | | | | |
| B mantido pressionado | | | | |
| Primeiro toque | 500,0 ms | 2,0000 Hz | ≈ 140 ms | Estimativa pela grade. Aguardando +Largura(2). |
| Segundo toque | | | | |
| Apenas A | | | | |

Anote o método de gravação utilizado e a versão da placa. Compare as leituras com o período nominal de 500 ms. Se aparecer uma diferença, guarde a captura com as escalas e as medições. Registre separadamente os testes pelo terminal, pela extensão e a decisão de publicação.
<!-- FIM-LOCAL -->

## Registro da bancada

[![Pulso único no CH2. O CH1 sobe durante o toque e o instrumento indica 500,0 ms no CH1.](figuras/E03_V1_Pulso_B.png)](figuras/E03_V1_Pulso_B.png)

[Fotografia original completa](fotos/E03_V1_Pulso_B_Original.jpeg) · [Painel ampliado em 1920 × 1080](figuras/E03_V1_Pulso_B.png)

O painel usa duas áreas da mesma foto, com a perspectiva corrigida. A seta e a estimativa em milissegundos foram acrescentadas ao painel. A coluna da direita reproduz as leituras originais. O roteiro usa as associações de GPIOs da montagem do P10.

## Conferir a previsão no gráfico

[![Simulação com um pulso de 400 ms no CH2 e dois ciclos no CH1](figuras/E03_V1_Botao_B.png)](figuras/E03_V1_Botao_B.png)

O gráfico usa os níveis gerados pelo teste em C entre os instantes 400 ms e 1.400 ms da simulação. O contato fecha aos 897 ms e abre aos 1.296 ms. O programa detecta as mudanças aos 900 e 1.300 ms. O pulso de 400 ms serve de exemplo. A origem horizontal foi deslocada para o disparo do CH2. Em uma captura real, as transições do CH1 podem aparecer em outras posições.

## Teste de lógica em computador

Com CMake e compilador C nativo, use os comandos abaixo na pasta da prática. O teste usa GPIOs e relógio simulados e não grava a placa.

```powershell
cmake -S Testes -B build-testes -DCMAKE_BUILD_TYPE=Release
cmake --build build-testes --config Release
ctest --test-dir build-testes -C Release --output-on-failure
```

O [teste em C](Testes/teste.c) verifica 2.000 ms com duas passagens por milissegundo, oito inversões, 200 leituras e 200 comandos do par azul. Exercita a partida com B pressionado, um pulso de 4 ms perdido entre leituras, mudanças em prazos coincidentes, um pino vizinho e a virada do contador de 32 bits. A simulação não mede os níveis elétricos da placa.

## Arquivos de conferência

A compilação local gera o ELF e o UF2 na pasta `build`. Compile em `build` para executar o seu próprio código. A compilação de referência usou Linux, Pico SDK 2.1.1, Pico W, GCC Arm 14.2.1, CMake 3.31.6 e Ninja. O UF2 da pasta individual coincidiu com o da raiz e com o gerado pela tarefa do importador Pico. A primeira captura da placa está registrada na seção 6. A imagem não identifica o método de gravação utilizado no Windows.

## Referências para a bancada

- [BitDogLab, item 11 do conector de expansão](https://github.com/BitDogLab/BitDogLab/blob/main/doc/Bitdoglab%20V6/README.md)
- [Keysight, ligação da referência das pontas](https://www.keysight.com/used/us/en/knowledge/guides/how-to-connect-an-oscilloscope-to-a-circuit)
- [Keysight, aquisição Single, p. 178](https://www.keysight.com/us/en/assets/9018-03426/user-manuals/9018-03426.pdf#page=178)
- [Keysight, largura de pulso positiva, p. 217](https://www.keysight.com/us/en/assets/9018-03426/user-manuals/9018-03426.pdf#page=217)
- [Keysight, manual em português, medições automáticas, pp. 208–209](https://www.keysight.com/br/pt/assets/9018-03426/user-manuals/9018-03426.pdf#page=208)
- [Keysight, manual em português, largura de pulso, p. 221](https://www.keysight.com/br/pt/assets/9018-03426/user-manuals/9018-03426.pdf#page=221)
