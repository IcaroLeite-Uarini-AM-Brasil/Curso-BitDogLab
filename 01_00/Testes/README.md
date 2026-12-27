# Conferência do programa no computador

Este ensaio opcional usa um compilador C nativo com um relógio e saídas simuladas. O diretório Testes fica fora de cada projeto e não participa da compilação para a placa. O modelo confere a ordem das cores, a inicialização das saídas, a duração solicitada e a exclusividade das cores em 12 esperas. Ele termina ao registrar a última espera. O programa na placa continua indefinidamente.

No diretório Testes, em um computador com GCC nativo, execute, por exemplo, em um terminal Linux.

```sh
gcc -std=c11 -Wall -Wextra -Werror -I. ensaio.c ../Independente/rgb_250/main.c -o ensaio
./ensaio
```

Para conferir o segundo projeto, substitua Independente por Extensao. Este teste usa os valores originais de 250 ms. Os instantes impressos pertencem ao modelo ideal. O ensaio físico e a geração de UF2 usam o Pico SDK conforme o guia da unidade.
