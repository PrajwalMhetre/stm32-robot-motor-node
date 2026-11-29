#include "app_fault.h"
#include "app_watchdog.h"
#include "bsp_clock.h"
#include "bsp_exti.h"
#include "bsp_gpio.h"
#include "bsp_uart_dma.h"

#include <stdint.h>

static uint32_t led_state;

static int format_status(char *output, size_t capacity, uint32_t now_ms,
                         uint32_t led, const bsp_uart_stats_t *stats)
{
    char number[10];
    size_t used = 0U;

    const char prefixes[][8] = {"tick=", " led=", " ovf=", " uerr="};
    const uint32_t values[] = {now_ms, led, stats->tx_overflow_count, stats->uart_error_count};

    for (uint32_t field = 0U; field < 4U; ++field) {
        size_t prefix_length = 0U;
        size_t digits = 0U;
        uint32_t value = values[field];

        while ((prefixes[field][prefix_length] != '\0') && (used < capacity)) {
            output[used++] = prefixes[field][prefix_length++];
        }
        do {
            number[digits++] = (char)('0' + (value % 10U));
            value /= 10U;
        } while (value != 0U);
        while ((digits > 0U) && (used < capacity)) {
            output[used++] = number[--digits];
        }
    }

    if (used + 2U >= capacity) {
        return -1;
    }
    output[used++] = '\r';
    output[used++] = '\n';
    return (int)used;
}

int main(void)
{
    char message[96];
    uint32_t last_log_ms = 0U;

    if (bsp_clock_init() != BSP_CLOCK_OK) {
        app_fault_enter(0x10U);
    }
    if (bsp_gpio_init() != BSP_GPIO_OK) {
        app_fault_enter(0x11U);
    }
    if (bsp_exti_init() != BSP_EXTI_OK) {
        app_fault_enter(0x12U);
    }
    if (bsp_uart_dma_init() != BSP_UART_OK) {
        app_fault_enter(0x13U);
    }
    if (app_watchdog_init() != APP_WATCHDOG_OK) {
        app_fault_enter(0x14U);
    }

    (void)bsp_uart_dma_write((const uint8_t *)"P1 boot: 168MHz, USART2 DMA, IWDG\r\n", 38U);

    for (;;) {
        uint32_t now_ms = bsp_clock_get_milliseconds();

        if (bsp_clock_brownout_detected() != 0U) {
            app_fault_enter(0x15U);
        }

        if (bsp_exti_was_pressed(now_ms) != 0U) {
            led_state ^= 1U;
            (void)bsp_gpio_led_set(led_state);
            (void)bsp_uart_dma_write((const uint8_t *)"button=pressed\r\n", 16U);
        }

        if ((now_ms - last_log_ms) >= 1000U) {
            bsp_uart_stats_t stats;
            int length;

            last_log_ms = now_ms;
            (void)bsp_uart_dma_status(&stats);
            length = format_status(message, sizeof(message), now_ms, led_state, &stats);
            if (length > 0) {
                (void)bsp_uart_dma_write((const uint8_t *)message, (size_t)length);
            }
        }

        app_watchdog_check_in(0U);
        app_watchdog_check_in(1U);
        app_watchdog_supervise();
    }
}
