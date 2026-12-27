# BitDogLab · Módulo I · Unidade 00

## Do projeto vazio ao LED RGB

[Início da unidade](README.md) · [Caderno em Markdown](Unidade_01_00.md) · [PDF](M01_U00_RGB_250.pdf) · [Caderno interativo](M01_U00_RGB_250.html)

As páginas numeradas acompanham o caderno. As etapas registram as ações realizadas no laboratório. Os números podem ser diferentes. Por exemplo, a Etapa 12 deste guia corresponde à página 11 do caderno.

O objetivo é dominar o caminho completo entre a pasta vazia e o programa na Pico W. O programa liga uma cor por vez, com **250 ms de espera bloqueante** entre as trocas. Ao apagar o azul, a próxima volta do laço acende o vermelho.

A aula foi preparada para Windows x64, PowerShell, VS Code e a BitDogLab V5.3.1 com uma Pico W (RP2040). Utiliza o LED RGB central da BitDogLab. Uma Pico W avulsa não possui esse LED tricolor.

> **Para a Etapa 12**, veja [onde escrever o CMakeLists.txt](#etapa-12-no-editor-do-vs-code). A seção explica o erro com `VERSION` no PowerShell e a recomendação de instalar CMake Tools.

> **Para gravar pela USB**, siga a [Etapa 17 com o picotool](#etapa-17-no-powershell-com-picotool). Na bancada, o método independente funcionou mesmo sem a unidade `RPI-RP2` na listagem do Windows.

> **Para quem usa Import Project**, consulte [as Etapas 18 a 22](#etapas-18-a-22-com-a-extensão-pico) e [a compilação da cópia importada](#etapa-23-para-compilar-o-projeto-importado). Há um exemplo real de como identificar a pasta correta.

> **Resultado da bancada** · **0 → 1 → 0**. Os UF2 começaram idênticos. Ao alterar apenas B para `1000u` e recompilar, o comparador detectou diferenças. Ao restaurar `250u` e recompilar B, os arquivos voltaram a ser idênticos. Após a última gravação, o LED retomou o ritmo original. Veja [como comparar e gravar](#etapas-24-e-25-na-bancada), [como alterar o ritmo](#etapa-26-para-distinguir-as-gravações) e [como fazer a contraprova](#etapas-27-e-28-para-comparar-e-restaurar).

> **Migração validada na placa** · O LED RGB funcionou com o SDK 2.3.1. O `main.c` permaneceu idêntico. Os dois arquivos UF2 têm 13.312 bytes cada e a comparação binária retornou `1`. Veja a [preparação da cópia C](#etapa-29-para-preparar-a-migração) e [comparação entre os SDKs 2.1.1 e 2.3.1](#etapa-30-para-comparar-as-versões-do-sdk).

### Antes de abrir o projeto

1. Extraia o ZIP de referência em um local separado, por exemplo em Downloads. Abra o [caderno interativo](M01_U00_RGB_250.html) no navegador ou o [PDF de 29 páginas](M01_U00_RGB_250.pdf). Você também pode [ler a unidade em Markdown](Unidade_01_00.md).
2. Na primeira passagem, siga a seção abaixo para preparar a raiz do curso. Na página 5, comece com a pasta do projeto vazia. Escreva os arquivos conforme as páginas 8 a 11 e use o conteúdo pronto deste pacote para conferir o que digitou.
3. Conclua o método A até a gravação. As páginas 16 e 17 ensinam o atalho opcional de compilação. Só depois, na página 18, prepare uma segunda pasta limpa e importe **essa segunda pasta**.
4. Para usar diretamente a solução de referência, copie a pasta `01_00` para `C:\BitDogLab` somente se o destino estiver livre. Preserve as pastas de outros módulos. Instale as ferramentas da rota escolhida. Nenhuma compilação prévia está no pacote.

### Preparar a pasta do curso no PowerShell

Depois de instalar o VS Code conforme a página 4, abra **Windows PowerShell** pelo menu Iniciar. Estes dois blocos são alternativas para a mesma etapa. **Escolha apenas um.** Uma única janela basta. Copie os comandos sem o texto do prompt, como `PS C:\BitDogLab>`.

| Situação no computador | Por onde começar |
| --- | --- |
| Ainda não existe a pasta `C:\BitDogLab`. | Janela 1. Crie a pasta do curso. |
| A pasta `C:\BitDogLab` já existe, mesmo que esteja vazia. | Janela 2. Entre nela e confira o conteúdo. |

Em caso de dúvida, execute `Test-Path -LiteralPath 'C:\BitDogLab' -PathType Container`. Se aparecer `True`, siga a janela 2. Se aparecer `False`, confira a grafia e siga a janela 1. Se houver erro de acesso, resolva a permissão da pasta antes de continuar.

#### Janela 1 · Criar a pasta pela primeira vez

```powershell
code --version
New-Item -ItemType Directory -Path 'C:\BitDogLab' -Force
Set-Location -LiteralPath 'C:\BitDogLab'
Get-Location
```

| Comando | O que faz e como conferir |
| --- | --- |
| `code --version` | Verifica se o terminal encontra o VS Code. As três linhas mostram a versão, o identificador da compilação e a arquitetura do editor. |
| `New-Item -ItemType Directory -Path 'C:\BitDogLab' -Force` | Cria a pasta `BitDogLab` na raiz da unidade C. `-ItemType Directory` pede uma pasta e `-Path` indica onde criá-la. O PowerShell mostra a pasta criada e continua no diretório anterior. |
| `Set-Location -LiteralPath 'C:\BitDogLab'` | Entra na pasta. `-LiteralPath` usa o caminho exatamente como foi escrito. Observe a mudança do prompt para `PS C:\BitDogLab>`. |
| `Get-Location` | Mostra a pasta de trabalho atual. Confira se aparece `C:\BitDogLab` abaixo de `Path`. |

> **E se eu repetir a criação por engano?** Nesse comando com `-ItemType Directory`, se a pasta já existe, `-Force` devolve a pasta existente e preserva seu conteúdo. Com `-ItemType File`, a opção pode sobrescrever um arquivo. Veja os [exemplos 8 e 9 da Microsoft](https://learn.microsoft.com/pt-br/powershell/module/microsoft.powershell.management/new-item?view=powershell-5.1).

#### Janela 2 · Usar a pasta que já contém os projetos

Quem já trabalhou no Módulo 00 pode começar aqui. Os comandos consultam o editor e as pastas. A única mudança é o diretório de trabalho da sessão.

```powershell
code --version
Set-Location -LiteralPath 'C:\BitDogLab'
Get-Location
Get-ChildItem -Directory
```

| Comando | O que observar |
| --- | --- |
| `code --version` | Na bancada, o VS Code mostrou `1.151.1`, uma linha longa de identificação e `x64`. A versão pode variar. Esse teste confirma o acesso ao editor. A compilação será verificada mais adiante. |
| `Set-Location -LiteralPath 'C:\BitDogLab'` | O prompt muda para `PS C:\BitDogLab>`. É normal a linha terminar sem outra mensagem. |
| `Get-Location` | Confirma o caminho antes de examinar a lista de projetos. |
| `Get-ChildItem -Directory` | Lista as subpastas visíveis do nível atual. Leia a coluna `Name`. Se a pasta estiver vazia, o prompt reaparece sem uma lista. |

**Como interpretar o resultado da bancada**

No Windows PowerShell 5.1, a coluna `Name` mostrou, entre outras pastas, `.vscode`, `BitDogLab_00`, `BitDogLab_01`, `Independentes_01_01` e `Pico_01_02`. Esses nomes são exemplos do curso. Cada aluno verá as pastas que tiver na sua máquina.

A pasta `BitDogLab_00` pertence ao Módulo 00. Já `01_00` identifica a **Unidade 00 do Módulo I**. Na listagem da bancada, `01_00` ainda não aparecia. Mantenha as pastas anteriores e a `.vscode` da raiz como estão.

#### Depois de executar o bloco escolhido

Quando `Get-Location` indicar `C:\BitDogLab`, a preparação da raiz terminou. **Pule o outro bloco.** Se `code` não for reconhecido, reabra o PowerShell após instalar o VS Code e confira a opção **Add to PATH** do instalador.

Continue na página 5 para criar `C:\BitDogLab\01_00\Independente\rgb_250` e `C:\BitDogLab\Ferramentas_01_00`. Abra no VS Code somente a pasta `rgb_250`. A configuração local do método A ficará em `rgb_250\.vscode`. Se a pasta de destino já contiver outro trabalho, preserve-o antes de iniciar o exercício.

A partir da página 18, o método B usa `C:\BitDogLab\01_00\Extensao\rgb_250`. A escolha entre as janelas 1 e 2 depende apenas da existência da pasta do curso. Os dois métodos de compilação serão praticados em sequência.

### Onde fica cada parte

Os tamanhos dos fontes registrados na aula são os da bancada Windows. O Git pode usar fins de linha LF ou CRLF. Arquivos com o mesmo texto podem ter tamanhos diferentes. Para uma comparação binária, mantenha o mesmo formato nas cópias.

| Caminho de trabalho no Windows | Uso |
| --- | --- |
| `C:\BitDogLab` | Raiz do curso. |
| `C:\BitDogLab\Ferramentas_01_00` | Instalações manuais para o método A. O SDK e os executáveis são obtidos nas páginas 6 e 7. |
| `C:\BitDogLab\01_00\Independente\rgb_250` | Pasta aberta no perfil BDL-0100-A. A compilação funciona também no PowerShell externo. |
| `C:\BitDogLab\01_00\Extensao\rgb_250` | Pasta escolhida em Import Project no perfil BDL-0100-B. A extensão configura as próprias ferramentas. |
| `C:\BitDogLab\01_00\Migracao_2_3_1\rgb_250` | Terceira cópia criada na Etapa 29 para estudar o SDK 2.3.1. |
| `build` dentro de cada projeto | Diretório de saída gerado pelo CMake. A pasta fica no computador que compilou. |

### Roteiro de uma aula

| Páginas | Ação | Evidência |
| --- | --- | --- |
| 1 a 3 | Prever o que acontecerá no LED. | Identificação das GPIOs e do período completo. |
| 4 a 8 | Criar o ambiente A e obter o SDK. | Pasta com os três arquivos essenciais. |
| 9 a 11 | Escrever [main.c](Independente/rgb_250/main.c) e [CMakeLists.txt](Independente/rgb_250/CMakeLists.txt). | O aluno explica cada instrução e a ordem das cores. |
| 12 a 14 | Configurar, compilar e gravar pelo picotool no método A. | UF2 do projeto A e sequência na placa. |
| 15 a 17 | Configurar IntelliSense e o atalho Ctrl+Shift+B. | O editor lê a base de compilação e a tarefa gera um novo programa. |
| 18 a 21 | Importar [o projeto B](Extensao/rgb_250) e testar a gravação por USB. | A mudança de duração no B aparece na placa sem editar o A. |
| 22 a 26 | Comparar os projetos e responder à atividade. | Registro de bancada e conferência do gabarito. |
| 27 e 28 | Importar uma terceira cópia com 2.3.1. | Código-fonte idêntico em B e C, versões de SDK e de ferramentas comparadas. |
| 29 | Comparar os firmwares e executar C na BitDogLab. | Funcionamento confirmado com o SDK 2.3.1. B e C geraram UF2 de 13.312 bytes, com conteúdos diferentes (`FC = 1`). |

### Etapa 12 no editor do VS Code

**Antes de colar qualquer bloco, confira onde está o cursor.** O editor e o terminal ficam na mesma janela do VS Code e têm funções diferentes.

| Onde está o cursor? | O que fazer ali? |
| --- | --- |
| Na aba `CMakeLists.txt`, ao lado dos números de linha | Escrever as instruções que o CMake vai ler, como `project(rgb_250 C CXX ASM)`. |
| Na aba `main.c`, ao lado dos números de linha | Escrever o programa em C que controlará o LED RGB. |
| No painel **Terminal**, depois de `PS C:\BitDogLab\01_00\Independente\rgb_250>` | Executar comandos do PowerShell para consultar arquivos e, mais adiante, iniciar a configuração e a compilação. |

#### Por que apareceu “O termo 'VERSION' não é reconhecido”?

Ao receber `cmake_minimum_required(VERSION 3.20)` no terminal, o PowerShell tentou interpretar `VERSION` como um comando. A mesma causa explica os erros com `PICO_BOARD` e `rgb_250` e a mensagem “Uma expressão era esperada após '('” em `pico_sdk_init()`. O CMake ainda não chegou a ler o projeto.

A sugestão do PowerShell para executar `.\pico_sdk_import.cmake` não se aplica aqui. Mantenha o arquivo no diretório do projeto. Ao configurar o projeto, o CMake o carregará pela linha `include(pico_sdk_import.cmake)`. Para corrigir esses erros, basta escrever as instruções no arquivo certo. As instalações anteriores podem ser mantidas.

#### E se o VS Code recomendar “CMake Tools”?

No perfil **BDL-0100-A**, clique no **X** no canto da notificação. Se a extensão já estiver instalada, você pode continuar pelo terminal sem desinstalá-la.

- **CMake** é o programa que lê `CMakeLists.txt` e gera as instruções de construção. Neste percurso usamos `C:\BitDogLab\Ferramentas_01_00\cmake\bin\cmake.exe`.
- **CMake Tools** é uma extensão opcional da Microsoft que acrescenta comandos de configuração e compilação ao VS Code. A prática usa o PowerShell para que o aluno acompanhe esses comandos.
- **Plain Text** na barra inferior é o modo de edição de texto simples. Você pode salvar o arquivo nesse modo. Preserve o nome exato `CMakeLists.txt`.

Para saber mais, consulte a [documentação da extensão CMake Tools](https://marketplace.visualstudio.com/items?itemName=ms-vscode.cmake-tools) e o [manual do CMake 3.31](https://cmake.org/cmake/help/v3.31/manual/cmake.1.html).

#### 1. No editor do VS Code · Salvar o arquivo

1. Abra a pasta `C:\BitDogLab\01_00\Independente\rgb_250` no VS Code. Se ela já estiver aberta, continue nela.
2. Pressione **Ctrl+Shift+E** e clique em **CMakeLists.txt** no Explorador. Outra opção é **Ctrl+P**, digitar `CMakeLists.txt` e pressionar **Enter**.
3. Confira o nome na aba. Clique na primeira linha da área de edição. Se o arquivo estiver vazio, escreva o bloco abaixo uma única vez. Se já houver conteúdo, compare as linhas antes de editar.
4. Salve com **Ctrl+S**. A página 11 do caderno explica as instruções desse arquivo.

**Conteúdo completo da aba `CMakeLists.txt`**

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

#### 2. No terminal PowerShell · Conferir o que ficou salvo

Com o terminal na pasta `rgb_250`, execute somente a linha abaixo.

```powershell
Get-Content -LiteralPath .\CMakeLists.txt
```

O PowerShell deve mostrar as 11 instruções do arquivo, começando por `cmake_minimum_required(VERSION 3.20)` e terminando em `pico_add_extra_outputs(rgb_250)`. O comando `Get-Content` apenas exibe o texto salvo.

- **Voltou ao prompt sem mostrar texto?** Confira se a aba foi salva com **Ctrl+S** e se você editou a cópia da pasta `Independente\rgb_250`.
- **O arquivo não foi encontrado?** Execute `Get-Location` para conferir a pasta atual e `Get-ChildItem -File` para verificar o nome. Observe se o arquivo ficou com a extensão duplicada, como `CMakeLists.txt.txt`.

Na sequência da prática de bancada, abra a aba `main.c` para a Etapa 13. Se você já escreveu o programa conforme a página 9 do caderno, confira o conteúdo antes de seguir para a configuração da página 12.

### Etapas 14 a 16 no projeto independente

No editor, use **Ctrl+S** para salvar `main.c` e `CMakeLists.txt`. Para a primeira configuração, siga a página 12 do caderno. O CMake lê as instruções do projeto e prepara a pasta `build`. O bloco a seguir serve para a primeira compilação e para as próximas, desde que a configuração tenha terminado com sucesso.

**Terminal do VS Code · Windows PowerShell 5.1**

```powershell
Set-Location -LiteralPath 'C:\BitDogLab\01_00\Independente\rgb_250'
$cm = 'C:\BitDogLab\Ferramentas_01_00\cmake\bin\cmake.exe'
& $cm --build .\build --target rgb_250
if ($LASTEXITCODE -eq 0) {
    Get-Item -LiteralPath '.\build\rgb_250.uf2'
} else {
    Write-Warning 'A compilacao falhou. Nao grave um UF2 anterior.'
}
```

O operador `&` inicia o programa cujo caminho está na variável `$cm`. A opção `--build` usa as regras já preparadas em `build` e `--target rgb_250` identifica o projeto a construir. Se a compilação falhar, o UF2 de uma tentativa anterior pode continuar na pasta. Leia a primeira mensagem de erro antes de gravar.

**Editor do VS Code · Conferir o IntelliSense**

Na página 15, use os arquivos de configuração da pasta `.vscode` do projeto independente. No perfil **BDL-0100-A**, basta a extensão **C/C++** da Microsoft. Se o editor sugerir **C/C++ Extension Pack**, feche a sugestão pelo **X**. A configuração **Pico W** na barra inferior identifica o perfil de interpretação do código. Ao passar o mouse sobre `gpio_put`, confira se aparecem os parâmetros `gpio` e `value`. Isso confirma que o editor localizou a declaração da função. A comunicação com a placa será testada a seguir.

### Etapa 17 no PowerShell com picotool

**Por que posso gravar mesmo sem ver a unidade RPI-RP2?** O comando `Get-Volume` lista volumes que o Windows reconhece. O `picotool` se comunica diretamente com a interface USB de gravação da Pico W. Na bancada, a unidade ficou ausente da listagem e a gravação funcionou. Para este método, use `info -d` para conferir a comunicação.

#### 1. Entrar em BOOTSEL

Conecte apenas uma Pico à USB para identificar claramente a placa de destino. Use um cabo de dados.

- **Com a BitDogLab conectada**, segure **BOOTSEL** na Pico W. Pressione e solte **RESET** na BitDogLab. Solte **BOOTSEL** por último.
- **Com a placa desligada**, segure **BOOTSEL** enquanto conecta a USB. Depois solte o botão.

#### 2. Consultar sem gravar

**Terminal do VS Code · PowerShell**

```powershell
Set-Location -LiteralPath 'C:\BitDogLab\01_00\Independente\rgb_250'
$picotool = 'C:\BitDogLab\Ferramentas_01_00\picotool\picotool.exe'
Get-Item -LiteralPath '.\build\rgb_250.uf2'
& $picotool info -d
$LASTEXITCODE
```

Confira o UF2 recém-compilado, as informações da placa e o retorno `0` de `info -d`. Se trocar de terminal, defina a variável `$picotool` novamente. Se o comando falhar, confira BOOTSEL, o cabo de dados e a porta USB. Anote a mensagem exata. Nunca formate outra unidade para tentar fazer a placa aparecer.

#### 3. Gravar, verificar e executar

Este passo **substitui o programa da placa**. Execute no mesmo terminal, depois de conferir os resultados do passo anterior.

```powershell
& $picotool load -v -x .\build\rgb_250.uf2
$LASTEXITCODE
```

| Parte do comando | Efeito |
| --- | --- |
| `& $picotool` | Executa o programa da pasta de ferramentas da Unidade 00, mesmo fora do PATH. |
| `load` | Transfere o firmware para a memória flash da Pico W. |
| `-v` | Verifica os dados gravados. |
| `-x` | Reinicia a placa para executar o programa. |
| `.\build\rgb_250.uf2` | Indica qual firmware será usado. Confira a pasta para distinguir os métodos A e B. |
| `$LASTEXITCODE` | Mostra o código de saída do último programa executado. O valor 0 indica sucesso do comando. |

Acompanhe a transferência até o fim e observe o **LED RGB central**. O ciclo esperado é vermelho → verde → azul → vermelho. Ao religar a placa normalmente, sem segurar BOOTSEL, o programa gravado começa novamente. Para repetir a gravação deste projeto, volte ao modo BOOTSEL.

**Alternativa para quem vê RPI-RP2.** Também é possível copiar o UF2 para a raiz dessa unidade identificada pelo nome. Escolha apenas um dos métodos. Consulte os [comandos oficiais do picotool](https://github.com/raspberrypi/picotool) e o [guia da Raspberry Pi sobre BOOTSEL e RESET](https://www.raspberrypi.com/news/how-to-add-a-reset-button-to-your-raspberry-pi-pico/).

#### Registro da bancada de 27/12/2026

| Verificação | Evidência |
| --- | --- |
| Plataforma | Windows PowerShell 5.1, VS Code 1.151.1, Pico W e RP2040. |
| Ferramentas manuais | CMake 3.31.5, Ninja 1.12.1, Arm GNU 14.2.Rel1, Pico SDK 2.1.1 e picotool 2.1.1. |
| Configuração | O cache apontou para `pico_w` e as ferramentas de `C:\BitDogLab\Ferramentas_01_00`. |
| Compilação | O Ninja concluiu 63 etapas, com retorno 0. O arquivo `rgb_250.uf2` ocupou 13.312 bytes nesta compilação. O tamanho pode variar. |
| Gravação e execução | O professor confirmou o funcionamento na BitDogLab após a gravação pelo picotool. `RPI-RP2` não apareceu em `Get-Volume`. |
| Temporização | O código prevê 250 ms por cor e 750 ms por ciclo. A confirmação visual não mede esses intervalos. |
| Método B | O professor confirmou a importação, a compilação e a execução após gravar com **Run Project (USB)**. A comparação binária dos dois UF2 retornou `0`. |

### Etapas 18 a 22 com a extensão Pico

**Pergunta de bancada.** O que o assistente faz quando recebe os três arquivos que escrevemos? Vamos comparar as pastas antes e depois da importação. Os dados desta seção vieram da BitDogLab com Pico W, no Windows, em 27/12/2026.

#### 18 · Preparar outra pasta

Preserve o projeto `Independente\rgb_250`. Na página 18 do caderno, copie apenas `main.c`, `CMakeLists.txt` e `pico_sdk_import.cmake` para `C:\BitDogLab\01_00\Extensao\rgb_250`. Deixe `.vscode` e `build` no projeto original. Se já preparou a segunda pasta, basta conferir os arquivos.

#### 19 · Abrir o perfil B

**Terminal PowerShell**

```powershell
code --new-window --profile "BDL-0100-B"
```

Se o perfil existir, o VS Code o reutiliza. Caso contrário, cria um perfil vazio. Confira o nome completo na engrenagem em **Profiles**. Os dois nomes começam por BDL, por isso as iniciais no ícone não bastam. Cada perfil pode ter suas próprias extensões. Os arquivos no disco e as variáveis gerais do Windows continuam acessíveis.

**Na nova janela do VS Code**, pressione **Ctrl+Shift+X** e pesquise um identificador por vez no campo de extensões.

| Pesquisa | O que instalar ou conferir |
| --- | --- |
| `@id:raspberry-pi.raspberry-pi-pico` | **Raspberry Pi Pico**, da Raspberry Pi. A versão observada foi 0.23.0. |
| `@id:ms-vscode.cpptools` | **C/C++**, da Microsoft. A instalação no perfil A pode precisar ser repetida no B. |

Na bancada, os botões **Disable** e **Uninstall** indicaram que a extensão estava instalada e habilitada. Se houver um convite para testar a versão *Pre-Release*, escolha **No** para conservar a estável. A aba **Welcome** pode sugerir um compilador para programas Windows. Feche-a. A aplicação RGB será compilada para o RP2040 com o GCC Arm.

#### 20 · Selecionar a pasta correta em Import Project

No painel **Raspberry Pi Pico**, em **General**, escolha **Import Project**. Já temos um projeto em C e queremos integrá-lo ao editor. Clique em **Change**. Escolha a pasta em que o arquivo `CMakeLists.txt` aparece assim que você a abre.

| Campo | Escolha nesta prática |
| --- | --- |
| Location | `C:\BitDogLab\01_00\Extensao\rgb_250` |
| Select Pico SDK version | `v2.1.1` para comparar com o método A. A tela ofereceu `v2.3.1` como seleção inicial. |
| Debugger | Manter `DebugProbe (CMSIS-DAP)` no padrão. O exercício usa a gravação por USB. |
| Enable CMake-Tools extension integration | Deixar desmarcado para este projeto de um único executável. |

**Dificuldade observada na primeira tentativa.** A mensagem *Could not import new project* mencionava uma pasta terminada em `\Extensao`. Nessa pasta estava a subpasta `rgb_250`. Ao selecionar a própria `rgb_250`, o assistente encontrou os arquivos e o projeto abriu. Se ocorrer o mesmo erro, confira primeiro se a pasta selecionada contém o CMakeLists.txt.

**Terminal PowerShell · conferir a pasta antes de importar**

```powershell
$B = 'C:\BitDogLab\01_00\Extensao\rgb_250'
Test-Path -LiteralPath "$B\CMakeLists.txt" -PathType Leaf
```

O resultado esperado é `True`. Use **Import** e aceite abrir o projeto conhecido. A recomendação de extensões adicionais da Microsoft pode ser fechada pelo **X**. Deixe a configuração terminar e acompanhe as mensagens. A versão 2.1.1 é uma escolha didática para esta comparação. Outros projetos podem usar uma versão diferente, compatível com a placa e as bibliotecas.

#### 21 · Reconhecer o resultado da importação

Na barra inferior apareceram **Pico SDK 2.1.1** e **Board pico_w**. Confira também a pasta do terminal. As duas cópias têm o nome `rgb_250` e o painel de projetos recentes pode mostrar a cópia independente.

**Terminal PowerShell · janela do perfil B**

```powershell
Get-Location
Get-ChildItem -Force
Get-ChildItem -LiteralPath .\.vscode -Force
Get-Content -LiteralPath .\CMakeLists.txt
```

A primeira saída deve terminar em `\Extensao\rgb_250`. O comando `Get-Location` mostra a pasta atual, `Get-ChildItem` lista seu conteúdo e `Get-Content` permite ler um arquivo sem alterá-lo.

| Item | Antes | Depois | Como interpretar a mudança |
| --- | --- | --- | --- |
| `CMakeLists.txt` | 389 bytes | 876 bytes | O bloco de integração acrescentou 487 bytes no início. O alvo e a configuração do RGB permanecem abaixo. |
| `main.c` | 635 bytes | 635 bytes | O tamanho permaneceu igual e o horário exibido foi 19h05. O teste de comparação abaixo permite conferir o conteúdo. |
| `pico_sdk_import.cmake` | 6.143 bytes | 6.143 bytes | O horário mudou. O tamanho igual, isoladamente, não demonstra que todo o conteúdo permaneceu igual. |
| `.vscode` | Ausente | Seis arquivos | O editor recebeu configurações específicas desta pasta. |
| `build` | Ausente | Pasta criada | Aqui o CMake prepara as regras de construção. Confira a geração do UF2 após compilar, na Etapa 23. |
| `.gitignore` | Ausente | 19 bytes | Contém padrões que o Git deve ignorar. Use `Get-Content .\.gitignore` para ler esses padrões. |

Os tamanhos servem para compreender esta sessão. Outras versões da extensão e outros formatos de fim de linha podem gerar tamanhos diferentes. O ZIP conserva a cópia B pronta para a primeira importação, com um `.gitignore` de referência. Os três arquivos iniciais da bancada foram copiados separadamente.

#### 22 · Entender o que mudou no CMakeLists.txt

**Editor · trecho inicial gerado pela extensão, somente para leitura.** Se já aparece no arquivo, mantenha uma única cópia. A própria extensão indica que gerencia essas linhas.

```cmake
# == DO NOT EDIT THE FOLLOWING LINES for the Raspberry Pi Pico VS Code Extension to work ==
if(WIN32)
    set(USERHOME $ENV{USERPROFILE})
else()
    set(USERHOME $ENV{HOME})
endif()
set(sdkVersion 2.1.1)
set(toolchainVersion 14_2_Rel1)
set(picotoolVersion 2.1.1)
set(picoVscode ${USERHOME}/.pico-sdk/cmake/pico-vscode.cmake)
if (EXISTS ${picoVscode})
    include(${picoVscode})
endif()
# ====================================================================================
```

| Linha ou grupo | O que faz |
| --- | --- |
| `if(WIN32)`, `else()` e `endif()` | Escolhem a forma de localizar a pasta pessoal. No Windows, o bloco lê `USERPROFILE`. No outro ramo, lê `HOME`. |
| `set(USERHOME …)` | Guarda o caminho encontrado em uma variável do CMake. A escrita `$ENV{…}` lê uma variável do ambiente. |
| `set(sdkVersion 2.1.1)` | Indica à integração a versão solicitada do Pico SDK. |
| `set(toolchainVersion 14_2_Rel1)` | Indica a distribuição das ferramentas Arm. O GCC dessa distribuição pode exibir 14.2.1 ao consultar a versão. |
| `set(picotoolVersion 2.1.1)` | Indica a versão solicitada do picotool. |
| `set(picoVscode …)` | Forma o caminho do script `.pico-sdk/cmake/pico-vscode.cmake` dentro da pasta pessoal. |
| `if (EXISTS …)` e `include(…)` | Se o script existir, o CMake lê e executa suas instruções. Esse bloco por si só não comprova quais executáveis foram usados. |

**Por que há dois arquivos com nomes parecidos?** O script `pico-vscode.cmake` integra as ferramentas da extensão ao CMake. O arquivo `pico_sdk_import.cmake`, que copiamos do SDK, continua no projeto e carrega a integração com o SDK antes de `project(…)`. As onze instruções que escrevemos na Etapa 12 continuam presentes. A primeira define o CMake mínimo. A última solicita as saídas adicionais, incluindo o UF2.

No método A, informamos diretamente os caminhos em `C:\BitDogLab\Ferramentas_01_00` com argumentos `-D`. No método B, as versões estão declaradas no bloco da extensão. O arquivo `build\CMakeCache.txt` permite comparar os caminhos que o CMake efetivamente selecionou em cada ambiente.

**O que significam os seis arquivos da pasta .vscode?**

| Arquivo | Finalidade habitual |
| --- | --- |
| `cmake-kits.json` | Descreve conjuntos de ferramentas do projeto para o CMake Tools. A existência do arquivo, sozinha, não confirma que a integração esteja ativada. |
| `c_cpp_properties.json` | Informa ao IntelliSense como interpretar o código em C, localizar cabeçalhos e consultar o compilador. |
| `extensions.json` | Lista extensões recomendadas para o projeto. O aluno pode examinar essa lista antes de instalar novos componentes. |
| `launch.json` | Define configurações para iniciar sessões de depuração. |
| `settings.json` | Reúne preferências que se aplicam a esta pasta de trabalho. |
| `tasks.json` | Descreve tarefas e os comandos que o editor pode executar. |

Para comparar as duas cópias visualmente, use o bloco a seguir. Cada linha `code --diff` abre uma comparação entre dois arquivos. A esquerda mostra o método A e a direita mostra o B.

```powershell
$A = 'C:\BitDogLab\01_00\Independente\rgb_250'
$B = 'C:\BitDogLab\01_00\Extensao\rgb_250'
code --diff "$A\CMakeLists.txt" "$B\CMakeLists.txt"
code --diff "$A\main.c" "$B\main.c"
code --diff "$A\pico_sdk_import.cmake" "$B\pico_sdk_import.cmake"
```

### Etapa 23 para compilar o projeto importado

1. No perfil B, use **Ctrl+Shift+M** para ler os avisos. Na primeira tela havia zero erros e uma advertência. O texto da advertência é necessário para identificar a causa.
2. Se a configuração automática já terminou, clique em **Compile** na barra inferior ou em **Compile Project** no painel Pico. Se a configuração não tiver começado, use **Configure CMake** primeiro. Aguarde a conclusão da tarefa.
3. Abra um terminal PowerShell na pasta B para consultar os caminhos efetivos e o arquivo produzido. A placa pode ficar desconectada durante a compilação.

```powershell
$B = 'C:\BitDogLab\01_00\Extensao\rgb_250'
$campos = '^(PICO_BOARD|PICO_SDK_PATH|PICO_TOOLCHAIN_PATH|picotool_DIR|CMAKE_BUILD_TYPE|CMAKE_C_COMPILER|CMAKE_MAKE_PROGRAM):'
Select-String -LiteralPath "$B\build\CMakeCache.txt" -Pattern $campos |
    ForEach-Object { $_.Line }
Get-ChildItem -LiteralPath "$B\build" -Recurse -File -Filter 'rgb_250.uf2' |
    Format-List -Property 'FullName','Length','LastWriteTime'
```

Procure `pico_w`, o SDK esperado, o compilador `arm-none-eabi-gcc` e o diretório do Ninja. O cache registrou `Release` nos dois métodos. Em A, o SDK e o compilador vieram de `C:\BitDogLab\Ferramentas_01_00`. Em B, vieram de `.pico-sdk` na pasta do usuário.

**O que já existe depois de configurar?** Nesta bancada, `CMakeCache.txt`, `build.ninja` e `compile_commands.json` já existiam antes de clicar em **Compile Project**. A busca por `rgb_250.*` na pasta `build` ainda não retornava arquivos. Depois de compilar, o UF2 apareceu. A busca por `picotool` no cache de B também não havia retornado linhas. Esse resultado isolado não indica falha na instalação.

Confirme o fim da compilação sem erros e a presença de `rgb_250.uf2` sob `Extensao\rgb_250\build`. O Ninja pode informar *no work to do* quando os arquivos estão atualizados. Se faltar o arquivo de cache ou o UF2, leia a primeira mensagem do terminal de compilação antes de tentar gravar.

### Etapas 24 e 25 na bancada

#### 24 · Comparar os dois arquivos UF2

Mantenha `TEMPO_MS` em `250u` nas duas pastas. Conclua as duas compilações antes de comparar. Este teste lê arquivos no computador e pode ser feito com a placa desconectada.

**Terminal do VS Code · PowerShell 5.1**<br>
O bloco funciona a partir de qualquer pasta. As duas primeiras linhas identificam os projetos pelos caminhos completos, pois o nome `rgb_250` se repete.

```powershell
$A = 'C:\BitDogLab\01_00\Independente\rgb_250'
$B = 'C:\BitDogLab\01_00\Extensao\rgb_250'
Get-Item -LiteralPath "$A\build\rgb_250.uf2","$B\build\rgb_250.uf2" |
    Format-List -Property 'FullName','Length','LastWriteTime'
fc.exe /b "$A\build\rgb_250.uf2" "$B\build\rgb_250.uf2"
$LASTEXITCODE
```

**Dados da bancada de 27/12/2026**

| Método | Arquivo dentro de `C:\BitDogLab\01_00` | Tamanho | Última gravação do arquivo no PC |
| --- | --- | ---: | ---: |
| A · Independente | `Independente\rgb_250\build\rgb_250.uf2` | 13.312 bytes | 19:12:05 |
| B · Import Project | `Extensao\rgb_250\build\rgb_250.uf2` | 13.312 bytes | 19:46:04 |

**Saída observada no terminal** · A primeira linha é a conclusão do comparador. A segunda vem de `$LASTEXITCODE`.

```text
FC: nenhuma diferença encontrada
0
```

`Get-Item` mostra os nomes, tamanhos e horários. Dois arquivos do mesmo tamanho ainda podem conter bytes diferentes. O horário `LastWriteTime` pertence ao sistema de arquivos do Windows e registra a alteração do arquivo no PC. Ele não informa quando a placa foi programada.

A opção `/b` compara os conteúdos byte a byte. Escreva `fc.exe` por extenso porque `fc` também é um apelido de `Format-Custom` no PowerShell. Consulte `$LASTEXITCODE` imediatamente após a comparação.

| Retorno de `fc.exe` | O que fazer |
| ---: | --- |
| `0` | Os conteúdos são idênticos. Registre a versão do SDK e os dois caminhos comparados. |
| `1` | Há diferenças. Confira primeiro `main.c`, placa, versão das ferramentas e tipo de compilação. Uma diferença binária pode existir mesmo com comportamento equivalente. |
| `2` | Houve erro na comparação. Verifique os caminhos, a existência dos arquivos e as permissões de leitura. |

**Conclusão.** O assistente acrescentou 487 bytes ao `CMakeLists.txt` da cópia B. Essas instruções ajudam o CMake a localizar as ferramentas no computador. Neste ensaio com `pico_w`, SDK 2.1.1 e `Release`, os dois métodos produziram exatamente os mesmos 13.312 bytes de firmware no formato UF2. O teste se aplica ao par comparado. Outros arquivos, como o ELF, e futuras compilações exigem verificações próprias.

#### 25 · Gravar pela extensão e observar

1. **No VS Code**, confira se a pasta aberta termina em `\Extensao\rgb_250`. Confira o sucesso da compilação e o caminho do UF2 conforme a Etapa 23.
2. **Na BitDogLab conectada**, segure **BOOTSEL**, pressione e solte **RESET** e só então solte **BOOTSEL**. Mantenha conectada apenas a placa que receberá o programa.
3. **No painel Raspberry Pi Pico**, use **Run Project (USB)**. A gravação substitui a aplicação na placa. Aguarde a conclusão no terminal. Este procedimento dispensa a escolha de uma letra de unidade no Windows.
4. **Na bancada**, acompanhe uma volta inteira do LED RGB central, do vermelho ao verde, ao azul e de volta ao vermelho.

**Resultado registrado.** O professor confirmou o funcionamento pelos dois métodos. Como A e B produziram o mesmo UF2, a sequência observada é a mesma. O resultado do comando de gravação informa se a operação terminou com sucesso. O `0` da Etapa 24 se refere apenas à comparação dos arquivos no computador.

### Etapa 26 para distinguir as gravações

**Qual ação faz o LED mudar de ritmo?** Use o método A como referência e altere só a cópia B. Os tempos abaixo são previsões do código.

**Editor do VS Code · `C:\BitDogLab\01_00\Extensao\rgb_250\main.c`**<br>
Localize a definição existente de `TEMPO_MS` e substitua essa linha por uma única definição. Preserve o nome da pasta e do alvo `rgb_250`.

```c
#define TEMPO_MS    1000u
```

1. Com a placa executando a versão de 250 ms, salve com **Ctrl+S** e clique em **Compile Project**. Observe o LED antes de entrar em BOOTSEL. O arquivo novo já está no computador e a placa deve continuar no ritmo anterior.
2. Repita a Etapa 25. Observe quanto tempo se passa entre duas entradas consecutivas no vermelho. Conte também quantas vezes o vermelho começa em 3 s, sem contar o instante final.
3. Mantenha B com `1000u` até concluir a comparação da Etapa 27. O professor confirmou na bancada que a gravação com o novo ritmo funcionou.

| Previsão para a placa | Tempo em cada cor | Do início do vermelho ao início do próximo vermelho | Ciclos em 3 s |
| --- | ---: | ---: | ---: |
| Referência de A e B | 250 ms | 750 ms | 4 |
| B após gravar a alteração | 1 s | 3 s | 1 |

**Para medir no osciloscópio**, acompanhe uma única GPIO. Em GP13, a largura positiva indica o tempo no vermelho. O período entre duas bordas de subida abrange as três cores. Experimente 100 ms/div para o programa de referência e 500 ms/div para o de 1 s por cor. Siga a seção de montagem e registre seus próprios valores. A confirmação visual da execução e a comparação binária não medem o período.

### Etapas 27 e 28 para comparar e restaurar

#### 27 · Contraprova com a cópia B modificada

A continua com `250u`. B foi recompilado com `1000u`. Compare os UF2 enquanto a alteração ainda está em vigor. O bloco abaixo pode ser executado em qualquer uma das duas janelas de PowerShell.

**Terminal · Windows PowerShell 5.1**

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

**Resultado da bancada** · O professor obteve `1`. O comparador encontrou diferenças entre os arquivos. Esse código de saída não conta os bytes diferentes e não informa os tamanhos. O tamanho do UF2 de B com `1000u` ficou sem registro. Os 13.312 bytes da Etapa 24 correspondem à comparação inicial.

| Ensaio | A · Independente | B · Extensão | Retorno de `fc.exe /b` |
| --- | ---: | ---: | --- |
| Etapa 24 · Referência | `250u` | `250u` | `0` observado · UF2 idênticos |
| Etapa 27 · Contraprova | `250u` | `1000u` | `1` observado · UF2 diferentes |
| Etapa 28 · Restauração | `250u` | `250u` | `0` observado · UF2 idênticos novamente |

**Como ler a sequência 0 → 1 → 0** · A permaneceu com `250u` nos três ensaios. O último `0` confirmou que B voltou a reproduzir o arquivo de referência byte a byte. O código de saída é do comparador de arquivos. Para saber qual firmware a placa está executando, confira a gravação e observe o LED.

**Pergunta para a turma** · Em que momento o resultado da comparação pode mudar? Salvar `main.c` altera o código-fonte. A compilação gera o novo UF2 no computador. A gravação transfere o firmware para a Pico W. Assim, podemos comparar os arquivos antes de programar a placa.

#### 28 · Voltar à referência de 250 ms

**Editor do VS Code · `C:\BitDogLab\01_00\Extensao\rgb_250\main.c`**<br>
Substitua a definição existente pela linha abaixo. Mantenha a pasta independente intacta.

```c
#define TEMPO_MS    250u
```

1. Salve com **Ctrl+S** e clique em **Compile Project**. Aguarde a conclusão e confira o horário do UF2 de B.
2. **No PowerShell**, repita o bloco da Etapa 27. Na bancada, a comparação após restaurar `250u` em B retornou `0`. Se aparecer `1`, confira a pasta aberta, a constante salva, a data do UF2, o SDK e o modo `Release`. Um retorno `2` pede a revisão dos caminhos e da mensagem de erro.
3. **Na BitDogLab**, observe que a placa ainda executa a última versão gravada. Depois de conferir o arquivo, segure **BOOTSEL**, pressione e solte **RESET** e solte **BOOTSEL**. No painel Pico, clique em **Run Project (USB)**.
4. Confira se o LED voltou ao ritmo inicial. Registre o código retornado pelo comparador separadamente da observação na placa. Um ciclo nominal de vermelho, verde e azul volta a durar 750 ms.

**Registro da Etapa 28**

- [x] Comparação no computador concluída. O retorno foi `0`.
- [x] O professor confirmou a gravação final de B por **Run Project (USB)** e a volta do LED ao ritmo de referência.

O ensaio com o SDK 2.1.1 foi concluído. A verificação do ritmo foi visual. Os 250 ms por cor e 750 ms por volta são tempos nominais do programa.

### Etapa 29 para preparar a migração

Os projetos A e B continuam com o SDK 2.1.1. Na bancada, a cópia C recebeu a configuração da versão 2.3.1.

| Cópia | Pasta em C:\BitDogLab\01_00 | Uso |
| --- | --- | --- |
| A | `Independente\rgb_250` | Origem dos três arquivos. |
| B | `Extensao\rgb_250` | Referência da extensão com 2.1.1. |
| C | `Migracao_2_3_1\rgb_250` | Destino para importar com 2.3.1. |

#### Por que copiar A e comparar com B?

A contém o CMakeLists.txt que você escreveu. B já recebeu o bloco da extensão para o SDK 2.1.1. Ao importar C, o assistente pode gerar a configuração para a versão escolhida. B e C usarão o mesmo método de compilação.

#### Copiar somente os arquivos de entrada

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


### Etapa 30 para comparar as versões do SDK

Bancada de 27/12/2026 · A cópia B ficou com o SDK 2.1.1. A extensão configurou a cópia C com o SDK 2.3.1.

#### 30.1 · Importar a terceira cópia

1. Abra uma janela vazia no perfil BDL-0100-B. Em **Raspberry Pi Pico → Import Project → Change**, selecione `C:\BitDogLab\01_00\Migracao_2_3_1\rgb_250`.
2. Selecione **v2.3.1** e mantenha a integração com CMake Tools desmarcada, como em B. Clique em **Import**. Aguarde a configuração antes de conferir o cache.

#### 30.2 · Conferir a configuração antes de compilar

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

O professor testou o projeto C com o SDK 2.3.1 e confirmou o funcionamento do LED RGB na BitDogLab.

#### 30.3 · Comparar os arquivos UF2 de B e C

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

**Resultado da bancada em 27/12/2026**

```text
B = 13312 bytes | C = 13312 bytes | FC = 1
```

O valor `1` informa que houve diferença. A saída resumida não mostra quantos bytes mudaram nem onde estão. Como a migração também mudou o compilador e a versão declarada do picotool, este teste não permite atribuir a diferença apenas ao SDK.

`0` indica UF2 idênticos e `1` indica diferença. Para investigar o erro `2`, repita `fc.exe /b $ufB $ufC`. A comparação abrange dois ambientes, pois o SDK e o compilador mudaram juntos.

#### 30.4 · Verificar o LED na BitDogLab

Para repetir a prática, entre em BOOTSEL como na página 14 e use **Run Project (USB)** em C. Observe o ciclo vermelho, verde, azul e o retorno ao vermelho.

| Registro da bancada | B · SDK 2.1.1 | C · SDK 2.3.1 |
| --- | --- | --- |
| Distribuição Arm | `14_2_Rel1` | `15_2_Rel1` |
| Teste do LED | Funcionou | Funcionou |
| Tamanho do UF2 | 13.312 bytes | 13.312 bytes |

> **Conclusão da prática**<br>
> O LED funcionou com os dois SDKs. Entre B e C, o `main.c` foi idêntico (`FC = 0`). Os UF2 têm o mesmo tamanho e conteúdos diferentes (`FC = 1`). A sequência `0 → 1 → 0` pertence ao ensaio A × B com o SDK 2.1.1.

O programa prevê 250 ms por cor e 750 ms por ciclo. Para medir esses tempos, use a largura positiva e o período de GP13, respectivamente.

**Ficha de registro para outra bancada**

| Itens a registrar | Resultado |
| --- | --- |
| Tamanho de B, em bytes | ________ |
| Tamanho de C, em bytes | ________ |
| Retorno de `fc.exe /b` entre os UF2 de B e C | ________ |
| Largura positiva e período de GP13 em B, se medidos | ________ ms e ________ ms |
| Largura positiva e período de GP13 em C, se medidos | ________ ms e ________ ms |

O funcionamento observado confirma a execução do exemplo. A comparação binária completa o registro. Os dois programas produziram a sequência esperada. Para afirmar que os tempos físicos coincidem dentro de uma tolerância, compare medições de GP13 nos dois casos.

#### Como identificar as ferramentas de B e C

O projeto C recebeu as pastas `.vscode` e `build` e o arquivo `.gitignore`. O `CMakeLists.txt` passou de 389 para 876 bytes. A extensão acrescentou 487 bytes ao importar, como ocorreu em B. Compare os dois cabeçalhos visualmente com `code --diff "$B\CMakeLists.txt" "$C\CMakeLists.txt"` após definir as duas variáveis no terminal.

O valor `15_2_Rel1` identifica a distribuição das ferramentas Arm configurada em C. Para consultar a versão que o próprio GCC informa, use o caminho registrado pelo CMake. O mesmo vale para o Ninja. Na bancada, os dois caminhos do Ninja apareceram abreviados. O bloco abaixo consulta os executáveis apontados por cada projeto em vez de depender da ordem das pastas no PATH.

**Terminal do VS Code · PowerShell 5.1 · consulta opcional de versões**

```powershell
$B = 'C:\BitDogLab\01_00\Extensao\rgb_250'
$C = 'C:\BitDogLab\01_00\Migracao_2_3_1\rgb_250'

foreach ($pasta in @($B, $C)) {
    Write-Host $pasta
    $cache = Join-Path $pasta 'build\CMakeCache.txt'
    $padrao = '^(CMAKE_C_COMPILER|CMAKE_MAKE_PROGRAM):'
    $linhas = Select-String -LiteralPath $cache -Pattern $padrao
    foreach ($linha in $linhas) {
        $caminho = ($linha.Line -split '=', 2)[1]
        Write-Host $caminho
        if (Test-Path -LiteralPath $caminho -PathType Leaf) {
            & $caminho --version
        } else {
            Write-Warning 'Executavel nao encontrado no caminho do cache.'
        }
    }
}
```

O campo `picotoolVersion` registra a versão solicitada. A falta de uma linha `picotool_DIR` na consulta isolada não indica falha. A confirmação do executável empregado requer o caminho do comando, por exemplo na saída detalhada da compilação. O picotool instalado manualmente para A pertence a outro ambiente.

**Documentação do CMake** · [Compilador por linguagem](https://cmake.org/cmake/help/latest/variable/CMAKE_LANG_COMPILER.html) · [Ferramenta de compilação](https://cmake.org/cmake/help/latest/variable/CMAKE_MAKE_PROGRAM.html).

**Referências técnicas** · [Comparação binária e códigos de saída de fc.exe](https://learn.microsoft.com/pt-br/windows-server/administration/windows-commands/fc) · [Extensão Raspberry Pi Pico](https://marketplace.visualstudio.com/items?itemName=raspberry-pi.raspberry-pi-pico) · [Perfis](https://code.visualstudio.com/docs/configure/profiles) · [Arquivos de C/C++](https://code.visualstudio.com/docs/cpp/config-msvc) · [Configurações de pasta](https://code.visualstudio.com/docs/configure/settings) · [Recomendações](https://code.visualstudio.com/docs/configure/extensions/extension-marketplace) · [Kits do CMake Tools](https://github.com/microsoft/vscode-cmake-tools/blob/main/docs/kits.md) · [Comando include](https://cmake.org/cmake/help/v3.31/command/include.html) · [Notas do SDK 2.3.1](https://github.com/raspberrypi/pico-sdk/releases/tag/2.3.1).

### Como voltar à aula no dia seguinte

Ao alterar `main.c` no método A, salve e repita a compilação das [Etapas 14 a 16](#etapas-14-a-16-no-projeto-independente). As páginas 16 e 17 mostram como criar `compilar.cmake` e `.vscode/tasks.json` para compilar com **Ctrl+Shift+B**. Quem já criou `compilar.cmake` também pode executá-lo no PowerShell.

```powershell
Set-Location 'C:\BitDogLab\01_00\Independente\rgb_250'
& 'C:\BitDogLab\Ferramentas_01_00\cmake\bin\cmake.exe' -P .\compilar.cmake
```

Depois de compilar, repita a [Etapa 17 com o picotool](#etapa-17-no-powershell-com-picotool). Para o ensaio da Etapa 26, mantenha A em `250u`.

Para retomar B depois da primeira importação, abra a pasta pelo perfil B.

```powershell
code --new-window --profile "BDL-0100-B" "C:\BitDogLab\01_00\Extensao\rgb_250"
```

Use **Compile Project**, coloque a placa em BOOTSEL e use **Run Project (USB)**. Em caso de falha, leia a primeira mensagem do terminal e veja a página 23. Se você já usa o SDK instalado pela extensão e deseja compilar no terminal com essas mesmas ferramentas, consulte o apêndice da página 25.

### Como explicar a espera ao aluno

A instrução que liga uma saída termina muito rapidamente. A GPIO conserva seu estado, e o código chega a `sleep_ms(TEMPO_MS)`. A linha que apaga a cor só pode executar após o retorno dessa função. A espera bloqueante segura o fluxo nessa chamada. Quando ela termina, o programa apaga a cor atual e liga a próxima.

| Intervalo nominal em uma volta | GP13 (vermelho) | GP11 (verde) | GP12 (azul) |
| --- | --- | --- | --- |
| 0 a menos de 250 ms | 1 | 0 | 0 |
| 250 a menos de 500 ms | 0 | 1 | 0 |
| 500 a menos de 750 ms | 0 | 0 | 1 |

Aos 750 ms, a próxima volta começa no vermelho. O ciclo de cada GPIO tem 250 ms em alto e 500 ms em baixo. Pequenos tempos de execução se somam às esperas. Uma saída observada isoladamente tem aproximadamente 1,33 Hz. A sequência muda de cor aproximadamente quatro vezes por segundo.

### Verificação opcional no osciloscópio

Com a BitDogLab desligada, identifique no mapa da sua placa os pontos de teste de GP13, GP11 e GP12 e o GND. Conecte os terras de ambas as pontas ao GND da placa. Use CH1 no GP13 e CH2 no GP11. Ajuste o fator das pontas para coincidir com o do osciloscópio. Para começar, use acoplamento DC, 1 V/div, 100 ms/div, disparo pela subida de CH1 em aproximadamente 1,65 V. Alimente a placa e observe.

- Meça a largura positiva e o período de CH1. Os valores previstos são 250 ms e 750 ms.
- A subida do verde deve ocorrer cerca de 250 ms após a subida do vermelho. O intervalo em que ambos ficam em baixo corresponde, aproximadamente, ao tempo do azul.
- Para comprovar o azul, desligue a placa, mantenha CH1 no GP13 e passe CH2 para GP12. Repita a aquisição. A subida do azul deve ocorrer cerca de 500 ms após a subida do vermelho. Use 200 ms/div se quiser ver mais de uma volta completa.

Os valores são previsões. A forma de onda mostra por quanto tempo cada pino permaneceu em alto ou baixo. O código identifica o mecanismo usado para temporizar. A forma de onda por si só não distingue uma espera bloqueante de um temporizador que produz a mesma sequência.

### Organização técnica

- O [importador do SDK](Independente/rgb_250/pico_sdk_import.cmake) contém a licença de origem da Raspberry Pi. Para construir do zero, copie esse arquivo da versão do SDK instalada.
- O [script de compilação](Independente/rgb_250/compilar.cmake) e as [configurações locais do VS Code](Independente/rgb_250/.vscode) pertencem ao método A.
- A [cópia para importação](Extensao/rgb_250) contém os três arquivos essenciais e um `.gitignore`. Ela chega sem pasta de compilação nem ajustes de outro perfil.
- O [teste lógico opcional](Testes/README.md) roda no computador e não deve ser adicionado ao firmware. Usamos esse teste para conferir quatro ciclos em cada cópia.
- Registre os resultados de cada método na ficha de bancada da página 24. O pacote contém o código, sem o SDK, sem o compilador e sem firmware pré-compilado.
