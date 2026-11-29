#ifndef APP_WATCHDOG_H
#define APP_WATCHDOG_H

#include <stdint.h>

typedef enum {
    APP_WATCHDOG_OK = 0,
    APP_WATCHDOG_ERROR
} app_watchdog_status_t;

app_watchdog_status_t app_watchdog_init(void);
void app_watchdog_check_in(uint32_t channel);
void app_watchdog_supervise(void);

#endif
