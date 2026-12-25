# E03 • Blink parametrizado, versão V1

[Aplicação em C](exemplo.c) · [Parâmetros](parametros.h) · [Execução](../Bibliotecas/execucao/v1.c) · [Guia](../README.md)

## Compilar e gravar

<!-- INICIO-LOCAL -->
**Previsão para E03_V1** — O verde pisca a 2 Hz e o botão B comanda o azul. A leitura ocorre a cada 10 ms.

Abra o [código da prática](exemplo.c) e confira os módulos utilizados em [firmware.cmake](firmware.cmake). Esta prática usa C11, um núcleo e o Pico SDK 2.1.1.

- **Extensão Raspberry Pi Pico** — Em **Import Pico Project**, selecione a pasta deste exemplo, onde estão `CMakeLists.txt` e `pico_sdk_import.cmake`. Escolha Pico W (`pico_w`) e SDK 2.1.1. Use **Compile Project**. Com a placa em BOOTSEL, use **Run Project (USB)** da extensão Pico.
- **PowerShell** — Na mesma pasta, execute `cmake -P .\compilar.cmake`. Só avance se aparecer `UF2 pronto em`. O programa compilado fica em `build\E03_V1.elf` e `build\E03_V1.uf2`.

Para gravar pelo terminal, conecte apenas a placa em teste, segurando BOOTSEL ao ligar o USB. Solte BOOTSEL e confira a identificação do RP2040. Se o picotool estiver no PATH, use `picotool info -d` e depois `picotool load -v -x .\build\E03_V1.elf`. Com a variável `$picotool` já definida, use `& $picotool` em lugar de `picotool`. Se aparecer a unidade RPI-RP2, outra opção é copiar somente o UF2 gerado para ela. Cada gravação substitui o programa anterior.
<!-- FIM-LOCAL -->

**Pelo módulo completo** — Na raiz de `BitDogLab_00`, use **Ctrl+Shift+B** e escolha **E03_V1** ou execute o comando abaixo. Nessa modalidade o arquivo vai para a pasta `build` da raiz.

```powershell
cmake -DALVO=E03_V1 -P .\Ferramentas\compilar.cmake
```

[Guia dos dois modos e gravação USB](../COMO_COMPILAR_E_EXECUTAR.md) · [Ficha de conferência](../CONFERENCIA.md)

## Previsão

Este é o exemplo de referência do curso. Ele permanece separado das práticas P01 a P10 do módulo introdutório. A rotina principal inverte o verde a cada 250 ms. A auxiliar verifica B a cada 10 ms e ajusta o azul. Enquanto B estiver pressionado, verifique se o período do verde continua próximo de 500 ms.

## Medição em dois canais

Para utilizar a montagem do P10 sem alterar este programa, abra a [variante E03_V1_GP18_GP19](../E03_V1_GP18_GP19/README.md). GP18 reproduz o verde e GP19 reproduz o comando do azul após a leitura de B. O alvo original continua disponível como E03_V1.
