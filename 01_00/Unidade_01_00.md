# BitDogLab · Módulo I · Unidade 00

[Voltar ao início](README.md) · [Caderno interativo](M01_U00_RGB_250.html) · [Versão para impressão](M01_U00_RGB_250.pdf)


## 01 · Do projeto vazio ao LED RGB

Unidade 00 do Módulo I  ·  Programação para microcontroladores

**Vermelho → verde → azul → vermelho** · 250 ms por cor.

Como um texto escrito em C vira um programa na placa? Você vai começar com uma pasta vazia, escolher a Pico W no CMake e acompanhar a criação do arquivo UF2 que instala o programa na placa.

### Duas montagens do mesmo programa

| Percurso | O que você vai fazer |
| --- | --- |
| **A · Independente** | Criar as pastas, instalar as ferramentas, escrever o CMakeLists.txt, compilar no terminal e gravar com o picotool. |
| **B · Import Project** | Criar outro perfil do VS Code, preparar uma pasta limpa, importar com a extensão oficial, compilar e executar pela USB. |

### Antes de começar

Use Windows 10 ou 11 de 64 bits em um computador x64, uma BitDogLab V5.3.1 com Raspberry Pi Pico W, cabo USB de dados e acesso à internet para as instalações. Os comandos usam PowerShell. A montagem usa o LED RGB central da BitDogLab.

> **Como estudar**<br>
> Na primeira passagem, comece com uma pasta vazia e digite os arquivos. Deixe o ZIP de referência extraído em outra pasta. Consulte-o para comparar seu trabalho. Na segunda passagem, faça a importação em uma pasta limpa.

Na versão HTML, use o índice, os botões de cópia e o controle de tempo. No PDF, use as páginas 4 a 17 para o método A e 18 a 21 para o B. A comparação e as atividades começam na página 22.


## 02 · O que o LED deve fazer?

Acompanhe uma volta completa antes de programar.

**Sequência ideal** 0 ms → vermelho, 250 ms → verde, 500 ms → azul e 750 ms → vermelho.

| Intervalo ideal | GP13 · R | GP11 · G | GP12 · B | Cor visível |
| --- | --- | --- | --- | --- |
| 0 até antes de 250 ms | 1 | 0 | 0 | Vermelho |
| 250 até antes de 500 ms | 0 | 1 | 0 | Verde |
| 500 até antes de 750 ms | 0 | 0 | 1 | Azul |
| Aos 750 ms | 1 | 0 | 0 | Vermelho |

### Por que a espera é bloqueante?

Imagine o programa na linha `sleep_ms(TEMPO_MS)`, com TEMPO_MS igual a 250, logo depois de ligar o vermelho. O fluxo que fez a chamada precisa aguardar o retorno dessa função para executar a próxima linha, que apaga o vermelho. Enquanto isso, a saída continua em nível alto.

A espera bloqueia esse fluxo de execução. Interrupções habilitadas podem ocorrer. A prática usa um núcleo, sem FreeRTOS. Não há leitura de botão entre as cores.

> **Previsão para cada GPIO**<br>
> Cada cor fica cerca de 250 ms acesa e 500 ms apagada. Seu período é de 750 ms, a frequência é aproximadamente 1,33 Hz e o tempo em alto ocupa 1/3 do ciclo. A troca de cor ocorre quatro vezes por segundo. O custo das instruções acrescenta pequenos intervalos.

GP indica o número da GPIO. O 13 em GP13 identifica a GPIO do vermelho. A numeração física dos terminais da Pico é outra. O LED interno da Pico W e a matriz de LEDs da BitDogLab são componentes diferentes.


## 03 · Quem faz o quê?

Acompanhe o caminho entre salvar um texto e ver a placa executar.

| Elemento | Função neste projeto |
| --- | --- |
| VS Code | Edita arquivos, abre o terminal e dispara tarefas. |
| Extensão C/C++ | Fornece sugestões e diagnósticos do IntelliSense. |
| CMakeLists.txt | Receita que declara a placa, os fontes, as bibliotecas e as saídas. |
| CMake | Lê a receita e gera instruções de construção. Com Ninja, escreve build.ninja. |
| Ninja | Executa as regras geradas e recompila o que foi alterado. |
| Arm GNU Toolchain | Compila o C para o processador da Pico W. O ligador reúne o seu código com o SDK e produz o ELF. |
| Pico SDK | Fornece cabeçalhos e bibliotecas para controlar GPIOs, tempo e outros recursos do RP2040. |
| picotool | Nesta versão do SDK, participa da geração do UF2. Também oferece operações de gravação pela USB. |
| BOOTSEL | Na partida, permite entrar no modo de gravação USB da Pico W. |

### Três arquivos que respondem a três perguntas

**O que a placa fará?** Leia `main.c`. **Como construir?** Leia `CMakeLists.txt`. **Como localizar o SDK antes de escolher o compilador?** O CMake inclui `pico_sdk_import.cmake`, fornecido pelo próprio SDK.

> **O que significa independente**<br>
> No método A, você pode fechar o VS Code, abrir o PowerShell na pasta do projeto e compilar. O computador ainda precisa do compilador, do CMake, do Ninja, do SDK e do picotool. O método B deixa a extensão organizar essas ferramentas.

Os projetos usam o mesmo código. Cada um terá sua própria pasta `build`. A pasta do SDK fica fora dos projetos. Nunca compartilhe uma pasta de compilação entre os dois métodos.


## 04 · Instalar o VS Code e começar limpo

Use dois perfis para manter separadas as configurações desta aula e as dos projetos anteriores.

### 1 · Instale ou confira o editor

1. Baixe o [VS Code para Windows](https://code.visualstudio.com/download) e selecione o instalador de usuário x64. Se já usa o VS Code, mantenha a instalação.
2. Durante a instalação, conserve a opção **Add to PATH**. Conclua, feche o terminal antigo e abra o **Windows PowerShell** pelo menu Iniciar.
3. Execute o bloco. A primeira linha exibe a versão. A segunda cria o diretório de trabalho se ele ainda não existir.

**PowerShell**

```powershell
code --version
New-Item -ItemType Directory -Path 'C:\BitDogLab' -Force
Set-Location -LiteralPath 'C:\BitDogLab'
Get-Location
```

Se a pasta já existir, `-Force` preserva o conteúdo do diretório. Você pode pular a segunda linha e usar `Get-ChildItem -Directory` após entrar na pasta. Se `code` não for reconhecido, abra o editor pelo menu Iniciar. O [guia de bancada](GUIA.md#preparar-a-pasta-do-curso-no-powershell) detalha os dois casos.

### 2 · Separe os perfis

Cada perfil reúne extensões e preferências. No VS Code, abra a engrenagem → **Profiles** → **New Profile**. Use **Empty Profile** ou **Copy from → None**, conforme a versão. Salve e ative o perfil. O comando `code --profile` das próximas páginas também cria um perfil vazio se o nome ainda não existir.

| Nome sugerido | Extensões usadas |
| --- | --- |
| `BDL-0100-A` | C/C++ da Microsoft. O projeto compila pelo terminal. |
| `BDL-0100-B` | Raspberry Pi Pico oficial e C/C++ da Microsoft. |

> **Proteja o trabalho já feito**<br>
> Use nomes novos se esses perfis já tiverem configurações. Perfis não apagam seus projetos, não isolam as variáveis de ambiente do Windows e não removem uma instalação existente do SDK. Vamos manter os caminhos do método A locais ao projeto.


## 05 · Criar o primeiro projeto do zero

Comece sem a extensão Raspberry Pi Pico. A placa pode ficar desconectada.

### 1 · Crie e abra a pasta do projeto

**PowerShell**

```powershell
$raiz = 'C:\BitDogLab\01_00'
$A = "$raiz\Independente\rgb_250"
$F = 'C:\BitDogLab\Ferramentas_01_00'
New-Item -ItemType Directory -Path $A, $F -Force
Get-ChildItem -LiteralPath $A -Force
code --new-window --profile "BDL-0100-A" "$A"
```

O explorador do VS Code deve mostrar **rgb_250** como pasta aberta. Se a listagem já contiver arquivos de outro ensaio, preserve-os e escolha uma pasta nova. A pasta `Ferramentas_01_00` receberá as ferramentas. Nenhuma delas precisa ficar em `rgb_250`.

### 2 · Configure o perfil A

1. Confirme o perfil **BDL-0100-A** na engrenagem. Pressione **Ctrl+Shift+X**. Procure `@id:ms-vscode.cpptools`, da Microsoft, e instale **C/C++** nesse perfil.
2. Para o primeiro percurso deixe a extensão Pico e o CMake Tools fora do perfil A. O próprio PowerShell executará o CMake.
3. Busque **Terminal: Select Default Profile** pela paleta **Ctrl+Shift+P**, escolha **Windows PowerShell** ou **PowerShell** e abra **Terminal → New Terminal**. Confie na pasta se for a que você acabou de criar.

**PowerShell**

```powershell
Get-Location
$F = 'C:\BitDogLab\Ferramentas_01_00'
Test-Path -LiteralPath $F
```

> **Ponto de conferência**<br>
> O terminal deve estar em C:\BitDogLab\01_00\Independente\rgb_250 e o teste deve responder True. As variáveis do PowerShell valem apenas no terminal em que foram definidas. Por isso, os blocos principais voltam a definir $F.


## 06 · Montar a pasta de ferramentas

Instalação manual e isolada para Windows x64. Use as versões do laboratório.

Faça o download nas páginas oficiais abaixo. Os nomes são links. Para cada ZIP, use **Extrair tudo**. Mova a pasta extraída inteira, com as subpastas, e renomeie conforme a tabela. Use como base `C:\BitDogLab\Ferramentas_01_00`.

| Ferramenta | O que selecionar | Local relativo à base |
| --- | --- | --- |
| [Git for Windows](https://git-scm.com/install/windows) | Instalador x64. Instale para uso na linha de comando. | Instalação normal do Git. |
| [Python 3 para Windows](https://www.python.org/downloads/windows/) | Instale a versão de 64 bits para o usuário. | Ative o PATH do usuário se o instalador oferecer a opção. |
| [CMake 3.31.5](https://github.com/Kitware/CMake/releases/tag/v3.31.5) | ZIP binário Windows x86_64. | `cmake\bin\cmake.exe` |
| [Ninja 1.12.1](https://github.com/ninja-build/ninja/releases/tag/v1.12.1) | Arquivo `ninja-win.zip`. | `ninja\ninja.exe` |
| [Arm GNU 14.2.Rel1](https://developer.arm.com/downloads/-/arm-gnu-toolchain-downloads) | Windows, AArch32 bare-metal, arm-none-eabi. Escolha ZIP. | `arm\bin\arm-none-eabi-gcc.exe` e o G++ ao lado. |
| [Ferramentas Pico](https://github.com/raspberrypi/pico-sdk-tools/releases/tag/v2.1.1-3) | Em Assets, localize o pacote picotool para Windows x64 da série 2.1.1. | Extraia em `picotool`. Preserve as DLLs e os arquivos CMake. |

### Como conferir a extração

O trecho `mingw` identifica a distribuição do compilador para Windows. O trecho `arm-none-eabi` indica o destino embarcado.

**Nome do pacote do compilador**

```text
arm-gnu-toolchain-14.2.rel1-mingw-w64-i686-arm-none-eabi.zip
```

Se o Explorador mostrar `cmake\cmake-3.31.5-windows-x86_64\bin`, há uma pasta intermediária. Mova o conteúdo dessa pasta para `cmake` de modo que `bin` fique logo abaixo. Confira também a pasta `arm`. Baixe os binários para Windows e preserve o conteúdo completo de cada distribuição.

> **O picotool tem duas funções**<br>
> O SDK 2.1.1 usa a ferramenta para gerar o UF2. Depois vamos usá-la para gravar pela USB. Deixe `picotool.exe` e `picotoolConfig.cmake` diretamente na pasta `picotool`, com os demais arquivos do pacote.


## 07 · Obter o Pico SDK e verificar os caminhos

O SDK contém as funções que o programa usa e as regras de compilação do RP2040.

Após instalar Git e Python, reabra o VS Code e o terminal. Confira as duas versões. O Python auxilia os scripts do SDK. Se o comando abrir a loja, confira a instalação e o PATH do usuário. Clone o SDK uma vez, com internet e a pasta de destino ainda inexistente.

**PowerShell**

```powershell
git --version
python --version
$F = 'C:\BitDogLab\Ferramentas_01_00'
git clone --branch 2.1.1 --depth 1 --recurse-submodules `
  https://github.com/raspberrypi/pico-sdk.git "$F\pico-sdk"
```

O acento grave no fim da linha continua o comando no PowerShell. Deixe-o como último caractere, sem espaços depois dele. A opção `--branch` escolhe a versão e `--recurse-submodules` traz as dependências. A mensagem “detached HEAD” é esperada ao selecionar uma etiqueta de versão.

**Conferir a árvore de ferramentas**

```powershell
$F = 'C:\BitDogLab\Ferramentas_01_00'
$itens = @(
  'cmake\bin\cmake.exe'
  'ninja\ninja.exe'
  'arm\bin\arm-none-eabi-gcc.exe'
  'arm\bin\arm-none-eabi-g++.exe'
  'pico-sdk\pico_sdk_init.cmake'
  'pico-sdk\external\pico_sdk_import.cmake'
)
foreach ($item in $itens) {
  $existe = Test-Path -LiteralPath "$F\$item" -PathType Leaf
  Write-Output "$existe  $item"
}
Get-ChildItem "$F\picotool" -Recurse -File |
  Where-Object { $_.Name -in 'picotool.exe','picotoolConfig.cmake' } |
  Select-Object -ExpandProperty FullName
```

> **Antes de escrever o programa**<br>
> Espere seis respostas True e os dois arquivos do picotool. Se encontrar False, corrija a posição da pasta correspondente. Se a clonagem terminou mas os submódulos falharam, execute o comando abaixo dentro do mesmo terminal.

**Somente para completar os submódulos**

```powershell
git -C "$F\pico-sdk" submodule update --init --recursive
```


## 08 · Criar os três arquivos essenciais

Dois arquivos serão escritos por você e o terceiro virá do SDK.

### 1 · Mostre as extensões dos nomes de arquivo

No Explorador de Arquivos do Windows 11, habilite **Exibir → Mostrar → Extensões de nomes de arquivos**. No Windows 10, use a guia **Exibir**. Isso ajuda a identificar nomes acidentais como `CMakeLists.txt.txt` ou `main.c.txt`.

### 2 · Crie os arquivos de texto no VS Code

1. Em **File → Open Folder**, confira se abriu a pasta `C:\BitDogLab\01_00\Independente\rgb_250`.
2. Pressione **Ctrl+Shift+E** para ver o explorador. No ícone **New File**, digite `main.c`. Repita e crie `CMakeLists.txt`. O nome oficial contém o “s” de Lists e termina em .txt.
3. Use **Ctrl+S** a cada edição. Os dois arquivos começam vazios. Você vai preencher o primeiro na próxima página e o segundo na página 11.

### 3 · Copie o arquivo de integração do SDK

**PowerShell**

```powershell
Set-Location 'C:\BitDogLab\01_00\Independente\rgb_250'
$F = 'C:\BitDogLab\Ferramentas_01_00'
Copy-Item -LiteralPath "$F\pico-sdk\external\pico_sdk_import.cmake" `
  -Destination '.\pico_sdk_import.cmake'
Get-ChildItem -File | Select-Object -Property 'Name','Length'
```

| Arquivo | Quem fornece |
| --- | --- |
| `main.c` | Você escreve o comportamento do LED. |
| `CMakeLists.txt` | Você descreve como construir o programa. |
| `pico_sdk_import.cmake` | O SDK fornece o script que inicia a integração com o CMake. |

> **Por que bastam os três?**<br>
> Para compilar pelo terminal, os caminhos serão fornecidos no comando de configuração. A pasta .vscode serve ao editor. A pasta build será criada pelo CMake. Nenhuma delas precisa existir nesta etapa.


## 09 · Escrever o programa em C

Use o mesmo programa nos dois percursos. Digite cada função, salve e confira.

**Editor do VS Code   /   main.c**

```c
#include "pico/stdlib.h"

#define LED_VERMELHO 13u
#define LED_VERDE    11u
#define LED_AZUL     12u
#define TEMPO_MS    250u

static void preparar_cor(unsigned int pino)
{
    gpio_init(pino);
    gpio_put(pino, 0);
    gpio_set_dir(pino, GPIO_OUT);
}

static void mostrar_cor(unsigned int pino)
{
    gpio_put(pino, 1);
    sleep_ms(TEMPO_MS);
    gpio_put(pino, 0);
}

int main(void)
{
    preparar_cor(LED_VERMELHO);
    preparar_cor(LED_VERDE);
    preparar_cor(LED_AZUL);

    while (true) {
        mostrar_cor(LED_VERMELHO);
        mostrar_cor(LED_VERDE);
        mostrar_cor(LED_AZUL);
    }
}
```

O arquivo é curto de propósito. A configuração de cada GPIO aparece em `preparar_cor()`. A função `mostrar_cor()` reúne as três instruções que sempre andam juntas. O `main()` mostra a ordem das cores.

> **Leia de baixo para cima na primeira vez**<br>
> Encontre main, localize as três chamadas de preparação e acompanhe uma volta do while. Depois leia o corpo de mostrar_cor. Ao terminar a chamada do azul, o laço volta ao vermelho. Nenhum botão é usado.


## 10 · Entender cada decisão do programa

O que fica em memória e o que acontece nos pinos durante a espera?

| Trecho | O que acontece |
| --- | --- |
| `#include "pico/stdlib.h"` | Traz declarações usadas pelas GPIOs, tipos e funções de tempo do SDK. |
| `#define` e o sufixo `u` | Dão nomes às GPIOs e ao intervalo. O sufixo indica um inteiro sem sinal. O 250 está em milissegundos. |
| `static void` e `pino` | A função é interna a este arquivo e não devolve valor. O parâmetro identifica qual saída será usada em cada chamada. |
| `gpio_init(pino)` | Prepara o pino para controle digital pelo processador. |
| `gpio_put(pino, 0)` antes da saída | Prepara o nível baixo antes de habilitar a saída, evitando acender uma cor na preparação. |
| `gpio_set_dir(pino, GPIO_OUT)` | Habilita a saída. Cada componente desta placa acende em nível alto. |
| `gpio_put(pino, 1)` | Leva a saída a nível alto. A componente correspondente acende. |
| `sleep_ms(TEMPO_MS)` | Suspende o progresso desse fluxo por cerca de 250 ms. O pino conserva o valor. |
| `gpio_put(pino, 0)` ao final | Apaga a cor. O programa retorna à função chamadora e segue para a próxima cor. |
| `int main(void)` e `while (true)` | O SDK prepara a execução antes de chamar main. A preparação é feita uma vez e a sequência se repete sem condição de saída. |

### Por que o vermelho reaparece?

No fim da terceira chamada o azul é apagado. A próxima volta do laço liga o vermelho. Há um pequeno tempo de execução entre uma escrita e outra, sem espera programada com todas as cores apagadas.

> **Um erro que muda o resultado**<br>
> Se você acrescentar outra chamada do vermelho no fim do laço, a sequência será vermelho, verde, azul, vermelho, vermelho. O vermelho poderá parecer aceso por cerca de 500 ms na passagem de uma volta para outra.


## 11 · Construir o CMakeLists.txt

Cada instrução tem uma função. A ordem inicial importa para escolher o compilador correto.

**Editor do VS Code   /   CMakeLists.txt**

```cmake
cmake_minimum_required(VERSION 3.20)

set(PICO_BOARD pico_w CACHE STRING "Board type")
include(pico_sdk_import.cmake)

project(rgb_250 C CXX ASM)
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

pico_sdk_init()

add_executable(rgb_250 main.c)
target_link_libraries(rgb_250 PRIVATE pico_stdlib)
pico_add_extra_outputs(rgb_250)
```

### Como ler a receita

| Instrução | Por que está aqui |
| --- | --- |
| `cmake_minimum_required` | Define a versão mínima adotada pela aula. Usaremos o CMake 3.31.5. |
| `set(PICO_BOARD …)` | Seleciona pico_w como padrão na configuração inicial. Uma escolha antiga no cache pode prevalecer. |
| `include(…)` antes de `project` | Carrega a integração do SDK antes de o CMake detectar os compiladores. |
| `project(rgb_250 C CXX ASM)` | Dá nome ao projeto e habilita as linguagens do SDK. A aplicação permanece em C. |
| `CMAKE_C_STANDARD` e `REQUIRED` | Solicitam C11 e tornam a seleção obrigatória. |
| `CMAKE_EXPORT_COMPILE_COMMANDS` | Gera as linhas de compilação que o IntelliSense poderá ler com Ninja. |
| `pico_sdk_init()` | Prepara os componentes do SDK no projeto. |
| `add_executable` | Cria o alvo rgb_250 a partir de main.c. |
| `target_link_libraries` | Liga pico_stdlib ao alvo e disponibiliza seus recursos de compilação. PRIVATE limita essa dependência ao alvo. |
| `pico_add_extra_outputs` | Solicita saídas adicionais, incluindo o UF2 usado na gravação. |


## 12 · Configurar a compilação

Primeira etapa do CMake. Ele examina o projeto e escreve as regras dentro de build.

Salve os arquivos com **Ctrl+S**. Execute o bloco inteiro no PowerShell. A lista de argumentos evita uma linha extensa e permite examinar um caminho de cada vez.

**PowerShell   /   1 de 2 · Configurar**

```powershell
Set-Location 'C:\BitDogLab\01_00\Independente\rgb_250'
$F = 'C:\BitDogLab\Ferramentas_01_00'
$cm = "$F\cmake\bin\cmake.exe"
$lista = @(Get-ChildItem "$F\picotool" -Recurse -File `
  -Filter picotoolConfig.cmake)
if ($lista.Count -ne 1) {
    throw 'Confira a pasta e a versao do picotool.'
}
$ptDir = $lista[0].DirectoryName
$opcoes = @(
    '-S', '.', '-B', 'build', '-G', 'Ninja'
    '-DCMAKE_BUILD_TYPE=Release'
    "-DCMAKE_MAKE_PROGRAM:FILEPATH=$F\ninja\ninja.exe"
    "-DPICO_SDK_PATH:PATH=$F\pico-sdk"
    "-DPICO_TOOLCHAIN_PATH:PATH=$F\arm"
    "-Dpicotool_DIR:PATH=$ptDir"
)
& $cm @opcoes
if ($LASTEXITCODE -ne 0) { throw 'Falha ao configurar.' }
```

O operador `&` executa o programa indicado por `$cm`. A expressão `@opcoes` fornece cada item da lista como argumento. `-S .` usa a pasta atual como fonte. `-B build` reserva a pasta de saída. `-G Ninja` escolhe quem executará as regras.

Cada `-D` fornece um valor ao CMake. Indicamos a configuração Release, o arquivo do Ninja, a raiz do SDK, a raiz do compilador e a pasta que contém a configuração do picotool. Os caminhos ficam no cache local deste projeto.

> **Antes de compilar**<br>
> Procure “Configuring done” e “Generating done”. Confira build/CMakeCache.txt, build/build.ninja e build/compile_commands.json. Nesta etapa, o arquivo UF2 ainda não é esperado.


## 13 · Compilar e conferir o resultado

Segunda etapa do CMake. A placa ainda pode permanecer desconectada.

**PowerShell   /   2 de 2 · Compilar**

```powershell
Set-Location 'C:\BitDogLab\01_00\Independente\rgb_250'
$cm = 'C:\BitDogLab\Ferramentas_01_00\cmake\bin\cmake.exe'
& $cm --build .\build --target rgb_250
if ($LASTEXITCODE -ne 0) { throw 'Falha ao compilar.' }
Get-Item '.\build\rgb_250.elf','.\build\rgb_250.uf2' |
  Select-Object -Property 'Name','Length','LastWriteTime'
```

O CMake solicita ao Ninja que construa o alvo `rgb_250`. O compilador transforma os arquivos C em objetos. O ligador reúne os objetos e as bibliotecas. Ao fim, as ferramentas do SDK produzem o UF2.

| Onde procurar | O que verificar |
| --- | --- |
| `build\CMakeCache.txt` | Caminhos descobertos, placa, compiladores e gerador. |
| `build\build.ninja` | Regras de execução escritas pelo CMake. |
| `build\compile_commands.json` | Parâmetros usados ao compilar cada arquivo. |
| `build\rgb_250.elf` | Programa ligado para o RP2040. Ferramentas de gravação e depuração podem usá-lo. |
| `build\rgb_250.uf2` | Arquivo que o picotool vai gravar pela USB. |

### Confira se o alvo realmente é a Pico W

**PowerShell**

```powershell
Select-String -Path .\build\CMakeCache.txt `
  -Pattern '^PICO_BOARD:', '^PICO_SDK_PATH:', '^CMAKE_C_COMPILER:'
```

Confira `pico_w`, o SDK da pasta de ferramentas e o compilador Arm. O teste decisivo é a conclusão sem erros e a presença do UF2 do alvo certo. Se o Ninja informar “no work to do”, os arquivos conhecidos já estavam atualizados.

> **Como recompilar**<br>
> Ao mudar somente main.c, salve e repita o bloco de compilação. Se trocar SDK, placa, gerador ou pasta, faça uma configuração limpa. Após compilar, grave de novo para que a placa execute a nova versão.


## 14 · Gravar pela USB com o picotool

A gravação usa a interface USB da Pico W e dispensa uma letra de unidade no Windows.

### 1 · Coloque a Pico W em BOOTSEL

Conecte somente a placa a programar. Com o cabo de dados conectado, mantenha **BOOTSEL** pressionado, aperte e solte **RESET** e só então solte **BOOTSEL**. Se a placa estiver desligada, segure BOOTSEL enquanto conecta o cabo e solte o botão.

### 2 · Confira o arquivo e a comunicação

**PowerShell   /   Consultar a placa**

```powershell
Set-Location -LiteralPath 'C:\BitDogLab\01_00\Independente\rgb_250'
$picotool = 'C:\BitDogLab\Ferramentas_01_00\picotool\picotool.exe'
Get-Item -LiteralPath '.\build\rgb_250.uf2'
& $picotool info -d
$LASTEXITCODE
```

Confira o arquivo recém-compilado, as informações de uma única placa e o código de retorno 0. Se a consulta falhar, veja a página 23. A ausência de **RPI-RP2** em Get-Volume indica apenas que o Windows não listou esse volume.

### 3 · Grave e observe o LED central

O próximo comando substitui o programa da placa. Use o mesmo terminal para manter a variável `$picotool` definida.

**PowerShell   /   Gravar, verificar e iniciar**

```powershell
& $picotool load -v -x .\build\rgb_250.uf2
$LASTEXITCODE
```

`load` grava o UF2 na memória flash. `-v` confere os dados gravados e `-x` reinicia a Pico W para executar o programa. Confira o retorno 0 e observe vermelho, verde e azul em sequência. Para repetir depois, alimente a placa sem pressionar BOOTSEL.

> **Resultado da bancada · 27/12/2026**<br>
> A compilação gerou um UF2 de 13.312 bytes. A gravação pelo picotool e o funcionamento do LED foram confirmados mesmo sem RPI-RP2 na listagem. O tamanho pode variar em outra compilação.

**Alternativa opcional.** Se a unidade RPI-RP2 estiver visível, também é possível copiar o UF2 para a raiz dela. Escolha um único método de gravação.


## 15 · Configurar o editor e o IntelliSense

Faça esta etapa depois da primeira compilação, quando já existe a base de comandos.

No explorador do VS Code, use **New Folder** para criar `.vscode` dentro de `rgb_250`. Crie os dois arquivos abaixo nessa pasta. O primeiro ajusta preferências locais. O segundo informa ao C/C++ da Microsoft como interpretar o projeto.

**.vscode/settings.json**

```json
{
    "files.encoding": "utf8",
    "editor.insertSpaces": true,
    "editor.tabSize": 4,
    "terminal.integrated.defaultProfile.windows": "Windows PowerShell"
}
```

**.vscode/c_cpp_properties.json**

```json
{
    "configurations": [
        {
            "name": "Pico W",
            "compilerPath": "C:/BitDogLab/Ferramentas_01_00/arm/bin/arm-none-eabi-gcc.exe",
            "compilerArgs": ["-mcpu=cortex-m0plus", "-mthumb"],
            "intelliSenseMode": "windows-gcc-arm",
            "cStandard": "c11",
            "compileCommands": [
                "${workspaceFolder}/build/compile_commands.json"
            ]
        }
    ],
    "version": 4
}
```

O caminho do compilador é do Arm. Os argumentos indicam Cortex-M0+ e instruções Thumb. A variável `${workspaceFolder}` representa a pasta `rgb_250` aberta nesta janela. A lista de comandos informa ao IntelliSense quais cabeçalhos e definições o compilador usou para o arquivo aberto.

> **Se houver sublinhados vermelhos**<br>
> Abra main.c, pressione Ctrl+Shift+P e use C/C++: Select IntelliSense Configuration. Selecione a base build/compile_commands.json deste projeto. Caso necessário, use C/C++: Reset IntelliSense Database e reabra o arquivo. Confira o terminal de compilação separadamente.

Passe o mouse sobre `gpio_put` e confira se o editor mostra os parâmetros. No perfil A, você pode fechar a sugestão **C/C++ Extension Pack**. Se faltar `stdint.h` ou `stdbool.h`, confira o compilador Arm e a base de comandos.


## 16 · Reunir as duas etapas em um comando

Atalho opcional. Depois de testar o procedimento manual, crie este arquivo ao lado de main.c.

**compilar.cmake   /   Automação local**

```cmake
cmake_minimum_required(VERSION 3.20)
set(F "C:/BitDogLab/Ferramentas_01_00")
set(src "${CMAKE_CURRENT_LIST_DIR}")
set(dest "${src}/build")

file(GLOB_RECURSE lista "${F}/picotool/picotoolConfig.cmake")
list(LENGTH lista total)
if(NOT total EQUAL 1)
    message(FATAL_ERROR "Confira a pasta picotool. Esperado um picotoolConfig.cmake.")
endif()
list(GET lista 0 arquivo)
get_filename_component(pt "${arquivo}" DIRECTORY)

execute_process(
    COMMAND "${CMAKE_COMMAND}" -S "${src}" -B "${dest}" -G Ninja
        "-DCMAKE_BUILD_TYPE=Release"
        "-DCMAKE_MAKE_PROGRAM:FILEPATH=${F}/ninja/ninja.exe"
        "-DPICO_SDK_PATH:PATH=${F}/pico-sdk"
        "-DPICO_TOOLCHAIN_PATH:PATH=${F}/arm"
        "-Dpicotool_DIR:PATH=${pt}"
    COMMAND_ERROR_IS_FATAL ANY
)
execute_process(
    COMMAND "${CMAKE_COMMAND}" --build "${dest}" --target rgb_250
    COMMAND_ERROR_IS_FATAL ANY
)
if(NOT EXISTS "${dest}/rgb_250.uf2")
    message(FATAL_ERROR "UF2 ausente. Confira o picotool.")
endif()
message(STATUS "UF2 pronto em ${dest}/rgb_250.uf2")
```

Aqui, `CMAKE_CURRENT_LIST_DIR` é a pasta do script. A pesquisa recursiva encontra o arquivo de configuração do picotool. A primeira chamada de `execute_process` gera as regras e a segunda solicita a construção do alvo. Uma falha interrompe a sequência.

`CMakeLists.txt` descreve o projeto. `compilar.cmake` automatiza os comandos que você já executou. A opção `-P` manda o CMake executar o script. Como usamos o caminho completo do programa, a configuração global do PATH pode permanecer como está.

**PowerShell   /   Dentro de rgb_250**

```powershell
$cm = 'C:\BitDogLab\Ferramentas_01_00\cmake\bin\cmake.exe'
& $cm -P .\compilar.cmake
```


## 17 · Fazer Ctrl+Shift+B compilar

Agora o VS Code pode executar o script a partir da pasta correta.

**.vscode/tasks.json**

```json
{
    "version": "2.0.0",
    "tasks": [
        {
            "label": "Configurar e compilar RGB",
            "type": "process",
            "command": "C:/BitDogLab/Ferramentas_01_00/cmake/bin/cmake.exe",
            "args": ["-P", "compilar.cmake"],
            "options": {
                "cwd": "${workspaceFolder}"
            },
            "problemMatcher": ["$gcc"],
            "group": {
                "kind": "build",
                "isDefault": true
            }
        }
    ]
}
```

| Campo | Como funciona |
| --- | --- |
| `label` e `type` | O nome aparece no menu de tarefas. O tipo process inicia o executável diretamente. |
| `command` e `args` | O executável é o CMake. A lista reproduz os argumentos -P e compilar.cmake. |
| `options.cwd` | O processo inicia na pasta que contém o script. |
| `problemMatcher` | Ajuda o editor a reconhecer diagnósticos do GCC. |
| `group` e `isDefault` | Definem a tarefa padrão para Ctrl+Shift+B. |

### Teste de autonomia

Salve tudo. Pressione **Ctrl+Shift+B**. Procure a mensagem “UF2 pronto”. Modifique `TEMPO_MS` de 250u para 500u. Compile novamente e grave o novo arquivo pelo procedimento da página 14. Cada cor deve ficar visível por meio segundo. Restaure 250u, compile e grave.

> **Por que não criar launch.json?**<br>
> O exercício usa a gravação por USB. A execução começa na Pico W após gravar. Uma sessão de depuração por SWD exige outra montagem e fica fora deste primeiro projeto.


## 18 · Preparar uma cópia limpa

O Import Project trabalha sobre uma pasta de projeto existente. Prepare essa pasta antes de importar.

### Opção 1 · Você já escreveu o programa no método A

Comece uma vez com uma pasta de destino vazia. O bloco copia apenas os três arquivos essenciais. Se o destino já tiver conteúdo, ele apenas lista os arquivos. Cole o bloco inteiro, mantendo `} else {` na mesma linha.

**PowerShell**

```powershell
$A = 'C:\BitDogLab\01_00\Independente\rgb_250'
$B = 'C:\BitDogLab\01_00\Extensao\rgb_250'
$arquivos = 'main.c','CMakeLists.txt','pico_sdk_import.cmake'
New-Item -ItemType Directory -Path $B -Force -ErrorAction Stop
if (Get-ChildItem -LiteralPath $B -Force -ErrorAction Stop) {
    Write-Warning 'Destino ocupado. Nenhum arquivo foi copiado.'
} else {
    foreach ($nome in $arquivos) {
        Copy-Item -LiteralPath "$A\$nome" -Destination $B -ErrorAction Stop
    }
}
Get-ChildItem -LiteralPath $B -Force
```

### Opção 2 · Você começa pelo método B em outro computador

Instale o VS Code como na página 4. Crie a pasta abaixo. Digite novamente o programa da página 9 e a receita da página 11. Obtenha [pico_sdk_import.cmake do SDK 2.1.1](https://github.com/raspberrypi/pico-sdk/blob/2.1.1/external/pico_sdk_import.cmake) em Download raw file ou use o arquivo de referência incluído no ZIP. Salve os três diretamente em `rgb_250`.

**PowerShell**

```powershell
$B = 'C:\BitDogLab\01_00\Extensao\rgb_250'
New-Item -ItemType Directory -Path $B -Force
```

Se preferir o exemplo pronto, extraia a pasta `01_00` do ZIP em `C:\BitDogLab` em um destino sem conflito. O projeto B já estará no lugar. O arquivo .gitignore da referência serve apenas ao Git.

> **O que deve ficar fora da pasta B**<br>
> Evite transportar build, .vscode, compilar.cmake e arquivos de configuração produzidos na máquina de outra pessoa. A extensão poderá preparar sua própria configuração. O método B pode usar as ferramentas administradas pela própria extensão.


## 19 · Configurar o segundo perfil do VS Code

Abra uma janela nova com o perfil B antes de selecionar Import Project.

**PowerShell**

```powershell
code --new-window --profile "BDL-0100-B"
```

Se a nova janela abrir uma pasta anterior, use **File → Close Folder**. Verifique o perfil ativo na engrenagem. Se o comando `code` estiver indisponível, use o menu de perfis da página 4.

### 1 · Instale a extensão correta

1. Pressione **Ctrl+Shift+X**. Pesquise pelo identificador abaixo. Instale **Raspberry Pi Pico**, publicada pela Raspberry Pi.
2. Confirme também a extensão **C/C++** da Microsoft. Se ela já aparecer como instalada no perfil B, prossiga.
3. Recarregue a janela se solicitado. Espere o fim das instalações. Abra o ícone da Raspberry Pi Pico na barra lateral ou procure os comandos na paleta **Ctrl+Shift+P**.

**Pesquisa no painel Extensions   /   Extensão oficial**

```text
@id:raspberry-pi.raspberry-pi-pico
```

**Pesquisa no painel Extensions   /   Linguagem C**

```text
@id:ms-vscode.cpptools
```

### 2 · Entenda as opções do painel

| Comando | Quando escolher |
| --- | --- |
| New C/C++ Project | Para pedir à extensão que gere os arquivos iniciais de um programa novo. |
| New Project From Example | Para criar uma cópia de um exemplo do SDK. |
| **Import Project** | Para aproveitar o programa em C e o CMakeLists.txt que acabamos de construir. |

> **Uma única aplicação**<br>
> O projeto declara um único executável com nome literal. A integração opcional com CMake Tools pode ficar desmarcada nesta aula. Em unidades com vários executáveis, ela ajuda a selecionar o alvo.


## 20 · Importar a pasta certa

A pasta correta contém o CMakeLists.txt do rgb_250 imediatamente dentro dela.

### 1 · Abra o assistente

No painel **Raspberry Pi Pico**, em **General**, escolha **Import Project**. No seletor de pasta ou no campo de localização do projeto, aponte para o caminho abaixo. Na bancada, selecionar apenas `Extensao` causou o erro `Could not import new project`. Entre em `rgb_250` e selecione essa pasta.

**Pasta que você vai importar**

```text
C:\BitDogLab\01_00\Extensao\rgb_250
```

### 2 · Confira as escolhas

| Se o campo aparecer | Escolha nesta aula |
| --- | --- |
| Project / Location | A pasta acima. O nome do projeto no CMake é rgb_250. |
| Board | Raspberry Pi Pico W, identificador pico_w, processador RP2040. |
| SDK version | 2.1.1 para repetir o ambiente do curso, se disponível. Selecione a versão compatível oferecida se a referência não estiver disponível e anote-a. |
| Toolchain | GCC Arm. Referência do curso 14_2_Rel1. Use a combinação compatível oferecida pela extensão. |
| Build type | Release para a comparação. |
| CMake Tools integration | Deixe desmarcada neste projeto de um único alvo. |

### 3 · Conclua a importação

Confirme em **Import** ou no botão de conclusão da sua versão. Aceite abrir a pasta importada. Se o VS Code perguntar sobre confiança, confirme somente se reconhece a pasta. Confira se o perfil B continua ativo. A primeira preparação pode baixar o SDK, o compilador, o CMake, o Ninja e o picotool.

> **O que mudou nesta importação**<br>
> A extensão gerou seis arquivos em `.vscode`. O `CMakeLists.txt` passou de 389 para 876 bytes. Preserve o bloco gerado no início. Ele indica como localizar as ferramentas da extensão. Confira `pico_w` na barra inferior ou no cache do CMake.


## 21 · Compilar e usar Run Project (USB)

Mantenha 250u nas duas cópias até concluir a primeira comparação da página 22.

### 1 · Compilar no perfil B

Com a pasta `Extensao\rgb_250` aberta, aguarde a configuração. Se necessário, use **Configure CMake** no painel Pico. A presença de `build.ninja` indica que há regras de compilação. Clique em **Compile Project** e, ao terminar, confira a saída no terminal.

**Terminal do VS Code   /   PowerShell**

```powershell
Set-Location 'C:\BitDogLab\01_00\Extensao\rgb_250'
Get-Item -LiteralPath '.\build\rgb_250.uf2' |
    Format-List -Property 'FullName','Length','LastWriteTime'
Select-String -Path .\build\CMakeCache.txt -Pattern '^PICO_BOARD:',
    '^PICO_SDK_PATH:', '^CMAKE_BUILD_TYPE:'
```

### 2 · Conferir e gravar a cópia B

1. Confirme `pico_w`, SDK 2.1.1 e `Release`. Compare os dois arquivos UF2 conforme a página 22. Volte aqui para gravar.
2. Conecte apenas a placa de teste. Segure **BOOTSEL**, pressione e solte **RESET** e solte **BOOTSEL**. Use **Run Project (USB)** no painel Pico. Aguarde a conclusão no terminal e observe vermelho, verde e azul.
3. Se a operação falhar, anote o erro e consulte a página 23. O picotool da página 14 também pode gravar o UF2 de B. Confira o caminho e registre qual método funcionou.

### 3 · Mudar o ritmo somente no projeto B

No **editor**, troque `250u` por `1000u` na definição de `TEMPO_MS` em `main.c` somente no projeto B. Salve e compile. Observe o LED antes de gravar. Repita a gravação USB e compare o ritmo com a previsão abaixo.

**Previsão em 3 segundos** · A 250 ms por cor, o LED completa 4 ciclos. A 1.000 ms por cor, completa 1 ciclo.

R indica vermelho, G verde e B azul. Em 3 s cabem quatro ciclos rápidos ou um lento. **Mantenha `1000u` em B** até fazer a contraprova da página 22.


## 22 · Os dois arquivos UF2 são iguais?

Bancada de 27/12/2026 · Pico W, SDK 2.1.1, Arm GNU 14.2.Rel1 e compilação Release.

| Item | A · Independente | B · Extensão Pico |
| --- | --- | --- |
| Ferramentas | `Ferramentas_01_00` | `.pico-sdk` do usuário |
| Configuração | CMake com caminhos explícitos | Import Project |
| Compilação | `cmake --build` | Compile Project |
| Gravação | `picotool load -v -x` | Run Project (USB) |
| UF2 com 250u | 13.312 bytes às 19:12:05 | 13.312 bytes às 19:46:04 |
| Execução | Vermelho → verde → azul | Vermelho → verde → azul |

### Repetir a comparação a cada compilação

**Terminal do VS Code   /   PowerShell 5.1**

```powershell
$A = 'C:\BitDogLab\01_00\Independente\rgb_250'
$B = 'C:\BitDogLab\01_00\Extensao\rgb_250'
$ufA = "$A\build\rgb_250.uf2"
$ufB = "$B\build\rgb_250.uf2"
Get-Item -LiteralPath $ufA,$ufB |
    Format-List -Property 'FullName','Length','LastWriteTime'
fc.exe /b $ufA $ufB
$LASTEXITCODE
```

> **Etapa 24 · Referência com 250u em A e B**<br>
> “FC: nenhuma diferença encontrada” e retorno `0`. Os horários diferem, mas os 13.312 bytes coincidem. Os 487 bytes acrescentados ao CMakeLists.txt de B configuram as ferramentas no PC.

### Etapa 27 · Contraprova com 1000u em B

Com B recompilado em `1000u`, o [fc.exe](https://learn.microsoft.com/pt-br/windows-server/administration/windows-commands/fc) retornou `1`. Os UF2 são diferentes. Esse valor não conta os bytes alterados. O código `2` indica erro na comparação.

### Etapa 28 · Restaurar a referência

Restaure `250u` no `main.c` de B, salve, compile e repita a comparação. Na bancada, o retorno foi `0`. Os arquivos coincidiram byte a byte. Após a gravação com **Run Project (USB)**, o professor confirmou que o LED voltou ao ritmo inicial.


## 23 · Localizar a etapa que falhou

Antes de alterar configurações, anote a primeira mensagem de erro e o diretório aberto.

| Sintoma | Primeira verificação |
| --- | --- |
| `cmake` não reconhecido | No A, use o caminho completo da página 13. Confira se cmake.exe está diretamente dentro de cmake\bin. |
| Falta CMakeLists.txt | Execute Get-Location e Get-ChildItem -Force. Abra rgb_250. Verifique se o Windows acrescentou outra extensão .txt. |
| PICO_SDK_PATH ausente | No A, repita a configuração da página 12. No B, confira a instalação do SDK no perfil ativo. Verifique se a raiz indicada contém pico_sdk_init.cmake. |
| Ninja ou compilador ausente | Confira os seis testes da página 7. A pasta arm contém bin. O caminho passado como PICO_TOOLCHAIN_PATH termina em arm. |
| ELF existe e UF2 falta | Confira pico_add_extra_outputs, o primeiro erro da construção e os arquivos do picotool. Não copie um UF2 antigo. |
| Linhas vermelhas com build bem-sucedido | Confira compile_commands.json e o compilador Arm. No perfil B, conserve a integração gerada pela extensão. |
| Import Project não abre | Confirme o perfil B e a ativação da extensão. Se houver atividade de instalação, aguarde. Tente a paleta, Developer: Reload Window e View → Output. Registre a mensagem do canal Pico. |
| RPI-RP2 não aparece | Execute `picotool info -d` como na página 14. Se a consulta funcionar, prossiga. Se falhar, confira BOOTSEL, cabo e porta USB. Não formate nenhuma unidade. |
| Run Project (USB) falha | Confira a compilação em Extensao e o modo BOOTSEL. Leia a primeira mensagem de erro. Uma gravação manual não confirma que o botão da extensão funcionou. |

### Como preservar uma compilação anterior

Feche as tarefas ativas. Em **rgb_250**, se houver cache de outra placa ou de outro local, guarde a pasta gerada com um nome livre. Depois repita a configuração e a compilação. A operação abaixo só renomeia a pasta build do projeto aberto.

**PowerShell**

```powershell
$nome = 'build-anterior-' + (Get-Date -Format 'yyyyMMdd-HHmmss')
Rename-Item -LiteralPath '.\build' -NewName $nome
```


## 24 · Conferência individual e entrega

Antes de avançar ao 01.01, demonstre que consegue repetir a experiência sem copiar a pasta build.

### Registro da bancada

| Conferência | Método A | Método B |
| --- | --- | --- |
| Perfil do VS Code | ________________ | ________________ |
| Versão do SDK | ________________ | ________________ |
| Compilador Arm | ________________ | ________________ |
| Tamanho do UF2 em bytes | ________________ | ________________ |
| Forma de gravação usada | ________________ | ________________ |
| Sequência observada | ________________ | ________________ |
| Retorno a 250 ms por cor | ☐ Sim    ☐ Rever | ☐ Sim    ☐ Rever |

Retorno de `fc.exe /b` com B em 250 ms ____, em 1 s ____ e após restaurar 250 ms ____.

Após a última gravação, o que mudou no LED? __________________________________

### Explique com suas palavras

1. Por que a ordem de include e project importa no CMakeLists.txt?
2. O que muda ao salvar main.c e o que muda somente depois de gravar?
3. Em qual linha o vermelho continua ligado durante a espera?
4. Por que o ciclo completo dura 750 ms se a constante vale 250 ms?
5. Que arquivo você levaria a outro computador para programar uma placa sem recompilar? E quais arquivos levaria para editar o projeto?

### Desafio de bancada

Troque a ordem para azul, vermelho e verde. Escolha uma única constante para um ciclo completo de 1,5 s. Faça a previsão, compile, grave e observe. Depois, recoloque o programa original. O gabarito está na página 26.

> **O que levar para o GitHub**<br>
> Guarde main.c, CMakeLists.txt, o importador com a licença, as instruções e os arquivos didáticos pertinentes. As tarefas de A pressupõem os caminhos da aula. Exclua build e dados específicos do computador. Na cópia de importação, mantenha a pasta limpa para os alunos repetirem o assistente.


## 25 · Se as ferramentas já estão instaladas

Atalho para a bancada do curso. Use apenas se quiser reaproveitar a instalação da extensão.

O método A foi explicado com ferramentas próprias. Se já existir uma pasta `.pico-sdk` no seu perfil, o terminal também poderá usar os executáveis de lá. Este apêndice depende dessa instalação. Use a mesma base de três arquivos do método A.

### Localize as ferramentas da instalação anterior

**PowerShell**

```powershell
$base = "$env:USERPROFILE\.pico-sdk"
$cm = "$base\cmake\v3.31.5\bin\cmake.exe"
$sdk = "$base\sdk\2.1.1"
$arm = "$base\toolchain\14_2_Rel1"
Test-Path $cm
Test-Path "$sdk\pico_sdk_init.cmake"
Test-Path "$arm\bin\arm-none-eabi-gcc.exe"
Get-ChildItem "$base\ninja" -Recurse -Filter ninja.exe
Get-ChildItem "$base\picotool" -Recurse -Filter picotoolConfig.cmake
```

Se os três testes forem verdadeiros, copie para as duas variáveis seguintes os caminhos reais listados. Em `$ninja` use o arquivo ninja.exe. Em `$ptDir` use a pasta que contém picotoolConfig.cmake do 2.1.1. O comando usa uma saída exclusiva chamada build-local.

**PowerShell   /   Continue no mesmo terminal**

```powershell
Set-Location 'C:\BitDogLab\01_00\Independente\rgb_250'
$ninja = Read-Host 'Caminho completo de ninja.exe, sem aspas'
$ptDir = Read-Host 'Pasta de picotoolConfig.cmake, sem aspas'
$opcoes = @(
  '-S', '.', '-B', 'build-local', '-G', 'Ninja'
  '-DCMAKE_BUILD_TYPE=Release'
  "-DCMAKE_MAKE_PROGRAM:FILEPATH=$ninja"
  "-DPICO_SDK_PATH:PATH=$sdk"
  "-DPICO_TOOLCHAIN_PATH:PATH=$arm"
  "-Dpicotool_DIR:PATH=$ptDir"
)
& $cm @opcoes
if ($LASTEXITCODE -eq 0) { & $cm --build build-local --target rgb_250 }
```

> **Saída separada**<br>
> Confira build-local/rgb_250.uf2. O atalho Ctrl+Shift+B da página 17 continua apontando para as ferramentas manuais de A. Se adotar o apêndice, compile por estes comandos e selecione build-local/compile_commands.json no editor.


## 26 · Gabarito e referências

A resposta mais importante é saber onde procurar quando algo não funciona.

### Respostas à atividade

1. O importador prepara a escolha do compilador de destino antes que project habilite as linguagens.
2. Salvar altera o texto no PC. Compilar atualiza os arquivos de saída. Gravar substitui a aplicação da placa.
3. A saída foi ligada por gpio_put. Enquanto o fluxo aguarda em sleep_ms, ela conserva o nível alto. A chamada seguinte a gpio_put apaga a cor.
4. Há três esperas por volta. Três vezes 250 ms dão 750 ms nominais.
5. Para gravar com o picotool em outro computador, leve o UF2 e confira se a ferramenta está instalada. Para editar e recompilar, leve os fontes, CMakeLists.txt e o importador, com as instruções de instalação e configuração.

**Desafio.** Use TEMPO_MS igual a 500u e chame mostrar_cor na ordem LED_AZUL, LED_VERMELHO e LED_VERDE. Três esperas de 500 ms formam um ciclo nominal de 1,5 s.

### Documentação para aprofundamento

[VS Code no Windows](https://code.visualstudio.com/docs/setup/windows)  ·  [Perfis](https://code.visualstudio.com/docs/configure/profiles)  ·  [Tarefas](https://code.visualstudio.com/docs/debugtest/tasks)  ·  [IntelliSense em C/C++](https://code.visualstudio.com/docs/cpp/customize-cpp-settings)  ·  [CMake pela linha de comando](https://cmake.org/cmake/help/v3.31/manual/cmake.1.html)

[Pico SDK e CMake](https://github.com/raspberrypi/pico-sdk)  ·  [Primeiro UF2 e BOOTSEL](https://www.raspberrypi.com/documentation/microcontrollers/c_sdk.html)  ·  [GPIO](https://www.raspberrypi.com/documentation/pico-sdk/hardware.html)  ·  [Temporização](https://www.raspberrypi.com/documentation/pico-sdk/high_level.html)  ·  [picotool](https://github.com/raspberrypi/picotool)

[Extensão oficial Raspberry Pi Pico](https://marketplace.visualstudio.com/items?itemName=raspberry-pi.raspberry-pi-pico)  ·  [Integração com o VS Code](https://github.com/raspberrypi/pico-vscode)  ·  [C/C++ da Microsoft](https://marketplace.visualstudio.com/items?itemName=ms-vscode.cpptools)

A pinagem e os parâmetros do ambiente seguem o mapa BitDogLab V5.3.1 e o guia do Windows já usados no Módulo 00. Os nomes de menus e as versões disponíveis podem variar.

> **O que foi conferido nesta edição**<br>
> Com o SDK 2.1.1, o professor confirmou a execução pelos dois métodos. A comparação no PC resultou em **0 → 1 → 0**. A gravação final restaurou o ritmo original do LED. Os 250 ms por cor e 750 ms por ciclo são valores nominais. O próximo ensaio começa na página 27.


## 27 · Preparar a cópia para o SDK 2.3.1

Os projetos A e B continuam com o SDK 2.1.1. Para testar a nova versão, crie uma terceira pasta.

| Cópia | Pasta em C:\BitDogLab\01_00 | Uso |
| --- | --- | --- |
| A | `Independente\rgb_250` | Origem dos três arquivos. |
| B | `Extensao\rgb_250` | Referência da extensão com 2.1.1. |
| C | `Migracao_2_3_1\rgb_250` | Destino para importar com 2.3.1. |

### Por que copiar A e comparar com B?

A contém o CMakeLists.txt que você escreveu. B já recebeu o bloco da extensão para o SDK 2.1.1. Ao importar C, o assistente pode gerar a configuração para a versão escolhida. B e C usarão o mesmo método de compilação.

### Copiar somente os arquivos de entrada

No terminal do VS Code, cole o bloco inteiro. Os caminhos completos permitem usar a janela atual. O comando de cópia só é executado quando a pasta C está vazia.

**Terminal do VS Code   /   Windows PowerShell 5.1**

```powershell
$A = 'C:\BitDogLab\01_00\Independente\rgb_250'
$C = 'C:\BitDogLab\01_00\Migracao_2_3_1\rgb_250'
$fontes = "$A\main.c", "$A\CMakeLists.txt", "$A\pico_sdk_import.cmake"

New-Item -ItemType Directory -Path $C -Force -ErrorAction Stop |
    Out-Null
if (Get-ChildItem -LiteralPath $C -Force -ErrorAction Stop) {
    Write-Warning 'Destino ocupado. Nenhum arquivo foi copiado.'
} else {
    Get-Item -LiteralPath $fontes -ErrorAction Stop | Out-Null
    Copy-Item -LiteralPath $fontes -Destination $C -ErrorAction Stop
}
Get-ChildItem -LiteralPath $C -Force | Select-Object -Property 'Name','Length'
```

> **Antes de importar**<br>
> Confira se há apenas main.c, CMakeLists.txt e pico_sdk_import.cmake. Se a pasta já estava ocupada, examine o conteúdo antes de seguir. Preserve os arquivos já existentes.

As [notas do SDK 2.3.1](https://github.com/raspberrypi/pico-sdk/releases/tag/2.3.1) recomendam recriar a pasta de compilação ao mudar de versão. Deixe a extensão gerar `build` e `.vscode` dentro de C.


## 28 · O que mudou na importação?

Bancada de 27/12/2026 · A cópia B ficou com o SDK 2.1.1. A extensão configurou a cópia C com o SDK 2.3.1.

### 30.1 · Importar a terceira cópia

1. Abra uma janela vazia no perfil BDL-0100-B. Em **Raspberry Pi Pico → Import Project → Change**, selecione `C:\BitDogLab\01_00\Migracao_2_3_1\rgb_250`.
2. Selecione **v2.3.1** e mantenha a integração com CMake Tools desmarcada, como em B. Clique em **Import**. Aguarde a configuração antes de conferir o cache.

### 30.2 · Conferir a configuração antes de compilar

**Terminal da cópia C   /   PowerShell 5.1**

```powershell
$B = 'C:\BitDogLab\01_00\Extensao\rgb_250'
$C = 'C:\BitDogLab\01_00\Migracao_2_3_1\rgb_250'
Get-Content -LiteralPath "$C\CMakeLists.txt"
$campos = '^(PICO_BOARD|PICO_SDK_PATH|PICO_TOOLCHAIN_PATH|picotool_DIR|'
$campos += 'CMAKE_BUILD_TYPE|CMAKE_C_COMPILER|CMAKE_MAKE_PROGRAM):'
Select-String -LiteralPath "$C\build\CMakeCache.txt" -Pattern $campos
fc.exe /b "$B\main.c" "$C\main.c"
$LASTEXITCODE
```

| Item | B · Referência | C · Migração |
| --- | --- | --- |
| Pico SDK no cache | 2.1.1 | 2.3.1 |
| Toolchain Arm no cache | `14_2_Rel1` | `15_2_Rel1` |
| picotool declarado | 2.1.1 | 2.3.1 |
| Ninja · pasta abreviada | `V112~1.1` | `V113~1.2` |
| Placa e modo | pico_w · Release | pico_w · Release |
| main.c | 635 bytes | 635 bytes · retorno 0 |

O comparador confirmou que os dois arquivos `main.c` são idênticos. Já os dois `CMakeLists.txt` têm 876 bytes cada e contêm versões diferentes. O tamanho, sozinho, não determina o conteúdo.

> **O que o cache permite afirmar**<br>
> O SDK e a distribuição Arm mudaram juntos. O campo `picotoolVersion` vem do CMakeLists.txt. A consulta ao cache não exibiu `picotool_DIR`. As versões exatas do Ninja devem ser lidas nos executáveis.


## 29 · A migração na bancada

O professor testou o projeto C com o SDK 2.3.1 e confirmou o funcionamento do LED RGB na BitDogLab.

### 30.3 · Comparar os arquivos UF2 de B e C

Para gerar o UF2 de C, use **Compile Project** em `Migracao_2_3_1\rgb_250`. Se já tem os arquivos, basta executar o bloco. A placa pode ficar desconectada.

**Terminal do VS Code   /   Windows PowerShell 5.1**

```powershell
$raiz = 'C:\BitDogLab\01_00'
$ufB = "$raiz\Extensao\rgb_250\build\rgb_250.uf2"
$ufC = "$raiz\Migracao_2_3_1\rgb_250\build\rgb_250.uf2"

if ((Test-Path $ufB -PathType Leaf) -and (Test-Path $ufC -PathType Leaf)) {
    $bytesB = (Get-Item -LiteralPath $ufB).Length
    $bytesC = (Get-Item -LiteralPath $ufC).Length
    fc.exe /b $ufB $ufC | Out-Null
    "B = $bytesB bytes | C = $bytesC bytes | FC = $LASTEXITCODE"
} else {
    Write-Warning 'Confira os caminhos dos dois arquivos UF2.'
}
```

**Saída da bancada** · `B = 13312 bytes | C = 13312 bytes | FC = 1`

`0` indica UF2 idênticos e `1` indica diferença. Para investigar o erro `2`, repita `fc.exe /b $ufB $ufC`. A comparação abrange dois ambientes, pois o SDK e o compilador mudaram juntos.

### 30.4 · Verificar o LED na BitDogLab

Para repetir a prática, entre em BOOTSEL como na página 14 e use **Run Project (USB)** em C. Observe o ciclo vermelho, verde, azul e o retorno ao vermelho.

| Registro da bancada | B · SDK 2.1.1 | C · SDK 2.3.1 |
| --- | --- | --- |
| Distribuição Arm | `14_2_Rel1` | `15_2_Rel1` |
| Teste do LED | Funcionou | Funcionou |
| Tamanho do UF2 | 13.312 bytes | 13.312 bytes |

> **Conclusão da prática**<br>
> O LED funcionou com os dois SDKs. Entre B e C, o `main.c` foi idêntico (`FC = 0`). Os UF2 têm o mesmo tamanho e conteúdos diferentes (`FC = 1`). A sequência `0 → 1 → 0` pertence ao ensaio A × B com o SDK 2.1.1.

O programa prevê 250 ms por cor e 750 ms por ciclo. Para medir esses tempos, use a largura positiva e o período de GP13, respectivamente.
