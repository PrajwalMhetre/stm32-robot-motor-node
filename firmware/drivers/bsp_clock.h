#ifndef BSP_CLOCK_H
#define BSP_CLOCK_H

#include <stdint.h>

typedef enum {
    BSP_CLOCK_OK = 0,
    BSP_CLOCK_ERROR
} bsp_clock_status_t;

bsp_clock_status_t bsp_clock_init(void);
uint32_t bsp_clock_get_milliseconds(void);
uint32_t bsp_clock_brownout_detected(void);

#endif
