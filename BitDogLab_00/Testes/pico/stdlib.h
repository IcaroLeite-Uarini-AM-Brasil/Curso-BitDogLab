#ifndef SDK_SIMULADO_H
#define SDK_SIMULADO_H
// Interface exclusiva dos testes no computador. O alvo Pico usa o SDK real.
#include <stdint.h>
#include <stdbool.h>
enum { GPIO_IN, GPIO_OUT };
void gpio_init(unsigned gpio);
void gpio_put(unsigned gpio, bool valor);
void gpio_set_dir(unsigned gpio, bool saida);
void gpio_pull_up(unsigned gpio);
bool gpio_get(unsigned gpio);
void gpio_xor_mask(uint32_t mascara);
void sleep_ms(uint32_t ms);
uint32_t get_absolute_time(void);
uint32_t to_ms_since_boot(uint32_t t);
void tight_loop_contents(void);
#endif
