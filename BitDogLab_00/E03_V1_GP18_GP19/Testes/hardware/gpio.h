#ifndef E03_GPIO_SIMULADO_H
#define E03_GPIO_SIMULADO_H
#include <stdbool.h>
#include <stdint.h>
enum { GPIO_IN = 0 };
void gpio_init_mask(uint32_t mascara);
void gpio_clr_mask(uint32_t mascara);
void gpio_xor_mask(uint32_t mascara);
void gpio_put_masked(uint32_t mascara, uint32_t niveis);
void gpio_set_dir_out_masked(uint32_t mascara);
void gpio_init(unsigned gpio);
void gpio_set_dir(unsigned gpio, bool saida);
void gpio_pull_up(unsigned gpio);
bool gpio_get(unsigned gpio);
#endif
