# Fontes e créditos

[Início](README.md) · [Módulo 00](BitDogLab_00/README.md)

## Material didático

O curso reúne roteiros, aplicações em C, testes e registros de bancada da BitDogLab V5.3.1. A fotografia da placa acompanha a [aula 00.02](BitDogLab_00/Aulas/Aula_00_02.pdf). As fotos do Agilent InfiniiVision DSO-X 2012A são registros das práticas. Os painéis trazem ampliações e anotações dessas imagens. Os gráficos calculados estão identificados nos respectivos roteiros.

## Referências técnicas

| Assunto | Documentação |
|---|---|
| Conector de expansão | [Equipe BitDogLab, item 11 da especificação disponível](https://github.com/BitDogLab/BitDogLab/blob/main/doc/Bitdoglab%20V6/README.md) |
| Pinos da Pico W | [Raspberry Pi, pinout](https://datasheets.raspberrypi.com/picow/PicoW-A4-Pinout.pdf) |
| Microcontrolador | [Raspberry Pi, RP2040 Datasheet](https://datasheets.raspberrypi.com/rp2040/rp2040-datasheet.pdf) |
| GPIO, máscaras e relógio | [Pico SDK 2.1.1](https://github.com/raspberrypi/pico-sdk/tree/2.1.1) e [referência do SDK](https://www.raspberrypi.com/documentation/pico-sdk/) |
| Desenvolvimento | [VS Code](https://code.visualstudio.com/), [extensão Raspberry Pi Pico](https://github.com/raspberrypi/pico-vscode) e [picotool](https://github.com/raspberrypi/picotool) |
| Osciloscópio | [Manual Keysight 2000 série X em português, cap. 14](https://www.keysight.com/br/pt/assets/9018-03426/user-manuals/9018-03426.pdf#page=208) e [conexão das pontas](https://www.keysight.com/used/us/en/knowledge/guides/how-to-connect-an-oscilloscope-to-a-circuit) |

## Unidade 01.00 · Configuração da BitDogLab no VS Code

[Iniciar a unidade](01_00/README.md) · [Guia de bancada](01_00/GUIA.md) · [Avisos do Pico SDK](01_00/Pico_SDK.txt)

| Assunto | Referências |
|---|---|
| Editor | [Perfis do VS Code](https://code.visualstudio.com/docs/configure/profiles) · [C/C++](https://marketplace.visualstudio.com/items?itemName=ms-vscode.cpptools) · [Raspberry Pi Pico](https://marketplace.visualstudio.com/items?itemName=raspberry-pi.raspberry-pi-pico) |
| Compilação | [CMake](https://cmake.org/cmake/help/v3.31/manual/cmake.1.html) · [Ninja](https://ninja-build.org/manual.html) · [Arm GNU Toolchain](https://developer.arm.com/downloads/-/arm-gnu-toolchain-downloads) |
| Pico SDK | [Versão 2.1.1](https://github.com/raspberrypi/pico-sdk/releases/tag/2.1.1) · [Versão 2.3.1](https://github.com/raspberrypi/pico-sdk/releases/tag/2.3.1) |
| Gravação e comparação | [picotool](https://github.com/raspberrypi/picotool) · [fc.exe](https://learn.microsoft.com/pt-br/windows-server/administration/windows-commands/fc) |

Em 27/12/2026, os três projetos executaram a sequência RGB na BitDogLab V5.3.1. O [diagrama](01_00/Ciclo_RGB_BitDogLab.png) mostra os tempos nominais do programa.

## Componentes externos

Os arquivos `pico_sdk_import.cmake` preservam os avisos da Raspberry Pi. Consulte os textos distribuídos com o [Pico SDK](Terceiros/Pico_SDK.txt) e as [ferramentas GCC e Newlib](Terceiros/GCC_Newlib.txt). O usuário instala o SDK e o compilador separadamente. Os avisos de terceiros se aplicam aos respectivos componentes.

Esta edição não atribui uma licença de distribuição ao material autoral do curso. Para dúvidas sobre reutilização, consulte o responsável pelo repositório.
