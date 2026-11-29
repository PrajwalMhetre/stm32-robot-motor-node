#ifndef BSP_GPIO_H
#define BSP_GPIO_H

#include <stdint.h>

typedef enum {
    BSP_GPIO_OK = 0,
    BSP_GPIO_ERROR
} bsp_gpio_status_t;

bsp_gpio_status_t bsp_gpio_init(void);
bsp_gpio_status_t bsp_gpio_led_set(uint32_t on);


#endif
