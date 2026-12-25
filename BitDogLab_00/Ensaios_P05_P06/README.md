# P05 e P06 • Do LED à medição no osciloscópio

**BitDogLab V5.3.1 · Pico W · RP2040 · C11 · um núcleo · sem FreeRTOS**

Para entender o código, compare uma mudança por vez. Primeiro compare P05 com P05_GP18 para ver como o mesmo sinal chega ao conector de expansão. Depois compare P05_GP18 com P06_GP18 para ver como a frequência muda sem trocar a ponta de prova de lugar.

## Qual programa usar?

| Programa | O que o código define | Saídas que alternam | Tempo alto / baixo | Período | Frequência nominal |
|---|---|---|---|---|---|
| P05 | Meio período de 50 ms | GP11 | 50 / 50 ms | 100 ms | 10 Hz |
| P05_GP18 | Meio período de 50 ms | GP11 e GP18 | 50 / 50 ms | 100 ms | 10 Hz |
| P06 | Frequência de 5 Hz | GP11 | 100 / 100 ms | 200 ms | 5 Hz |
| P06_GP18 | Frequência de 5 Hz | GP11 e GP18 | 100 / 100 ms | 200 ms | 5 Hz |

## O que muda com o sufixo GP18?

O GP11 aciona o canal verde do LED RGB central. Ele fica fora do conector de expansão IDC. Para observar a temporização pelo conector, as variantes também geram o sinal no GP18. São duas saídas independentes. Mantenha-as separadas, sem jumper entre elas.

| Parte do programa | P05 e P06 | Variantes com GP18 |
|---|---|---|
| Inicialização | `placa_iniciar()` prepara os LEDs e botões do módulo. | `saidas_iniciar()` prepara GP11 e GP18 em nível baixo antes de habilitar as saídas. |
| Comando em nível alto | `led_definir(LED_VERDE, true)` | `saidas_definir(true)` |
| Acesso ao hardware | `Bibliotecas/src/placa.c` escreve em uma GPIO com `gpio_put()`. | `src/saidas.c` usa `gpio_put_masked()` para atualizar duas GPIOs na mesma escrita. |
| Organização | Projetos do módulo com bibliotecas compartilhadas. | Cada variante é um projeto independente com pastas `inc` e `src` e seu próprio diretório `build`. |

Em `src/saidas.c`, a máscara seleciona os bits correspondentes a GP11 e GP18. O parâmetro `alto` determina o valor que será escrito nos dois bits.

```c
void saidas_definir(bool alto)
{
    // Uma escrita no periférico SIO muda os dois bits no mesmo comando.
    // Os demais GPIOs ficam fora da máscara.
    gpio_put_masked(MASCARA_SAIDAS, alto ? MASCARA_SAIDAS : 0u);
}
```

Medir o GP18 permite conferir o tempo durante o qual o programa comanda o LED. A tensão medida pertence ao GP18. Para investigar eletricamente o circuito do LED, seria preciso medir o próprio GP11.

## Por que o período dobra?

**P05** usa `enum { MEIO_PERIODO_MS = 50 };`. A função local `manter_nivel()` reúne a escrita e a espera. Duas chamadas, uma com `true` e outra com `false`, completam o ciclo de 100 ms.

**P06** define `FREQUENCIA_HZ = 5` e calcula o intervalo em `parametros.h`. A função `executar()` mostra explicitamente as duas escritas e as duas esperas. A duração de cada intervalo determina a frequência nominal. O tempo de execução das instruções também contribui para o período real.

```c
enum {
    MS_POR_SEGUNDO = 1000,  // Converte o período em segundos para milissegundos.
    FREQUENCIA_HZ = 5,
    NIVEIS_POR_CICLO = 2,   // Um intervalo em nível alto e outro em nível baixo.
    INVERSOES_POR_S = NIVEIS_POR_CICLO * FREQUENCIA_HZ,
    MEIO_PERIODO_MS = MS_POR_SEGUNDO / INVERSOES_POR_S
};
```

O compilador calcula 1.000 ÷ (2 × 5) = **100 ms por nível**. O ciclo completo dura 200 ms. A razão cíclica nominal permanece em 50% porque os dois intervalos são iguais. As constantes de enumeração dispensam variáveis de cálculo no laço. As verificações `_Static_assert` exigem uma espera positiva e inteira em milissegundos, evitando arredondamento silencioso.

## Comparar na bancada

Use o CH1 no GP18 com referência no GND já identificado. Confira se a ponta e o canal estão ajustados para a mesma atenuação. Comece com 1 V/div, acoplamento CC e disparo por borda de subida no CH1 a 1,65 V.

1. Mantenha **20 ms/div** ao trocar o P05_GP18 pelo P06_GP18. O primeiro ocupa cinco divisões por ciclo. O segundo ocupa dez.
2. Para enxergar mais de um ciclo do P06_GP18, ajuste **50 ms/div**. Entre duas subidas consecutivas conte quatro divisões. Multiplique 4 por 50 ms para obter 200 ms.
3. Meça os tempos alto e baixo. Calcule a frequência por `1000 / período_em_ms` e a razão cíclica por `100 × tempo_alto / período`.

## Resultados de bancada no GP18

As duas fotos mostram o canal 1 do Agilent InfiniiVision DSO-X 2012A em 1 V/div. Leia a frequência em **Freq(1)** e a tensão máxima em **Máx(1)**. Para conferir o período, conte as divisões entre duas bordas de mesma direção e multiplique pela escala horizontal de cada captura.

| Programa | Freq(1) | Máx(1) | Divisões por período | Escala horizontal | Período pela grade |
|---|---:|---:|---:|---:|---:|
| P05_GP18 | 10,000 Hz | 3,30 V | 5 | 20 ms/div | 100 ms |
| P06_GP18 | 5,000 Hz | 3,28 V | 4 | 50 ms/div | 200 ms |

### P05 · Cinco divisões de 20 ms

[![P05 no GP18. O CH1 mostra 10 Hz e máxima de 3,30 V. Cinco divisões de 20 ms dão 100 ms por ciclo.](figuras/P05_GP18_Osciloscopio.png)](figuras/P05_GP18_Osciloscopio.png)

[Ver a fotografia original do P05](fotos/P05_GP18_10Hz.jpeg)

### P06 · Quatro divisões de 50 ms

[![P06 no GP18. O CH1 mostra 5 Hz e máxima de 3,28 V. Quatro divisões de 50 ms dão 200 ms por ciclo.](figuras/P06_GP18_Osciloscopio.png)](figuras/P06_GP18_Osciloscopio.png)

[Ver a fotografia original do P06](fotos/P06_GP18_5Hz.jpeg)

As duas figuras ampliam a grade e a área de medições das fotos. O enquadramento, a perspectiva e o contraste foram ajustados para leitura. Os traços e os números vêm do visor fotografado. Os cálculos ao lado da grade são anotações didáticas.

### Comparação das duas capturas

**Por que o ciclo do P06 parece mais estreito na foto se dura o dobro?** A escala horizontal mudou. No P05, cinco divisões de 20 ms representam 100 ms. No P06, quatro divisões de 50 ms representam 200 ms. A mesma conclusão vem da frequência indicada pelo instrumento. A passagem de 10 Hz para 5 Hz dobra o período.

| Estimativa pela grade | P05_GP18 | P06_GP18 |
|---|---:|---:|
| Tempo em nível alto | ≈ 50 ms | ≈ 100 ms |
| Tempo em nível baixo | ≈ 50 ms | ≈ 100 ms |
| Razão cíclica | ≈ 50% | ≈ 50% |

No P06, o nível alto ocupa duas das quatro divisões do ciclo. Portanto, a razão cíclica estimada é 2 ÷ 4 × 100% = 50%. As fotos registram diretamente frequência e tensão máxima. Para quantificar a razão cíclica com mais precisão, use uma medição específica do instrumento.

Os quatro programas passaram nos testes de lógica em computador. As duas variantes com GP18 também foram conferidas em bancada. As frequências observadas correspondem aos valores nominais. As leituras de tensão máxima diferem em 20 mV entre as capturas. Esses dois registros, por si sós, não permitem atribuir a diferença à mudança de frequência.

## Compilar cada variante no VS Code

Para os exemplos originais, na raiz de `BitDogLab_00`, execute `cmake -DALVO=P05 -P Ferramentas/compilar.cmake` ou use `-DALVO=P06`. Para as variantes, abra a pasta correspondente e execute `cmake -P .\compilar.cmake`. Observe o nome do ELF antes de gravar. Abaixo está o exemplo do P06_GP18 no PowerShell, partindo da raiz do módulo.

```powershell
Set-Location .\P06_GP18
cmake -P .\compilar.cmake
```

Após a compilação bem-sucedida, com a placa em BOOTSEL e a variável `$picotool` definida conforme o [guia do módulo](../COMO_COMPILAR_E_EXECUTAR.md#6-compilar-pelo-powershell), grave o programa.

```powershell
& $picotool load -v -x .\build\P06_GP18.elf
```

**Experimento adicional.** Em uma cópia do P06_GP18, altere somente `FREQUENCIA_HZ` de 5 para 10 em `inc/parametros.h`. Antes de compilar, preveja a distância entre duas bordas de subida. Com 20 ms/div, o resultado esperado é o mesmo do P05_GP18, cinco divisões. O teste de lógica original do P06 verifica o valor padrão de 5 Hz.
