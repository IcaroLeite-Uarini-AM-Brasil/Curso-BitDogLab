#ifndef PARAMETROS_P06_H
#define PARAMETROS_P06_H

// Escolhemos 5 Hz para comparar com os 10 Hz de P05. A frequência cai
// pela metade e o período dobra, de 100 ms para 200 ms.
// Com tempos iguais nos dois níveis, cada espera dura 1000 / (2 × 5) = 100 ms.
// A 3 Hz, por exemplo, seriam 166,666… ms por nível. Uma divisão inteira
// descartaria a fração e mudaria a frequência nominal.
enum {
    MS_POR_SEGUNDO = 1000,  // Converte o período em segundos para milissegundos.
    FREQUENCIA_HZ = 5,
    NIVEIS_POR_CICLO = 2,   // Um intervalo em nível alto e outro em nível baixo.
    INVERSOES_POR_S = NIVEIS_POR_CICLO * FREQUENCIA_HZ,
    MEIO_PERIODO_MS = MS_POR_SEGUNDO / INVERSOES_POR_S
};

// O compilador confirma que a espera é positiva e a divisão tem resto zero.
// Essas verificações não acrescentam instruções ao laço do programa.
_Static_assert(FREQUENCIA_HZ > 0 && MEIO_PERIODO_MS > 0,
               "Frequencia fora da faixa");
_Static_assert(MS_POR_SEGUNDO % INVERSOES_POR_S == 0,
               "O meio periodo deve ser inteiro em ms");

#endif
