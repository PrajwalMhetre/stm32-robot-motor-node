#ifndef BSP_EXTI_H
#define BSP_EXTI_H

#include <stdint.h>

typedef enum {
    BSP_EXTI_OK = 0,
    BSP_EXTI_ERROR
} bsp_exti_status_t;

bsp_exti_status_t bsp_exti_init(void);
uint32_t bsp_exti_was_pressed(uint32_t now_ms);

#endif
