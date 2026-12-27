# Configure a BitDogLab no VS Code

![Módulo I, Unidade 00. Ciclo nominal do LED central. Vermelho em GP13 de 0 a 250 ms, verde em GP11 de 250 a 500 ms e azul em GP12 de 500 a 750 ms.](Ciclo_RGB_BitDogLab.png)

**[Começar do zero](Unidade_01_00.md#04--instalar-o-vs-code-e-começar-limpo)** · **[Importar o exemplo](#importar-o-exemplo-pronto)** · [PDF de 29 páginas](M01_U00_RGB_250.pdf) · [Caderno interativo](M01_U00_RGB_250.html) · [Resultados](#o-que-a-bancada-mostrou)

Como transformar um arquivo em C em um programa que roda na placa? Você vai escrever o `CMakeLists.txt`, gerar o `rgb_250.uf2` e gravar a Pico W. O primeiro sinal de sucesso é o LED central repetindo **vermelho → verde → azul**.

Esta é a **Unidade 00 do Módulo I**. Você pode estudá-la usando apenas a pasta `01_00`. Para a prática, separe a BitDogLab V5.3.1 com Pico W, um cabo USB de dados e um computador Windows x64 com acesso à internet. As instruções usam Windows PowerShell 5.1. O osciloscópio é opcional.

## Escolha um ponto de partida

| Quero… | Começo por aqui | Como conferir |
|---|---|---|
| **A · Entender cada ferramenta** | [Páginas 4 a 17](Unidade_01_00.md#04--instalar-o-vs-code-e-começar-limpo). Configure CMake, Ninja, Arm GNU, Pico SDK e picotool. | Compile pelo PowerShell com o VS Code fechado. |
| **B · Usar a extensão oficial** | [Páginas 18 a 21](Unidade_01_00.md#18--preparar-uma-cópia-limpa). Abra **Import Project** na pasta do projeto. | Use **Compile Project** e depois **Run Project (USB)**. |
| **C · Testar a migração** | [Páginas 27 a 29](Unidade_01_00.md#27--preparar-a-cópia-para-o-sdk-231). Crie a terceira cópia a partir de A. | Compare os fontes, as versões, os arquivos UF2 e a execução. |

Para acompanhar a aula completa, [leia o caderno em Markdown](Unidade_01_00.md). Para usar o simulador, baixe o [HTML](M01_U00_RGB_250.html) pelo botão **Download raw file** do GitHub e abra o arquivo no navegador. Ele funciona offline. O [guia de bancada](GUIA.md) explica os comandos, os avisos do VS Code e as respostas obtidas no Windows.

## Como obter a unidade

Na página inicial do repositório, escolha **Code → Download ZIP**. Extraia o arquivo em Downloads e localize `01_00`. Se recebeu a unidade avulsa, extraia o ZIP em Downloads e abra diretamente essa pasta.

<details>
<summary><strong>Já uso Git e quero baixar só a unidade e os arquivos da raiz</strong></summary>

No PowerShell, use uma pasta nova para a referência. O bloco interrompe a operação se o destino já existir. Sua bancada em `C:\BitDogLab\01_00` fica separada.

```powershell
$ref = Join-Path $env:USERPROFILE 'Curso-BitDogLab-01_00'
$url = 'https://github.com/proforlandorochafilho/Curso-BitDogLab.git'
if (Test-Path -LiteralPath $ref) {
    Write-Warning 'Pasta de referencia ocupada. Preserve o conteudo.'
} else {
    git clone --depth 1 '--filter=blob:none' --sparse --branch main $url $ref
    if ($LASTEXITCODE -eq 0) {
        git -C $ref sparse-checkout set 01_00
        if ($LASTEXITCODE -eq 0) {
            Get-ChildItem -LiteralPath "$ref\01_00" -Force
        }
    }
}
```

Consulte a documentação do [clone parcial](https://git-scm.com/docs/git-clone) e da [seleção de pastas](https://git-scm.com/docs/git-sparse-checkout).

</details>

### Começar com a pasta vazia

1. Instale o VS Code ou confira a instalação na [página 4](Unidade_01_00.md#04--instalar-o-vs-code-e-começar-limpo). Escolha [o bloco do PowerShell adequado ao seu computador](GUIA.md#preparar-a-pasta-do-curso-no-powershell), conforme já exista ou não a pasta `C:\BitDogLab`.
2. Mantenha a referência separada. Crie `C:\BitDogLab\01_00\Independente\rgb_250` e abra **somente `rgb_250`** no VS Code. Compare o que escreveu com [main.c](Independente/rgb_250/main.c) e [CMakeLists.txt](Independente/rgb_250/CMakeLists.txt).
3. [Configure e compile](GUIA.md#etapas-14-a-16-no-projeto-independente). Confira que existe `build\rgb_250.uf2`. A presença de `build.ninja` mostra que o CMake gerou as regras de construção.
4. [Grave com picotool](GUIA.md#etapa-17-no-powershell-com-picotool) e confira as cores. Esse caminho funcionou na bancada mesmo sem a unidade `RPI-RP2` aparecer no Windows.

> [!TIP]
> O [conteúdo do CMakeLists.txt](GUIA.md#etapa-12-no-editor-do-vs-code) vai no editor. Os comandos identificados como PowerShell vão no terminal. Se o terminal reclamar de `VERSION`, volte ao arquivo, cole o texto e salve com **Ctrl+S**.

### Importar o exemplo pronto

1. Em uma instalação nova, copie `01_00` para `C:\BitDogLab` se o destino estiver livre. Se já fez A, preserve o projeto e siga a [preparação da cópia B](GUIA.md#etapas-18-a-22-com-a-extensão-pico).
2. Em um perfil separado do VS Code, instale [Raspberry Pi Pico](https://marketplace.visualstudio.com/items?itemName=raspberry-pi.raspberry-pi-pico) e [C/C++](https://marketplace.visualstudio.com/items?itemName=ms-vscode.cpptools). Em **Import Project → Change**, escolha `C:\BitDogLab\01_00\Extensao\rgb_250`. [Aqui estão os arquivos de entrada](Extensao/rgb_250).
3. Para reproduzir B, selecione **SDK 2.1.1**, mantenha desmarcada a integração com CMake Tools e clique em **Import**. Confira **pico_w** e **Release**. Aguarde a configuração e clique em [Compile Project](GUIA.md#etapa-23-para-compilar-o-projeto-importado).
4. Conecte apenas a placa de teste. Segure **BOOTSEL**, pressione e solte **RESET** e solte **BOOTSEL**. Use **Run Project (USB)**. A gravação substitui o programa da placa.

> [!IMPORTANT]
> Se a importação falhar, confira se a pasta selecionada contém `CMakeLists.txt`, `main.c` e `pico_sdk_import.cmake` diretamente. Selecionar a pasta pai `Extensao` causou esse erro na bancada. Mantenha uma pasta `build` por projeto.

## O que a bancada mostrou

**BitDogLab V5.3.1 · Pico W · Release · 27/12/2026**

Os três programas executaram a sequência RGB na placa. O programa solicita 250 ms de espera por cor, totalizando 750 ms por ciclo nominal. O diagrama acima representa o código. Para medir o período, use [duas bordas de subida consecutivas em GP13](GUIA.md#verificação-opcional-no-osciloscópio).

| Cópia | Pico SDK | Arm GNU | Tamanho do UF2 |
|---|---|---|---:|
| A · PowerShell | 2.1.1 | `14_2_Rel1` | 13.312 bytes |
| B · Import Project | 2.1.1 | `14_2_Rel1` | 13.312 bytes |
| C · Import Project | 2.3.1 | `15_2_Rel1` | 13.312 bytes |

**A × B.** Com `250u`, os UF2 eram idênticos. Ao mudar B para `1000u` e compilar, surgiram diferenças. Restaurar `250u` e recompilar devolveu o resultado original. [Repita a contraprova `0 → 1 → 0`](GUIA.md#etapas-27-e-28-para-comparar-e-restaurar).

**B × C.** O comparador encontrou o mesmo `main.c` (`FC = 0`) e dois UF2 diferentes (`FC = 1`). Arquivos de mesmo tamanho podem ter conteúdo diferente. O SDK e o compilador mudaram juntos. [Confira o registro e repita a comparação](GUIA.md#etapa-30-para-comparar-as-versões-do-sdk).

### Para consultar na bancada

[Diagnóstico de erros](Unidade_01_00.md#23--localizar-a-etapa-que-falhou) · [Teste em C no computador](Testes/README.md) · [Retomar o projeto](GUIA.md#como-voltar-à-aula-no-dia-seguinte) · [Avisos do Pico SDK](Pico_SDK.txt)

O teste local usa GPIOs e relógio simulados. O SDK e as ferramentas de compilação são instalados separadamente. Os arquivos `.vscode` fornecidos em A configuram o editor e a tarefa **Ctrl+Shift+B**. Em B e C, o assistente gera os ajustes de cada importação.
