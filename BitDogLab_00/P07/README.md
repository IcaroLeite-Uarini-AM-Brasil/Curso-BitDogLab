# P07 • Ler o botão A

[Aplicação em C](exemplo.c) · [Constantes](parametros.h) · [Guia geral](../README.md)

## Compilar e gravar

<!-- INICIO-LOCAL -->
**Previsão para P07** — O botão A aciona o vermelho enquanto permanece pressionado.

Abra o [código da prática](exemplo.c) e confira os módulos utilizados em [firmware.cmake](firmware.cmake). Esta prática usa C11, um núcleo e o Pico SDK 2.1.1.

- **Extensão Raspberry Pi Pico** — Em **Import Pico Project**, selecione a pasta deste exemplo, onde estão `CMakeLists.txt` e `pico_sdk_import.cmake`. Escolha Pico W (`pico_w`) e SDK 2.1.1. Use **Compile Project**. Com a placa em BOOTSEL, use **Run Project (USB)** da extensão Pico.
- **PowerShell** — Na mesma pasta, execute `cmake -P .\compilar.cmake`. Só avance se aparecer `UF2 pronto em`. O programa compilado fica em `build\P07.elf` e `build\P07.uf2`.

Para gravar pelo terminal, conecte apenas a placa em teste, segurando BOOTSEL ao ligar o USB. Solte BOOTSEL e confira a identificação do RP2040. Se o picotool estiver no PATH, use `picotool info -d` e depois `picotool load -v -x .\build\P07.elf`. Com a variável `$picotool` já definida, use `& $picotool` em lugar de `picotool`. Se aparecer a unidade RPI-RP2, outra opção é copiar somente o UF2 gerado para ela. Cada gravação substitui o programa anterior.
<!-- FIM-LOCAL -->

**Pelo módulo completo** — Na raiz de `BitDogLab_00`, use **Ctrl+Shift+B** e escolha **P07** ou execute o comando abaixo. Nessa modalidade o arquivo vai para a pasta `build` da raiz.

```powershell
cmake -DALVO=P07 -P .\Ferramentas\compilar.cmake
```

[Guia dos dois modos e gravação USB](../COMO_COMPILAR_E_EXECUTAR.md) · [Ficha de conferência](../CONFERENCIA.md)

O exemplo P07 permanece sem saída adicional no GP18. Para acessar o sinal pelo conector de expansão, escolha [P07_GP18](../P07_GP18/README.md).

## Previsão

O vermelho acende enquanto A está pressionado. O driver converte o nível baixo em verdadeiro.

## Observe e explique

Pressione e solte A. Qual é a leitura elétrica em cada situação e como a função pressionado() a interpreta?

## Registro

| Previsão | Observação | Explicação |
|---|---|---|
| | | |
