#include "app_watchdog.h"
#include "stm32f4xx_hal.h"

#define WATCHDOG_CHANNEL_COUNT 2U

static IWDG_HandleTypeDef iwdg;
static uint32_t channel_checks[WATCHDOG_CHANNEL_COUNT];

app_watchdog_status_t app_watchdog_init(void)
{
    iwdg.Instance = IWDG;
    iwdg.Init.Prescaler = IWDG_PRESCALER_32;
    iwdg.Init.Reload = 2048U;

    if (HAL_IWDG_Init(&iwdg) != HAL_OK) {
        return APP_WATCHDOG_ERROR;
    }

    return APP_WATCHDOG_OK;
}

void app_watchdog_check_in(uint32_t channel)
{
    if (channel < WATCHDOG_CHANNEL_COUNT) {
        channel_checks[channel] = 1U;
    }
}

void app_watchdog_supervise(void)
{
    uint32_t all_checked = 1U;

    for (uint32_t index = 0U; index < WATCHDOG_CHANNEL_COUNT; ++index) {
        if (channel_checks[index] == 0U) {
            all_checked = 0U;
        }
        channel_checks[index] = 0U;
    }

    if (all_checked != 0U) {
        (void)HAL_IWDG_Refresh(&iwdg);
    }
}
