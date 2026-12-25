#ifndef P10_GPIO_SIMULADO_H
#define P10_GPIO_SIMULADO_H
#include <stdint.h>
void gpio_init_mask(uint32_t mascara);
void gpio_clr_mask(uint32_t mascara);
void gpio_set_dir_out_masked(uint32_t mascara);
void gpio_xor_mask(uint32_t mascara);
#endif
