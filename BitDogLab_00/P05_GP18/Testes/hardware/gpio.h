#ifndef P05_GPIO_SIMULADO_H
#define P05_GPIO_SIMULADO_H
#include <stdint.h>
void gpio_init_mask(uint32_t mascara);
void gpio_put_masked(uint32_t mascara, uint32_t niveis);
void gpio_set_dir_out_masked(uint32_t mascara);
#endif
