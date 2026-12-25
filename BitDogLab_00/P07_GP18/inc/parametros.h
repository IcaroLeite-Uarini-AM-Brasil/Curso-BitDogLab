#ifndef PARAMETROS_P07_H
#define PARAMETROS_P07_H

// Ler A a cada 10 ms dá cerca de 100 leituras por segundo, suficientes
// para acompanhar um toque manual. A espera sozinha não elimina repiques.
enum { INTERVALO_LEITURA_MS = 10 };

#endif
