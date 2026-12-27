#ifndef MODELO_DO_SDK_H
#define MODELO_DO_SDK_H
#include <stdbool.h>
#include <stdint.h>
#define GPIO_OUT true
void gpio_init(unsigned int pino);
void gpio_set_dir(unsigned int pino, bool saida);
void gpio_put(unsigned int pino, bool valor);
void sleep_ms(uint32_t duracao);
#endif
