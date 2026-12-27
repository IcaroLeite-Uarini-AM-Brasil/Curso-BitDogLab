# Índice comentado dos arquivos

[Início do curso](README.md) · [Roteiro das 12 aulas](BitDogLab_00/README.md) · [Medições](BitDogLab_00/BANCADA.md)

Esta edição contém **311 arquivos**. Para seguir a execução, abra o roteiro da prática, localize `exemplo.c` e siga os nomes das funções até os módulos da placa. Nos programas originais esses módulos estão em `Bibliotecas`. Nas variantes com pontos de prova, estão nas subpastas `inc` e `src` de cada projeto.

**Organização** · [Curso](#curso) · [Módulo](#módulo) · [Aulas](#aulas) · [Bibliotecas](#bibliotecas) · [Ferramentas](#ferramentas) · [Testes](#testes) · [Ensaios_P05_P06](#ensaios_p05_p06)

**Práticas e referência** · [P01](#p01) · [P02](#p02) · [P03](#p03) · [P04](#p04) · [P05](#p05) · [P06](#p06) · [P07](#p07) · [P08](#p08) · [P09](#p09) · [P10](#p10) · [E03](#e03)

**Osciloscópio** · [E03_V1_GP18_GP19](#e03_v1_gp18_gp19) · [P05_GP18](#p05_gp18) · [P06_GP18](#p06_gp18) · [P07_GP18](#p07_gp18) · [P08_GP18](#p08_gp18) · [P09_GP18](#p09_gp18) · [P10_GP18_GP19](#p10_gp18_gp19)

## Módulo I · Unidade 00 — Configuração do VS Code

**Unidade independente de preparação do ambiente de desenvolvimento em C para a BitDogLab.**

[Iniciar a unidade](01_00/README.md) · [Guia de bancada](01_00/GUIA.md)

| Diretório | Finalidade |
|---|---|
| Independente | Configuração manual e compilação pelo PowerShell. |
| Extensao | Importação pela extensão Raspberry Pi Pico. |
| Testes | Verificação da lógica do programa em C. |

### Relação dos 23 arquivos da unidade

- [.gitignore](01_00/.gitignore)
- [Ciclo_RGB_BitDogLab.png](01_00/Ciclo_RGB_BitDogLab.png)
- [Extensao/rgb_250/.gitignore](01_00/Extensao/rgb_250/.gitignore)
- [Extensao/rgb_250/CMakeLists.txt](01_00/Extensao/rgb_250/CMakeLists.txt)
- [Extensao/rgb_250/main.c](01_00/Extensao/rgb_250/main.c)
- [Extensao/rgb_250/pico_sdk_import.cmake](01_00/Extensao/rgb_250/pico_sdk_import.cmake)
- [GUIA.md](01_00/GUIA.md)
- [Independente/rgb_250/.gitignore](01_00/Independente/rgb_250/.gitignore)
- [Independente/rgb_250/.vscode/c_cpp_properties.json](01_00/Independente/rgb_250/.vscode/c_cpp_properties.json)
- [Independente/rgb_250/.vscode/settings.json](01_00/Independente/rgb_250/.vscode/settings.json)
- [Independente/rgb_250/.vscode/tasks.json](01_00/Independente/rgb_250/.vscode/tasks.json)
- [Independente/rgb_250/CMakeLists.txt](01_00/Independente/rgb_250/CMakeLists.txt)
- [Independente/rgb_250/compilar.cmake](01_00/Independente/rgb_250/compilar.cmake)
- [Independente/rgb_250/main.c](01_00/Independente/rgb_250/main.c)
- [Independente/rgb_250/pico_sdk_import.cmake](01_00/Independente/rgb_250/pico_sdk_import.cmake)
- [M01_U00_RGB_250.html](01_00/M01_U00_RGB_250.html)
- [M01_U00_RGB_250.pdf](01_00/M01_U00_RGB_250.pdf)
- [Pico_SDK.txt](01_00/Pico_SDK.txt)
- [README.md](01_00/README.md)
- [Testes/README.md](01_00/Testes/README.md)
- [Testes/ensaio.c](01_00/Testes/ensaio.c)
- [Testes/pico/stdlib.h](01_00/Testes/pico/stdlib.h)
- [Unidade_01_00.md](01_00/Unidade_01_00.md)

---

## Curso

| Arquivo | Finalidade |
|---|---|
| [README.md](README.md) | Página inicial do curso e acesso às 18 aplicações. |
| [.gitattributes](.gitattributes) | Fixa o tratamento de arquivos de texto e binários pelo Git. |
| [.gitignore](.gitignore) | Exclui artefatos de compilação e arquivos locais do controle de versão. |
| [ARQUIVOS.md](ARQUIVOS.md) | Índice dos arquivos desta edição. |
| [FONTES.md](FONTES.md) | Referências de hardware, software, medições e créditos. |
| [Terceiros/GCC_Newlib.txt](Terceiros/GCC_Newlib.txt) | Avisos das ferramentas GCC e Newlib. |
| [Terceiros/Pico_SDK.txt](Terceiros/Pico_SDK.txt) | Avisos de licença do Pico SDK. |

[Voltar ao índice](#índice-comentado-dos-arquivos)

## Módulo

Pasta `BitDogLab_00`. As três configurações do editor ficam em `.vscode`.

| Arquivo | Finalidade |
|---|---|
| [README.md](BitDogLab_00/README.md) | Sequência das aulas, das práticas e dos relatórios. |
| [.gitignore](BitDogLab_00/.gitignore) | Exclui artefatos de compilação e arquivos locais do controle de versão. |
| [.vscode/extensions.json](BitDogLab_00/.vscode/extensions.json) | Lista de extensões recomendadas para o editor. |
| [.vscode/settings.json](BitDogLab_00/.vscode/settings.json) | Configuração do editor para este módulo. |
| [.vscode/tasks.json](BitDogLab_00/.vscode/tasks.json) | Define as tarefas de compilação, configuração e exportação. |
| [BANCADA.md](BitDogLab_00/BANCADA.md) | Compara cada programa com sua variante, a previsão e a captura. |
| [BitDogLab_00.code-workspace](BitDogLab_00/BitDogLab_00.code-workspace) | Abre o módulo como área de trabalho no VS Code. |
| [CMakeLists.txt](BitDogLab_00/CMakeLists.txt) | Configura a compilação dos 18 programas para a Pico W. |
| [COMO_COMPILAR_E_EXECUTAR.md](BitDogLab_00/COMO_COMPILAR_E_EXECUTAR.md) | Instalação, seleção de alvo, gravação USB, diagnóstico e exportação. |
| [CONFERENCIA.md](BitDogLab_00/CONFERENCIA.md) | Ficha para registrar uma conferência individual. |
| [Guia_BitDogLab_00_VSCode.pdf](BitDogLab_00/Guia_BitDogLab_00_VSCode.pdf) | Guia ilustrado de seis páginas com as duas formas de trabalho. |
| [PADRAO_C.md](BitDogLab_00/PADRAO_C.md) | Explica funções, decisões, repetição, estado e constantes simbólicas. |
| [PINAGEM.md](BitDogLab_00/PINAGEM.md) | Relaciona GPIO, pino da Pico W e contato de expansão. Inclui orientações de montagem. |
| [VERIFICACAO.md](BitDogLab_00/VERIFICACAO.md) | Relata os testes, o consumo de memória e os limites dos ensaios. |
| [pico_sdk_import.cmake](BitDogLab_00/pico_sdk_import.cmake) | Localiza e importa o Pico SDK para a configuração do CMake. |

[Voltar ao índice](#índice-comentado-dos-arquivos)

## Aulas

Pasta `BitDogLab_00/Aulas`.

| Arquivo | Finalidade |
|---|---|
| [Aula_00_01.pdf](BitDogLab_00/Aulas/Aula_00_01.pdf) | Sistemas embarcados e a relação entre entrada e saída. |
| [Aula_00_02.pdf](BitDogLab_00/Aulas/Aula_00_02.pdf) | Fotografia da BitDogLab e reconhecimento dos componentes. |
| [Aula_00_03.pdf](BitDogLab_00/Aulas/Aula_00_03.pdf) | A função da Raspberry Pi Pico W na placa. |
| [Aula_00_04.pdf](BitDogLab_00/Aulas/Aula_00_04.pdf) | Arquitetura e periféricos do RP2040. |
| [Aula_00_05_Memoria.pdf](BitDogLab_00/Aulas/Aula_00_05_Memoria.pdf) | Memória, constantes e estado. |
| [Aula_00_06_GPIOs.pdf](BitDogLab_00/Aulas/Aula_00_06_GPIOs.pdf) | GPIO, pinagem e identificação dos pontos de prova. |
| [Aula_00_07_Ambiente.pdf](BitDogLab_00/Aulas/Aula_00_07_Ambiente.pdf) | Preparação do VS Code e importação de uma prática. |
| [Aula_00_08_C_Modular.pdf](BitDogLab_00/Aulas/Aula_00_08_C_Modular.pdf) | Organização de um programa modular em C. |
| [Aula_00_09_Gravacao.pdf](BitDogLab_00/Aulas/Aula_00_09_Gravacao.pdf) | Da compilação à gravação de um alvo. |
| [Aula_00_10_Experimentos.pdf](BitDogLab_00/Aulas/Aula_00_10_Experimentos.pdf) | Roteiro experimental de P01 a P10. |
| [Aula_00_11_Osciloscopio.pdf](BitDogLab_00/Aulas/Aula_00_11_Osciloscopio.pdf) | Medições de período, frequência e largura de pulso. |
| [Aula_00_12_Diagnostico.pdf](BitDogLab_00/Aulas/Aula_00_12_Diagnostico.pdf) | Diagnóstico de dificuldades de compilação e bancada. |

[Voltar ao índice](#índice-comentado-dos-arquivos)

## Bibliotecas

Pasta `BitDogLab_00/Bibliotecas`.

| Arquivo | Finalidade |
|---|---|
| [execucao/v1.c](BitDogLab_00/Bibliotecas/execucao/v1.c) | Executa a atividade principal e a auxiliar em intervalos independentes. |
| [inc/experimento.h](BitDogLab_00/Bibliotecas/inc/experimento.h) | Declara a função executar da prática. |
| [inc/intervalo.h](BitDogLab_00/Bibliotecas/inc/intervalo.h) | Declara a função que indica se um prazo venceu. |
| [inc/placa.h](BitDogLab_00/Bibliotecas/inc/placa.h) | Identifica os pinos de LEDs e botões e declara as operações da placa. |
| [inc/pratica.h](BitDogLab_00/Bibliotecas/inc/pratica.h) | Declara as funções de preparação, execução e atividades de E03. |
| [inc/tempo.h](BitDogLab_00/Bibliotecas/inc/tempo.h) | Declara os serviços de tempo usados pelo programa. |
| [src/inicio.c](BitDogLab_00/Bibliotecas/src/inicio.c) | Contém a função main e inicia a execução da prática. |
| [src/intervalo.c](BitDogLab_00/Bibliotecas/src/intervalo.c) | Verifica o tempo decorrido e atualiza a referência do prazo. |
| [src/main.c](BitDogLab_00/Bibliotecas/src/main.c) | Inicializa a placa e transfere o controle ao executor de E03_V1. |
| [src/placa.c](BitDogLab_00/Bibliotecas/src/placa.c) | Inicializa GPIOs, lê botões e comanda os canais do LED RGB. |
| [src/tempo.c](BitDogLab_00/Bibliotecas/src/tempo.c) | Encapsula o acesso à temporização do SDK. |

[Voltar ao índice](#índice-comentado-dos-arquivos)

## Ferramentas

Pasta `BitDogLab_00/Ferramentas`.

| Arquivo | Finalidade |
|---|---|
| [alvos.cmake](BitDogLab_00/Ferramentas/alvos.cmake) | Enumera as práticas, o exemplo e as variantes disponíveis. |
| [ambiente.cmake](BitDogLab_00/Ferramentas/ambiente.cmake) | Resolve os caminhos do SDK e das ferramentas de compilação. |
| [compilar.cmake](BitDogLab_00/Ferramentas/compilar.cmake) | Seleciona um alvo ou TODOS e verifica o firmware gerado. |
| [editor.cmake](BitDogLab_00/Ferramentas/editor.cmake) | Prepara, sob solicitação, a configuração local do VS Code. |
| [exportar.cmake](BitDogLab_00/Ferramentas/exportar.cmake) | Monta cópias independentes para distribuir um projeto ou o conjunto. |

[Voltar ao índice](#índice-comentado-dos-arquivos)

## Testes

Pasta `BitDogLab_00/Testes`.

| Arquivo | Finalidade |
|---|---|
| [CMakeLists.txt](BitDogLab_00/Testes/CMakeLists.txt) | Configura a compilação e os testes no computador, sem a placa. |
| [pico/stdlib.h](BitDogLab_00/Testes/pico/stdlib.h) | Substitui serviços do SDK para o ensaio no computador. |
| [previsto.c](BitDogLab_00/Testes/previsto.c) | Fornece as previsões para comparar com as ações dos programas. |
| [previsto.h](BitDogLab_00/Testes/previsto.h) | Identifica os pinos e valores de referência da simulação. |
| [teste.c](BitDogLab_00/Testes/teste.c) | Simula o comportamento do hardware e confere as ações observadas. |
| [verificar.sh](BitDogLab_00/Testes/verificar.sh) | Configura, compila e executa a suíte de testes no Linux. |

[Voltar ao índice](#índice-comentado-dos-arquivos)

## Ensaios_P05_P06

Pasta `BitDogLab_00/Ensaios_P05_P06`.

| Arquivo | Finalidade |
|---|---|
| [README.md](BitDogLab_00/Ensaios_P05_P06/README.md) | Compara as esperas, os períodos e as frequências de P05 e P06. |
| [figuras/P05_GP18_Osciloscopio.png](BitDogLab_00/Ensaios_P05_P06/figuras/P05_GP18_Osciloscopio.png) | Painel anotado da medição de P05. |
| [figuras/P06_GP18_Osciloscopio.png](BitDogLab_00/Ensaios_P05_P06/figuras/P06_GP18_Osciloscopio.png) | Painel anotado da medição de P06. |
| [fotos/P05_GP18_10Hz.jpeg](BitDogLab_00/Ensaios_P05_P06/fotos/P05_GP18_10Hz.jpeg) | Fotografia original da medição de P05. |
| [fotos/P06_GP18_5Hz.jpeg](BitDogLab_00/Ensaios_P05_P06/fotos/P06_GP18_5Hz.jpeg) | Fotografia original da medição de P06. |

[Voltar ao índice](#índice-comentado-dos-arquivos)

## P01

Pasta `BitDogLab_00/P01`.

| Arquivo | Finalidade |
|---|---|
| [README.md](BitDogLab_00/P01/README.md) | Objetivo, execução e resultado esperado da prática. |
| [exemplo.c](BitDogLab_00/P01/exemplo.c) | Mantém o LED verde aceso após a inicialização. |
| [CMakeLists.txt](BitDogLab_00/P01/CMakeLists.txt) | Ponto de configuração do projeto individual para o CMake. |
| [compilar.cmake](BitDogLab_00/P01/compilar.cmake) | Permite compilar a prática a partir da própria pasta. |
| [firmware.cmake](BitDogLab_00/P01/firmware.cmake) | Declara o executável e os arquivos usados pelo alvo. |
| [pico_sdk_import.cmake](BitDogLab_00/P01/pico_sdk_import.cmake) | Localiza e importa o Pico SDK para a configuração do CMake. |

[Voltar ao índice](#índice-comentado-dos-arquivos)

## P02

Pasta `BitDogLab_00/P02`.

| Arquivo | Finalidade |
|---|---|
| [README.md](BitDogLab_00/P02/README.md) | Objetivo, execução e resultado esperado da prática. |
| [exemplo.c](BitDogLab_00/P02/exemplo.c) | Acende o verde uma vez por um segundo e apaga. |
| [parametros.h](BitDogLab_00/P02/parametros.h) | Reúne constantes simbólicas e explica a escolha dos intervalos. |
| [CMakeLists.txt](BitDogLab_00/P02/CMakeLists.txt) | Ponto de configuração do projeto individual para o CMake. |
| [compilar.cmake](BitDogLab_00/P02/compilar.cmake) | Permite compilar a prática a partir da própria pasta. |
| [firmware.cmake](BitDogLab_00/P02/firmware.cmake) | Declara o executável e os arquivos usados pelo alvo. |
| [pico_sdk_import.cmake](BitDogLab_00/P02/pico_sdk_import.cmake) | Localiza e importa o Pico SDK para a configuração do CMake. |

[Voltar ao índice](#índice-comentado-dos-arquivos)

## P03

Pasta `BitDogLab_00/P03`.

| Arquivo | Finalidade |
|---|---|
| [README.md](BitDogLab_00/P03/README.md) | Objetivo, execução e resultado esperado da prática. |
| [exemplo.c](BitDogLab_00/P03/exemplo.c) | Alterna dois níveis de 500 ms para produzir 1 Hz. |
| [parametros.h](BitDogLab_00/P03/parametros.h) | Reúne constantes simbólicas e explica a escolha dos intervalos. |
| [CMakeLists.txt](BitDogLab_00/P03/CMakeLists.txt) | Ponto de configuração do projeto individual para o CMake. |
| [compilar.cmake](BitDogLab_00/P03/compilar.cmake) | Permite compilar a prática a partir da própria pasta. |
| [firmware.cmake](BitDogLab_00/P03/firmware.cmake) | Declara o executável e os arquivos usados pelo alvo. |
| [pico_sdk_import.cmake](BitDogLab_00/P03/pico_sdk_import.cmake) | Localiza e importa o Pico SDK para a configuração do CMake. |

[Voltar ao índice](#índice-comentado-dos-arquivos)

## P04

Pasta `BitDogLab_00/P04`.

| Arquivo | Finalidade |
|---|---|
| [README.md](BitDogLab_00/P04/README.md) | Objetivo, execução e resultado esperado da prática. |
| [exemplo.c](BitDogLab_00/P04/exemplo.c) | Reutiliza uma função para mostrar três cores em sequência. |
| [parametros.h](BitDogLab_00/P04/parametros.h) | Reúne constantes simbólicas e explica a escolha dos intervalos. |
| [CMakeLists.txt](BitDogLab_00/P04/CMakeLists.txt) | Ponto de configuração do projeto individual para o CMake. |
| [compilar.cmake](BitDogLab_00/P04/compilar.cmake) | Permite compilar a prática a partir da própria pasta. |
| [firmware.cmake](BitDogLab_00/P04/firmware.cmake) | Declara o executável e os arquivos usados pelo alvo. |
| [pico_sdk_import.cmake](BitDogLab_00/P04/pico_sdk_import.cmake) | Localiza e importa o Pico SDK para a configuração do CMake. |

[Voltar ao índice](#índice-comentado-dos-arquivos)

## P05

Pasta `BitDogLab_00/P05`.

| Arquivo | Finalidade |
|---|---|
| [README.md](BitDogLab_00/P05/README.md) | Objetivo, execução e resultado esperado da prática. |
| [exemplo.c](BitDogLab_00/P05/exemplo.c) | Usa uma espera fixa de 50 ms por nível para gerar 10 Hz. |
| [parametros.h](BitDogLab_00/P05/parametros.h) | Reúne constantes simbólicas e explica a escolha dos intervalos. |
| [CMakeLists.txt](BitDogLab_00/P05/CMakeLists.txt) | Ponto de configuração do projeto individual para o CMake. |
| [compilar.cmake](BitDogLab_00/P05/compilar.cmake) | Permite compilar a prática a partir da própria pasta. |
| [firmware.cmake](BitDogLab_00/P05/firmware.cmake) | Declara o executável e os arquivos usados pelo alvo. |
| [pico_sdk_import.cmake](BitDogLab_00/P05/pico_sdk_import.cmake) | Localiza e importa o Pico SDK para a configuração do CMake. |

[Voltar ao índice](#índice-comentado-dos-arquivos)

## P06

Pasta `BitDogLab_00/P06`.

| Arquivo | Finalidade |
|---|---|
| [README.md](BitDogLab_00/P06/README.md) | Objetivo, execução e resultado esperado da prática. |
| [exemplo.c](BitDogLab_00/P06/exemplo.c) | Deriva o meio período de 5 Hz por aritmética inteira. |
| [parametros.h](BitDogLab_00/P06/parametros.h) | Reúne constantes simbólicas e explica a escolha dos intervalos. |
| [CMakeLists.txt](BitDogLab_00/P06/CMakeLists.txt) | Ponto de configuração do projeto individual para o CMake. |
| [compilar.cmake](BitDogLab_00/P06/compilar.cmake) | Permite compilar a prática a partir da própria pasta. |
| [firmware.cmake](BitDogLab_00/P06/firmware.cmake) | Declara o executável e os arquivos usados pelo alvo. |
| [pico_sdk_import.cmake](BitDogLab_00/P06/pico_sdk_import.cmake) | Localiza e importa o Pico SDK para a configuração do CMake. |

[Voltar ao índice](#índice-comentado-dos-arquivos)

## P07

Pasta `BitDogLab_00/P07`.

| Arquivo | Finalidade |
|---|---|
| [README.md](BitDogLab_00/P07/README.md) | Objetivo, execução e resultado esperado da prática. |
| [exemplo.c](BitDogLab_00/P07/exemplo.c) | Seleciona o estado do vermelho conforme o botão A. |
| [parametros.h](BitDogLab_00/P07/parametros.h) | Reúne constantes simbólicas e explica a escolha dos intervalos. |
| [CMakeLists.txt](BitDogLab_00/P07/CMakeLists.txt) | Ponto de configuração do projeto individual para o CMake. |
| [compilar.cmake](BitDogLab_00/P07/compilar.cmake) | Permite compilar a prática a partir da própria pasta. |
| [firmware.cmake](BitDogLab_00/P07/firmware.cmake) | Declara o executável e os arquivos usados pelo alvo. |
| [pico_sdk_import.cmake](BitDogLab_00/P07/pico_sdk_import.cmake) | Localiza e importa o Pico SDK para a configuração do CMake. |

[Voltar ao índice](#índice-comentado-dos-arquivos)

## P08

Pasta `BitDogLab_00/P08`.

| Arquivo | Finalidade |
|---|---|
| [README.md](BitDogLab_00/P08/README.md) | Objetivo, execução e resultado esperado da prática. |
| [exemplo.c](BitDogLab_00/P08/exemplo.c) | Envia a leitura de B ao comando da saída azul. |
| [parametros.h](BitDogLab_00/P08/parametros.h) | Reúne constantes simbólicas e explica a escolha dos intervalos. |
| [CMakeLists.txt](BitDogLab_00/P08/CMakeLists.txt) | Ponto de configuração do projeto individual para o CMake. |
| [compilar.cmake](BitDogLab_00/P08/compilar.cmake) | Permite compilar a prática a partir da própria pasta. |
| [firmware.cmake](BitDogLab_00/P08/firmware.cmake) | Declara o executável e os arquivos usados pelo alvo. |
| [pico_sdk_import.cmake](BitDogLab_00/P08/pico_sdk_import.cmake) | Localiza e importa o Pico SDK para a configuração do CMake. |

[Voltar ao índice](#índice-comentado-dos-arquivos)

## P09

Pasta `BitDogLab_00/P09`.

| Arquivo | Finalidade |
|---|---|
| [README.md](BitDogLab_00/P09/README.md) | Objetivo, execução e resultado esperado da prática. |
| [exemplo.c](BitDogLab_00/P09/exemplo.c) | Inverte a saída a cada 250 ms para obter 2 Hz. |
| [parametros.h](BitDogLab_00/P09/parametros.h) | Reúne constantes simbólicas e explica a escolha dos intervalos. |
| [CMakeLists.txt](BitDogLab_00/P09/CMakeLists.txt) | Ponto de configuração do projeto individual para o CMake. |
| [compilar.cmake](BitDogLab_00/P09/compilar.cmake) | Permite compilar a prática a partir da própria pasta. |
| [firmware.cmake](BitDogLab_00/P09/firmware.cmake) | Declara o executável e os arquivos usados pelo alvo. |
| [pico_sdk_import.cmake](BitDogLab_00/P09/pico_sdk_import.cmake) | Localiza e importa o Pico SDK para a configuração do CMake. |

[Voltar ao índice](#índice-comentado-dos-arquivos)

## P10

Pasta `BitDogLab_00/P10`.

| Arquivo | Finalidade |
|---|---|
| [README.md](BitDogLab_00/P10/README.md) | Objetivo, execução e resultado esperado da prática. |
| [exemplo.c](BitDogLab_00/P10/exemplo.c) | Testa dois prazos independentes para operar a 2 e 5 Hz. |
| [parametros.h](BitDogLab_00/P10/parametros.h) | Reúne constantes simbólicas e explica a escolha dos intervalos. |
| [CMakeLists.txt](BitDogLab_00/P10/CMakeLists.txt) | Ponto de configuração do projeto individual para o CMake. |
| [compilar.cmake](BitDogLab_00/P10/compilar.cmake) | Permite compilar a prática a partir da própria pasta. |
| [firmware.cmake](BitDogLab_00/P10/firmware.cmake) | Declara o executável e os arquivos usados pelo alvo. |
| [pico_sdk_import.cmake](BitDogLab_00/P10/pico_sdk_import.cmake) | Localiza e importa o Pico SDK para a configuração do CMake. |

[Voltar ao índice](#índice-comentado-dos-arquivos)

## E03

Pasta `BitDogLab_00/E03`. O nome do alvo é `E03_V1`.

| Arquivo | Finalidade |
|---|---|
| [README.md](BitDogLab_00/E03/README.md) | Objetivo, execução e resultado esperado da prática. |
| [exemplo.c](BitDogLab_00/E03/exemplo.c) | Inverte o verde e consulta o botão B em atividades distintas. |
| [parametros.h](BitDogLab_00/E03/parametros.h) | Reúne constantes simbólicas e explica a escolha dos intervalos. |
| [CMakeLists.txt](BitDogLab_00/E03/CMakeLists.txt) | Ponto de configuração do projeto individual para o CMake. |
| [compilar.cmake](BitDogLab_00/E03/compilar.cmake) | Permite compilar a prática a partir da própria pasta. |
| [firmware.cmake](BitDogLab_00/E03/firmware.cmake) | Declara o executável e os arquivos usados pelo alvo. |
| [pico_sdk_import.cmake](BitDogLab_00/E03/pico_sdk_import.cmake) | Localiza e importa o Pico SDK para a configuração do CMake. |

[Voltar ao índice](#índice-comentado-dos-arquivos)

## E03_V1_GP18_GP19

Pasta `BitDogLab_00/E03_V1_GP18_GP19`.

| Arquivo | Finalidade |
|---|---|
| [README.md](BitDogLab_00/E03_V1_GP18_GP19/README.md) | Objetivo, execução e resultado esperado da prática. |
| [inc/parametros.h](BitDogLab_00/E03_V1_GP18_GP19/inc/parametros.h) | Reúne constantes simbólicas e explica a escolha dos intervalos. |
| [src/exemplo.c](BitDogLab_00/E03_V1_GP18_GP19/src/exemplo.c) | Inverte o verde e consulta o botão B em atividades distintas. |
| [.gitignore](BitDogLab_00/E03_V1_GP18_GP19/.gitignore) | Exclui artefatos de compilação e arquivos locais do controle de versão. |
| [CMakeLists.txt](BitDogLab_00/E03_V1_GP18_GP19/CMakeLists.txt) | Ponto de configuração do projeto individual para o CMake. |
| [Testes/CMakeLists.txt](BitDogLab_00/E03_V1_GP18_GP19/Testes/CMakeLists.txt) | Configura a compilação e os testes no computador, sem a placa. |
| [Testes/hardware/gpio.h](BitDogLab_00/E03_V1_GP18_GP19/Testes/hardware/gpio.h) | Substitui o acesso físico às GPIOs para o ensaio no computador. |
| [Testes/teste.c](BitDogLab_00/E03_V1_GP18_GP19/Testes/teste.c) | Simula o comportamento do hardware e confere as ações observadas. |
| [ambiente.cmake](BitDogLab_00/E03_V1_GP18_GP19/ambiente.cmake) | Resolve os caminhos do SDK e das ferramentas de compilação. |
| [compilar.cmake](BitDogLab_00/E03_V1_GP18_GP19/compilar.cmake) | Permite compilar a prática a partir da própria pasta. |
| [figuras/E03_V1_Botao_B.png](BitDogLab_00/E03_V1_GP18_GP19/figuras/E03_V1_Botao_B.png) | Simulação do toque de 400 ms, para comparação com a captura. |
| [figuras/E03_V1_Pulso_B.png](BitDogLab_00/E03_V1_GP18_GP19/figuras/E03_V1_Pulso_B.png) | Painel do pulso real de B e da referência de 2 Hz. |
| [firmware.cmake](BitDogLab_00/E03_V1_GP18_GP19/firmware.cmake) | Declara o executável e os arquivos usados pelo alvo. |
| [fotos/E03_V1_Pulso_B_Original.jpeg](BitDogLab_00/E03_V1_GP18_GP19/fotos/E03_V1_Pulso_B_Original.jpeg) | Fotografia original da medição de E03. |
| [inc/botao.h](BitDogLab_00/E03_V1_GP18_GP19/inc/botao.h) | Declara a interface para o botão utilizado na variante. |
| [inc/intervalo.h](BitDogLab_00/E03_V1_GP18_GP19/inc/intervalo.h) | Declara a função que indica se um prazo venceu. |
| [inc/pratica.h](BitDogLab_00/E03_V1_GP18_GP19/inc/pratica.h) | Declara as funções de preparação, execução e atividades de E03. |
| [inc/saidas.h](BitDogLab_00/E03_V1_GP18_GP19/inc/saidas.h) | Define as saídas de LED e de prova e declara as funções de controle. |
| [inc/tempo.h](BitDogLab_00/E03_V1_GP18_GP19/inc/tempo.h) | Declara os serviços de tempo usados pelo programa. |
| [pico_sdk_import.cmake](BitDogLab_00/E03_V1_GP18_GP19/pico_sdk_import.cmake) | Localiza e importa o Pico SDK para a configuração do CMake. |
| [src/botao.c](BitDogLab_00/E03_V1_GP18_GP19/src/botao.c) | Configura a entrada e converte o nível elétrico em estado lógico. |
| [src/inicio.c](BitDogLab_00/E03_V1_GP18_GP19/src/inicio.c) | Contém a função main e inicia a execução da prática. |
| [src/intervalo.c](BitDogLab_00/E03_V1_GP18_GP19/src/intervalo.c) | Verifica o tempo decorrido e atualiza a referência do prazo. |
| [src/saidas.c](BitDogLab_00/E03_V1_GP18_GP19/src/saidas.c) | Inicializa e comanda em conjunto os sinais internos e de medição. |
| [src/tempo.c](BitDogLab_00/E03_V1_GP18_GP19/src/tempo.c) | Encapsula o acesso à temporização do SDK. |
| [src/v1.c](BitDogLab_00/E03_V1_GP18_GP19/src/v1.c) | Executa a atividade principal e a auxiliar em intervalos independentes. |

[Voltar ao índice](#índice-comentado-dos-arquivos)

## P05_GP18

Pasta `BitDogLab_00/P05_GP18`.

| Arquivo | Finalidade |
|---|---|
| [README.md](BitDogLab_00/P05_GP18/README.md) | Objetivo, execução e resultado esperado da prática. |
| [inc/parametros.h](BitDogLab_00/P05_GP18/inc/parametros.h) | Reúne constantes simbólicas e explica a escolha dos intervalos. |
| [src/exemplo.c](BitDogLab_00/P05_GP18/src/exemplo.c) | Usa uma espera fixa de 50 ms por nível para gerar 10 Hz. |
| [.gitignore](BitDogLab_00/P05_GP18/.gitignore) | Exclui artefatos de compilação e arquivos locais do controle de versão. |
| [CMakeLists.txt](BitDogLab_00/P05_GP18/CMakeLists.txt) | Ponto de configuração do projeto individual para o CMake. |
| [Testes/CMakeLists.txt](BitDogLab_00/P05_GP18/Testes/CMakeLists.txt) | Configura a compilação e os testes no computador, sem a placa. |
| [Testes/hardware/gpio.h](BitDogLab_00/P05_GP18/Testes/hardware/gpio.h) | Substitui o acesso físico às GPIOs para o ensaio no computador. |
| [Testes/teste.c](BitDogLab_00/P05_GP18/Testes/teste.c) | Simula o comportamento do hardware e confere as ações observadas. |
| [ambiente.cmake](BitDogLab_00/P05_GP18/ambiente.cmake) | Resolve os caminhos do SDK e das ferramentas de compilação. |
| [compilar.cmake](BitDogLab_00/P05_GP18/compilar.cmake) | Permite compilar a prática a partir da própria pasta. |
| [firmware.cmake](BitDogLab_00/P05_GP18/firmware.cmake) | Declara o executável e os arquivos usados pelo alvo. |
| [inc/experimento.h](BitDogLab_00/P05_GP18/inc/experimento.h) | Declara a função executar da prática. |
| [inc/saidas.h](BitDogLab_00/P05_GP18/inc/saidas.h) | Define as saídas de LED e de prova e declara as funções de controle. |
| [inc/tempo.h](BitDogLab_00/P05_GP18/inc/tempo.h) | Declara os serviços de tempo usados pelo programa. |
| [pico_sdk_import.cmake](BitDogLab_00/P05_GP18/pico_sdk_import.cmake) | Localiza e importa o Pico SDK para a configuração do CMake. |
| [src/inicio.c](BitDogLab_00/P05_GP18/src/inicio.c) | Contém a função main e inicia a execução da prática. |
| [src/saidas.c](BitDogLab_00/P05_GP18/src/saidas.c) | Inicializa e comanda em conjunto os sinais internos e de medição. |
| [src/tempo.c](BitDogLab_00/P05_GP18/src/tempo.c) | Encapsula o acesso à temporização do SDK. |

[Voltar ao índice](#índice-comentado-dos-arquivos)

## P06_GP18

Pasta `BitDogLab_00/P06_GP18`.

| Arquivo | Finalidade |
|---|---|
| [README.md](BitDogLab_00/P06_GP18/README.md) | Objetivo, execução e resultado esperado da prática. |
| [inc/parametros.h](BitDogLab_00/P06_GP18/inc/parametros.h) | Reúne constantes simbólicas e explica a escolha dos intervalos. |
| [src/exemplo.c](BitDogLab_00/P06_GP18/src/exemplo.c) | Deriva o meio período de 5 Hz por aritmética inteira. |
| [.gitignore](BitDogLab_00/P06_GP18/.gitignore) | Exclui artefatos de compilação e arquivos locais do controle de versão. |
| [CMakeLists.txt](BitDogLab_00/P06_GP18/CMakeLists.txt) | Ponto de configuração do projeto individual para o CMake. |
| [Testes/CMakeLists.txt](BitDogLab_00/P06_GP18/Testes/CMakeLists.txt) | Configura a compilação e os testes no computador, sem a placa. |
| [Testes/hardware/gpio.h](BitDogLab_00/P06_GP18/Testes/hardware/gpio.h) | Substitui o acesso físico às GPIOs para o ensaio no computador. |
| [Testes/teste.c](BitDogLab_00/P06_GP18/Testes/teste.c) | Simula o comportamento do hardware e confere as ações observadas. |
| [ambiente.cmake](BitDogLab_00/P06_GP18/ambiente.cmake) | Resolve os caminhos do SDK e das ferramentas de compilação. |
| [compilar.cmake](BitDogLab_00/P06_GP18/compilar.cmake) | Permite compilar a prática a partir da própria pasta. |
| [firmware.cmake](BitDogLab_00/P06_GP18/firmware.cmake) | Declara o executável e os arquivos usados pelo alvo. |
| [inc/experimento.h](BitDogLab_00/P06_GP18/inc/experimento.h) | Declara a função executar da prática. |
| [inc/saidas.h](BitDogLab_00/P06_GP18/inc/saidas.h) | Define as saídas de LED e de prova e declara as funções de controle. |
| [inc/tempo.h](BitDogLab_00/P06_GP18/inc/tempo.h) | Declara os serviços de tempo usados pelo programa. |
| [pico_sdk_import.cmake](BitDogLab_00/P06_GP18/pico_sdk_import.cmake) | Localiza e importa o Pico SDK para a configuração do CMake. |
| [src/inicio.c](BitDogLab_00/P06_GP18/src/inicio.c) | Contém a função main e inicia a execução da prática. |
| [src/saidas.c](BitDogLab_00/P06_GP18/src/saidas.c) | Inicializa e comanda em conjunto os sinais internos e de medição. |
| [src/tempo.c](BitDogLab_00/P06_GP18/src/tempo.c) | Encapsula o acesso à temporização do SDK. |

[Voltar ao índice](#índice-comentado-dos-arquivos)

## P07_GP18

Pasta `BitDogLab_00/P07_GP18`.

| Arquivo | Finalidade |
|---|---|
| [README.md](BitDogLab_00/P07_GP18/README.md) | Objetivo, execução e resultado esperado da prática. |
| [inc/parametros.h](BitDogLab_00/P07_GP18/inc/parametros.h) | Reúne constantes simbólicas e explica a escolha dos intervalos. |
| [src/exemplo.c](BitDogLab_00/P07_GP18/src/exemplo.c) | Seleciona o estado do vermelho conforme o botão A. |
| [.gitignore](BitDogLab_00/P07_GP18/.gitignore) | Exclui artefatos de compilação e arquivos locais do controle de versão. |
| [CMakeLists.txt](BitDogLab_00/P07_GP18/CMakeLists.txt) | Ponto de configuração do projeto individual para o CMake. |
| [Testes/CMakeLists.txt](BitDogLab_00/P07_GP18/Testes/CMakeLists.txt) | Configura a compilação e os testes no computador, sem a placa. |
| [Testes/hardware/gpio.h](BitDogLab_00/P07_GP18/Testes/hardware/gpio.h) | Substitui o acesso físico às GPIOs para o ensaio no computador. |
| [Testes/teste.c](BitDogLab_00/P07_GP18/Testes/teste.c) | Simula o comportamento do hardware e confere as ações observadas. |
| [ambiente.cmake](BitDogLab_00/P07_GP18/ambiente.cmake) | Resolve os caminhos do SDK e das ferramentas de compilação. |
| [compilar.cmake](BitDogLab_00/P07_GP18/compilar.cmake) | Permite compilar a prática a partir da própria pasta. |
| [figuras/P07_GP18_Osciloscopio.png](BitDogLab_00/P07_GP18/figuras/P07_GP18_Osciloscopio.png) | Painel anotado da medição de P07. |
| [firmware.cmake](BitDogLab_00/P07_GP18/firmware.cmake) | Declara o executável e os arquivos usados pelo alvo. |
| [fotos/P07_GP18_Botao_A.jpeg](BitDogLab_00/P07_GP18/fotos/P07_GP18_Botao_A.jpeg) | Fotografia original da medição de P07. |
| [inc/botao.h](BitDogLab_00/P07_GP18/inc/botao.h) | Declara a interface para o botão utilizado na variante. |
| [inc/experimento.h](BitDogLab_00/P07_GP18/inc/experimento.h) | Declara a função executar da prática. |
| [inc/saidas.h](BitDogLab_00/P07_GP18/inc/saidas.h) | Define as saídas de LED e de prova e declara as funções de controle. |
| [inc/tempo.h](BitDogLab_00/P07_GP18/inc/tempo.h) | Declara os serviços de tempo usados pelo programa. |
| [pico_sdk_import.cmake](BitDogLab_00/P07_GP18/pico_sdk_import.cmake) | Localiza e importa o Pico SDK para a configuração do CMake. |
| [src/botao.c](BitDogLab_00/P07_GP18/src/botao.c) | Configura a entrada e converte o nível elétrico em estado lógico. |
| [src/inicio.c](BitDogLab_00/P07_GP18/src/inicio.c) | Contém a função main e inicia a execução da prática. |
| [src/saidas.c](BitDogLab_00/P07_GP18/src/saidas.c) | Inicializa e comanda em conjunto os sinais internos e de medição. |
| [src/tempo.c](BitDogLab_00/P07_GP18/src/tempo.c) | Encapsula o acesso à temporização do SDK. |

[Voltar ao índice](#índice-comentado-dos-arquivos)

## P08_GP18

Pasta `BitDogLab_00/P08_GP18`.

| Arquivo | Finalidade |
|---|---|
| [README.md](BitDogLab_00/P08_GP18/README.md) | Objetivo, execução e resultado esperado da prática. |
| [inc/parametros.h](BitDogLab_00/P08_GP18/inc/parametros.h) | Reúne constantes simbólicas e explica a escolha dos intervalos. |
| [src/exemplo.c](BitDogLab_00/P08_GP18/src/exemplo.c) | Envia a leitura de B ao comando da saída azul. |
| [.gitignore](BitDogLab_00/P08_GP18/.gitignore) | Exclui artefatos de compilação e arquivos locais do controle de versão. |
| [CMakeLists.txt](BitDogLab_00/P08_GP18/CMakeLists.txt) | Ponto de configuração do projeto individual para o CMake. |
| [Testes/CMakeLists.txt](BitDogLab_00/P08_GP18/Testes/CMakeLists.txt) | Configura a compilação e os testes no computador, sem a placa. |
| [Testes/hardware/gpio.h](BitDogLab_00/P08_GP18/Testes/hardware/gpio.h) | Substitui o acesso físico às GPIOs para o ensaio no computador. |
| [Testes/teste.c](BitDogLab_00/P08_GP18/Testes/teste.c) | Simula o comportamento do hardware e confere as ações observadas. |
| [ambiente.cmake](BitDogLab_00/P08_GP18/ambiente.cmake) | Resolve os caminhos do SDK e das ferramentas de compilação. |
| [compilar.cmake](BitDogLab_00/P08_GP18/compilar.cmake) | Permite compilar a prática a partir da própria pasta. |
| [figuras/P08_GP18_Osciloscopio.png](BitDogLab_00/P08_GP18/figuras/P08_GP18_Osciloscopio.png) | Painel anotado da medição de P08. |
| [firmware.cmake](BitDogLab_00/P08_GP18/firmware.cmake) | Declara o executável e os arquivos usados pelo alvo. |
| [fotos/P08_GP18_Botao_B.jpeg](BitDogLab_00/P08_GP18/fotos/P08_GP18_Botao_B.jpeg) | Fotografia original da medição de P08. |
| [inc/botao.h](BitDogLab_00/P08_GP18/inc/botao.h) | Declara a interface para o botão utilizado na variante. |
| [inc/experimento.h](BitDogLab_00/P08_GP18/inc/experimento.h) | Declara a função executar da prática. |
| [inc/saidas.h](BitDogLab_00/P08_GP18/inc/saidas.h) | Define as saídas de LED e de prova e declara as funções de controle. |
| [inc/tempo.h](BitDogLab_00/P08_GP18/inc/tempo.h) | Declara os serviços de tempo usados pelo programa. |
| [pico_sdk_import.cmake](BitDogLab_00/P08_GP18/pico_sdk_import.cmake) | Localiza e importa o Pico SDK para a configuração do CMake. |
| [src/botao.c](BitDogLab_00/P08_GP18/src/botao.c) | Configura a entrada e converte o nível elétrico em estado lógico. |
| [src/inicio.c](BitDogLab_00/P08_GP18/src/inicio.c) | Contém a função main e inicia a execução da prática. |
| [src/saidas.c](BitDogLab_00/P08_GP18/src/saidas.c) | Inicializa e comanda em conjunto os sinais internos e de medição. |
| [src/tempo.c](BitDogLab_00/P08_GP18/src/tempo.c) | Encapsula o acesso à temporização do SDK. |

[Voltar ao índice](#índice-comentado-dos-arquivos)

## P09_GP18

Pasta `BitDogLab_00/P09_GP18`.

| Arquivo | Finalidade |
|---|---|
| [README.md](BitDogLab_00/P09_GP18/README.md) | Objetivo, execução e resultado esperado da prática. |
| [inc/parametros.h](BitDogLab_00/P09_GP18/inc/parametros.h) | Reúne constantes simbólicas e explica a escolha dos intervalos. |
| [src/exemplo.c](BitDogLab_00/P09_GP18/src/exemplo.c) | Inverte a saída a cada 250 ms para obter 2 Hz. |
| [.gitignore](BitDogLab_00/P09_GP18/.gitignore) | Exclui artefatos de compilação e arquivos locais do controle de versão. |
| [CMakeLists.txt](BitDogLab_00/P09_GP18/CMakeLists.txt) | Ponto de configuração do projeto individual para o CMake. |
| [Testes/CMakeLists.txt](BitDogLab_00/P09_GP18/Testes/CMakeLists.txt) | Configura a compilação e os testes no computador, sem a placa. |
| [Testes/hardware/gpio.h](BitDogLab_00/P09_GP18/Testes/hardware/gpio.h) | Substitui o acesso físico às GPIOs para o ensaio no computador. |
| [Testes/teste.c](BitDogLab_00/P09_GP18/Testes/teste.c) | Simula o comportamento do hardware e confere as ações observadas. |
| [ambiente.cmake](BitDogLab_00/P09_GP18/ambiente.cmake) | Resolve os caminhos do SDK e das ferramentas de compilação. |
| [compilar.cmake](BitDogLab_00/P09_GP18/compilar.cmake) | Permite compilar a prática a partir da própria pasta. |
| [figuras/P09_GP18_Osciloscopio.png](BitDogLab_00/P09_GP18/figuras/P09_GP18_Osciloscopio.png) | Painel anotado da medição de P09. |
| [firmware.cmake](BitDogLab_00/P09_GP18/firmware.cmake) | Declara o executável e os arquivos usados pelo alvo. |
| [fotos/IMG_1921.jpeg](BitDogLab_00/P09_GP18/fotos/IMG_1921.jpeg) | Registro original de P09, com 2 Hz e período de 500 ms. |
| [inc/experimento.h](BitDogLab_00/P09_GP18/inc/experimento.h) | Declara a função executar da prática. |
| [inc/saidas.h](BitDogLab_00/P09_GP18/inc/saidas.h) | Define as saídas de LED e de prova e declara as funções de controle. |
| [inc/tempo.h](BitDogLab_00/P09_GP18/inc/tempo.h) | Declara os serviços de tempo usados pelo programa. |
| [pico_sdk_import.cmake](BitDogLab_00/P09_GP18/pico_sdk_import.cmake) | Localiza e importa o Pico SDK para a configuração do CMake. |
| [src/inicio.c](BitDogLab_00/P09_GP18/src/inicio.c) | Contém a função main e inicia a execução da prática. |
| [src/saidas.c](BitDogLab_00/P09_GP18/src/saidas.c) | Inicializa e comanda em conjunto os sinais internos e de medição. |
| [src/tempo.c](BitDogLab_00/P09_GP18/src/tempo.c) | Encapsula o acesso à temporização do SDK. |

[Voltar ao índice](#índice-comentado-dos-arquivos)

## P10_GP18_GP19

Pasta `BitDogLab_00/P10_GP18_GP19`.

| Arquivo | Finalidade |
|---|---|
| [README.md](BitDogLab_00/P10_GP18_GP19/README.md) | Objetivo, execução e resultado esperado da prática. |
| [inc/parametros.h](BitDogLab_00/P10_GP18_GP19/inc/parametros.h) | Reúne constantes simbólicas e explica a escolha dos intervalos. |
| [src/exemplo.c](BitDogLab_00/P10_GP18_GP19/src/exemplo.c) | Testa dois prazos independentes para operar a 2 e 5 Hz. |
| [.gitignore](BitDogLab_00/P10_GP18_GP19/.gitignore) | Exclui artefatos de compilação e arquivos locais do controle de versão. |
| [CMakeLists.txt](BitDogLab_00/P10_GP18_GP19/CMakeLists.txt) | Ponto de configuração do projeto individual para o CMake. |
| [Testes/CMakeLists.txt](BitDogLab_00/P10_GP18_GP19/Testes/CMakeLists.txt) | Configura a compilação e os testes no computador, sem a placa. |
| [Testes/hardware/gpio.h](BitDogLab_00/P10_GP18_GP19/Testes/hardware/gpio.h) | Substitui o acesso físico às GPIOs para o ensaio no computador. |
| [Testes/teste.c](BitDogLab_00/P10_GP18_GP19/Testes/teste.c) | Simula o comportamento do hardware e confere as ações observadas. |
| [ambiente.cmake](BitDogLab_00/P10_GP18_GP19/ambiente.cmake) | Resolve os caminhos do SDK e das ferramentas de compilação. |
| [compilar.cmake](BitDogLab_00/P10_GP18_GP19/compilar.cmake) | Permite compilar a prática a partir da própria pasta. |
| [figuras/P10_Dois_Ritmos.png](BitDogLab_00/P10_GP18_GP19/figuras/P10_Dois_Ritmos.png) | Diagrama temporal previsto para as duas frequências. |
| [figuras/P10_GP18_GP19_Osciloscopio.png](BitDogLab_00/P10_GP18_GP19/figuras/P10_GP18_GP19_Osciloscopio.png) | Painel da primeira captura, com as medições do canal 1. |
| [figuras/P10_Medicoes_CH1_CH2.png](BitDogLab_00/P10_GP18_GP19/figuras/P10_Medicoes_CH1_CH2.png) | Painel da segunda captura com os períodos dos dois canais. |
| [firmware.cmake](BitDogLab_00/P10_GP18_GP19/firmware.cmake) | Declara o executável e os arquivos usados pelo alvo. |
| [fotos/P10_GP18_GP19_Original.jpeg](BitDogLab_00/P10_GP18_GP19/fotos/P10_GP18_GP19_Original.jpeg) | Fotografia original da medição de P10. |
| [fotos/P10_Medicoes_CH1_CH2_Original.jpeg](BitDogLab_00/P10_GP18_GP19/fotos/P10_Medicoes_CH1_CH2_Original.jpeg) | Fotografia original da medição de P10. |
| [inc/experimento.h](BitDogLab_00/P10_GP18_GP19/inc/experimento.h) | Declara a função executar da prática. |
| [inc/intervalo.h](BitDogLab_00/P10_GP18_GP19/inc/intervalo.h) | Declara a função que indica se um prazo venceu. |
| [inc/saidas.h](BitDogLab_00/P10_GP18_GP19/inc/saidas.h) | Define as saídas de LED e de prova e declara as funções de controle. |
| [inc/tempo.h](BitDogLab_00/P10_GP18_GP19/inc/tempo.h) | Declara os serviços de tempo usados pelo programa. |
| [pico_sdk_import.cmake](BitDogLab_00/P10_GP18_GP19/pico_sdk_import.cmake) | Localiza e importa o Pico SDK para a configuração do CMake. |
| [src/inicio.c](BitDogLab_00/P10_GP18_GP19/src/inicio.c) | Contém a função main e inicia a execução da prática. |
| [src/intervalo.c](BitDogLab_00/P10_GP18_GP19/src/intervalo.c) | Verifica o tempo decorrido e atualiza a referência do prazo. |
| [src/saidas.c](BitDogLab_00/P10_GP18_GP19/src/saidas.c) | Inicializa e comanda em conjunto os sinais internos e de medição. |
| [src/tempo.c](BitDogLab_00/P10_GP18_GP19/src/tempo.c) | Encapsula o acesso à temporização do SDK. |

[Voltar ao índice](#índice-comentado-dos-arquivos)
