# Como compilar e gravar os 18 programas

[Índice](README.md) · [Conferência na placa](CONFERENCIA.md) · [Resultados dos testes](VERIFICACAO.md)

## 1. Abrir o material

Extraia o repositório ou faça uma cópia com Git. Identifique a pasta `BitDogLab_00` que contém `CMakeLists.txt`, `.vscode`, `Ferramentas` e `Bibliotecas`. Abra essa pasta para trabalhar com o módulo inteiro. Se usar a pasta clonada, conserve a estrutura. Os comandos deste guia usam `C:\BitDogLab\Curso-BitDogLab\BitDogLab_00`. Se você já usa `C:\BitDogLab\BitDogLab_00`, ajuste somente o caminho inicial. Evite copiar uma pasta `build` gerada em outro local.

**Primeiro contato.** Para acender o LED verde, escolha P01. Este guia usa P09_GP18 como exemplo de transferência. Troque o nome do alvo no comando e no nome do arquivo para testar outra prática. O osciloscópio é opcional para observar o LED.

**Medição em dois canais.** Veja [P10_GP18_GP19](P10_GP18_GP19/README.md) para comparar 2 Hz e 5 Hz ou [E03_V1_GP18_GP19](E03_V1_GP18_GP19/README.md) para medir o pulso do botão. O E03 original fica na pasta `E03` e usa o nome de alvo `E03_V1`.

| Se você deseja… | Abra… | Resultado |
|---|---|---|
| Usar **Import Pico Project** e gravar apenas um exemplo | `BitDogLab_00\P09_GP18` ou outra pasta de prática | `P09_GP18\build\P09_GP18.elf` |
| Usar PowerShell dentro dessa prática | A mesma pasta | O mesmo arquivo local |
| Escolher o alvo na raiz pelo PowerShell ou por **Ctrl+Shift+B** | `BitDogLab_00` | `BitDogLab_00\build\P09_GP18.elf` |
| Levar só um programa para a aula | O ZIP gerado em [Exportados](#8-distribuir-um-projeto) | Uma cópia com os próprios módulos e `build` |

Os exemplos P01 a P10 e E03 compartilham `Bibliotecas` e `Ferramentas` no curso. Para abrir uma dessas pastas no VS Code, mantenha as demais no lugar. Para copiá-la isoladamente, gere o ZIP individual pela seção 8. Uma alteração na cópia não altera os fontes do curso.

## 2. Preparar o VS Code

Use a extensão [Raspberry Pi Pico](https://marketplace.visualstudio.com/items?itemName=raspberry-pi.raspberry-pi-pico) da Raspberry Pi. Esta edição usa `pico_w`, RP2040, Pico SDK 2.1.1, GCC Arm 14.2.Rel1, CMake 3.20 ou superior, Ninja e picotool compatível com o SDK. A máquina da bancada já compilou com CMake 3.31.5. A versão 2.0.0 do picotool foi usada no terminal da bancada para comunicação USB. Para gerar UF2 com o SDK 2.1.1, use o pacote de ferramentas compatível instalado pela extensão.

Se o terminal já reconhece `cmake --version` e `arm-none-eabi-gcc --version`, prossiga. Se o CMake estiver fora do PATH, abra a raiz do módulo e use **Terminal → Executar Tarefa → Módulo 00 | Configurar VS Code e compilar P01**. Essa tarefa opcional procura as ferramentas no perfil e ajusta as configurações locais da pasta. Abra um novo terminal depois do ajuste. A [seção 6](#6-compilar-pelo-powershell) mostra outra forma de chamar o CMake.

A pasta do curso inclui o arquivo opcional [BitDogLab_00.code-workspace](BitDogLab_00.code-workspace). Ele mantém o perfil PowerShell da bancada, com SDK 2.1.1, CMake 3.31.5 e GCC Arm 14_2_Rel1, e abre a pasta atual. Em computadores com outras versões, abra diretamente a pasta. Consulte também o [guia ilustrado](Guia_BitDogLab_00_VSCode.pdf).

## 3. Usar a extensão Raspberry Pi Pico

1. Abra uma janela nova. No painel da Raspberry Pi Pico, escolha **Import Pico Project**. Também é possível buscar o comando pela paleta **Ctrl+Shift+P**.
2. Selecione `C:\BitDogLab\Curso-BitDogLab\BitDogLab_00\P09_GP18`. A pasta deve conter `CMakeLists.txt`, `firmware.cmake` e `pico_sdk_import.cmake`. As pastas `src`, `Testes` e `build` têm outras funções.
3. Se solicitado, selecione **Pico W**, **SDK 2.1.1** e **Release**. Para uma prática individual deixe a integração com CMake Tools desmarcada. A pasta possui um único executável. A importação gera os arquivos do editor para o computador atual.
4. Aguarde a configuração e clique em **Compile Project**. Confira o nome do ELF na pasta `build` da prática. O fim da etapa de configuração do CMake, sozinho, não garante a compilação.
5. Com a Pico W em BOOTSEL, selecione **Run Project (USB)** na extensão Pico. A paleta também pode mostrar **Run Pico Project (USB)**. O botão genérico do CMake Tools pode tentar executar o ELF do RP2040 no Windows.
6. Confira o resultado. No P09_GP18, o verde e GP18 mudam juntos a cada 250 ms. Para a próxima prática, importe a outra pasta.

Para repetir a experiência na mesma pasta já importada, reabra a pasta e use **Compile Project** e **Run**. Uma nova importação pode recriar configurações em `.vscode`. Guarde personalizações antes de reimportar.

### Opção para quem prefere todos os alvos na mesma janela

A raiz tem vários executáveis. Se preferir importar a **raiz** pela extensão, use uma cópia separada e marque **Use CMake Tools Integration**. A importação pode substituir as tarefas de **Ctrl+Shift+B** da pasta. Pelo CMake Tools, escolha o kit **Pico** se oferecido, a variante **Release** e o mesmo alvo de compilação e de execução. Use a paleta **CMake: Set Launch/Debug Target** para selecionar, por exemplo, **P09_GP18**. Confira o nome antes de acionar **Run** da extensão Pico. Sem essa integração, prefira importar uma prática individual.

## 4. Gravar e executar

A gravação substitui o programa que está na placa. Conecte somente a placa em teste. Para entrar em BOOTSEL, desligue a placa das fontes, segure BOOTSEL da Pico W ao conectar o cabo USB de dados e solte o botão. Não confunda BOOTSEL com A, B ou Reset da BitDogLab.

Use apenas uma das opções em cada gravação.

- **Extensão Pico** — Após compilar, use **Run Project (USB)**.
- **picotool** — Confira o dispositivo e grave o ELF pelo terminal conforme a seção 6. Essa opção usa comunicação direta por USB e pode funcionar mesmo sem uma letra de unidade no Windows.
- **UF2** — Quando a unidade **RPI-RP2** aparecer, copie para ela apenas o arquivo `.uf2` correspondente ao alvo compilado. Aguarde o reinício.

Os programas desta edição desativam a saída padrão USB e UART. Se a placa estiver executando o exemplo e não responder ao próximo comando de gravação, coloque-a em BOOTSEL novamente. Um LED que se apaga após 1 s é o comportamento previsto no P02.

## 5. Escolher outro programa

Na raiz, pressione **Ctrl+Shift+B** e escolha o alvo. Pelo terminal use o mesmo nome em `-DALVO=`. A opção **TODOS** gera 18 pares ELF/UF2. Cada gravação usa um único programa.

| Pasta para importar no módulo | Alvo na raiz | O que observar |
|---|---|---|
| [P01](P01/README.md) | `P01` | O verde do LED central fica aceso. |
| [P02](P02/README.md) | `P02` | O verde acende por cerca de 1 s na partida e depois se apaga. |
| [P03](P03/README.md) | `P03` | O verde pisca a 1 Hz com 500 ms em cada nível. |
| [P04](P04/README.md) | `P04` | Vermelho, verde e azul acendem em sequência durante 500 ms por cor. |
| [P05](P05/README.md) | `P05` | O verde alterna a cada 50 ms. O período nominal é 100 ms, ou 10 Hz. |
| [P06](P06/README.md) | `P06` | A frequência de 5 Hz resulta em 100 ms por nível e 200 ms por ciclo no verde. |
| [P07](P07/README.md) | `P07` | O botão A aciona o vermelho enquanto permanece pressionado. |
| [P08](P08/README.md) | `P08` | O botão B aciona o azul enquanto permanece pressionado. |
| [P09](P09/README.md) | `P09` | O verde começa apagado e muda a cada 250 ms, o que dá 2 Hz. |
| [P10](P10/README.md) | `P10` | O verde pisca a 2 Hz e o azul a 5 Hz, simultaneamente. |
| [E03](E03/README.md) | `E03_V1` | O verde pisca a 2 Hz e o botão B comanda o azul. A leitura ocorre a cada 10 ms. |
| [P05_GP18](P05_GP18/README.md) | `P05_GP18` | GP11 e GP18 alternam juntos a 10 Hz. Cada nível dura 50 ms. |
| [P06_GP18](P06_GP18/README.md) | `P06_GP18` | GP11 e GP18 alternam juntos a 5 Hz. Cada nível dura 100 ms. |
| [P07_GP18](P07_GP18/README.md) | `P07_GP18` | O botão A coloca o vermelho e GP18 em nível alto enquanto permanece pressionado. |
| [P08_GP18](P08_GP18/README.md) | `P08_GP18` | O botão B coloca o azul e GP18 em nível alto enquanto permanece pressionado. |
| [P09_GP18](P09_GP18/README.md) | `P09_GP18` | GP11 e GP18 começam em zero e se invertem juntos a cada 250 ms. O período é 500 ms e a frequência é 2 Hz. |
| [P10_GP18_GP19](P10_GP18_GP19/README.md) | `P10_GP18_GP19` | GP18 e verde a 2 Hz. GP19 e azul a 5 Hz. |
| [E03_V1_GP18_GP19](E03_V1_GP18_GP19/README.md) | `E03_V1_GP18_GP19` | GP18 e verde a 2 Hz. GP19 e azul acompanham B, lido a cada 10 ms. |

As variantes com `_GP18` espelham o comando do respectivo canal do LED em uma segunda GPIO. As práticas P10_GP18_GP19 e E03_V1_GP18_GP19 espelham também o azul em GP19. Nunca interligue essas duas saídas. Desligue a placa ao alterar a montagem. [Veja as ligações e os ensaios de P05](P05_GP18/README.md).

## 6. Compilar pelo PowerShell

Na raiz do módulo, o comando original aceita os 18 alvos.

```powershell
Set-Location -LiteralPath 'C:\BitDogLab\Curso-BitDogLab\BitDogLab_00'
cmake -DALVO=P09_GP18 -P .\Ferramentas\compilar.cmake
```

Também é possível entrar diretamente na pasta de qualquer exemplo. Esse modo usa o mesmo diretório de compilação da extensão na prática individual.

```powershell
Set-Location -LiteralPath 'C:\BitDogLab\Curso-BitDogLab\BitDogLab_00\P09_GP18'
cmake -P .\compilar.cmake
```

Quando `cmake` está fora do PATH, use o caminho já localizado no computador de referência, a partir da pasta da prática.

```powershell
$cmakeExe = "$env:USERPROFILE\.pico-sdk\cmake\v3.31.5\bin\cmake.exe"
& $cmakeExe -P .\compilar.cmake
```

**Conferir a placa antes de gravar.** Após a compilação bem-sucedida, permaneça na pasta em que executou o comando. Se o picotool já está definido no mesmo terminal, use `& $picotool info -d`. Para localizá-lo numa nova sessão, use o bloco abaixo.

```powershell
$picotool = Get-ChildItem -LiteralPath "$env:USERPROFILE\.pico-sdk\picotool" -Recurse -File -Filter 'picotool.exe' |
    Sort-Object FullName -Descending |
    Select-Object -First 1 -ExpandProperty FullName
if (-not $picotool) { throw 'picotool.exe ausente. Confira a instalacao da extensao Pico.' }
& $picotool info -d
```

Confira se o dispositivo mostrado é o RP2040 da placa em teste. Execute o bloco a seguir quando quiser substituir o programa da placa. Por segurança, a compilação é repetida para o alvo selecionado e uma falha interrompe a operação. O comando usa `cmake` no PATH ou a variável `$cmakeExe` acima.

```powershell
& {
    $ErrorActionPreference = 'Stop'
    $alvo = 'P09_GP18'
    $cm = if ($cmakeExe) { $cmakeExe } else { 'cmake' }
    if (Test-Path -LiteralPath '.\Ferramentas\compilar.cmake') {
        & $cm "-DALVO=$alvo" -P .\Ferramentas\compilar.cmake
    } elseif (Test-Path -LiteralPath '.\compilar.cmake') {
        & $cm "-DALVO=$alvo" -P .\compilar.cmake
    } else {
        throw 'Volte para a raiz do modulo ou para a pasta do exemplo.'
    }
    if ($LASTEXITCODE -ne 0) { throw 'Falha ao compilar. Gravacao cancelada.' }
    $elf = (Resolve-Path -LiteralPath ".\build\$alvo.elf").Path
    & $picotool load -v -x $elf
    if ($LASTEXITCODE -ne 0) { throw 'Falha na gravacao ou verificacao.' }
}
```

O comando direto que já funcionou na bancada continua disponível. Na pasta do exemplo, use `& $picotool load -v -x .\build\P09_GP18.elf`. Se já estiver dentro de `build`, o caminho relativo será `.\P09_GP18.elf`. A opção `-v` solicita verificação e `-x` inicia a execução. Ao trocar de pasta, confirme o nome e a data do arquivo.

## 7. Localizar a dificuldade

| Sintoma | Ação |
|---|---|
| A janela mostra apenas **Configuring done** e **Generating done** | Clique em **Compile Project** e espere o final da compilação no terminal. |
| Aparece uma lista com E03_V1, P01, P02 e outros alvos | A raiz está aberta. Para trabalhar com um único exemplo, importe sua pasta em nova janela. |
| A extensão procura `BitDogLab_00.elf` | A raiz contém vários alvos. Use uma prática individual ou reimporte uma cópia da raiz com integração CMake Tools. |
| O SDK aponta para uma instalação antiga | Confira `$env:PICO_SDK_PATH`. Prefira `$env:USERPROFILE\.pico-sdk\sdk\2.1.1` nesta edição. |
| O CMake acusa cache de outra pasta | Feche a compilação e renomeie apenas a pasta `build` gerada naquele projeto. Configure novamente. |
| O picotool não consegue abrir o ELF | Confira `Get-Location` e `Get-ChildItem .\build\*.elf` a partir da pasta de compilação. |
| O programa roda, mas o GP18 não alterna | Confira o sufixo `_GP18`. No P07 e no P08 o comando depende do botão. |
| O osciloscópio informa “Sem bordas” para um único toque | Meça a largura do pulso. Para determinar o período são necessárias bordas sucessivas equivalentes. |

## 8. Distribuir um projeto

Na raiz de `BitDogLab_00`, use **Terminal → Executar Tarefa → Módulo 00 | Exportar ZIP independente** e selecione o alvo desejado. No PowerShell, escolha um dos comandos.

```powershell
cmake -DALVO=P01 -P Ferramentas/exportar.cmake
cmake -DALVO=TODOS -P Ferramentas/exportar.cmake
```

O primeiro exporta P01. O segundo gera os 18 projetos em uma nova pasta com nome exclusivo dentro de `Exportados`. Cada ZIP contém os fontes da prática, os módulos necessários, o CMake e as orientações locais. Para o exemplo de referência, o ZIP se chama `E03_V1.zip`. Extraia-o e importe a pasta que contém `CMakeLists.txt`.

Os testes, as aulas, as fotografias e os relatórios completos ficam no repositório. Exporte novamente depois de alterar um fonte. Os arquivos em `Exportados` e `build` são locais e o Git os ignora.

## Referências

- [Extensão oficial Raspberry Pi Pico e integração com o CMake Tools](https://github.com/raspberrypi/pico-vscode)
- [Compilar e executar com a extensão](https://www.raspberrypi.com/news/get-started-with-raspberry-pi-pico-series-and-vs-code/)
- [Pico SDK 2.1.1](https://github.com/raspberrypi/pico-sdk/tree/2.1.1)
- [picotool e seus comandos USB](https://github.com/raspberrypi/picotool)
