#ifndef BSP_UART_DMA_H
#define BSP_UART_DMA_H

#include <stddef.h>
#include <stdint.h>

typedef enum {
    BSP_UART_OK = 0,
    BSP_UART_ERROR,
    BSP_UART_BUSY
} bsp_uart_status_t;

typedef struct {
    uint32_t tx_overflow_count;
    uint32_t uart_error_count;
} bsp_uart_stats_t;

bsp_uart_status_t bsp_uart_dma_init(void);
bsp_uart_status_t bsp_uart_dma_write(const uint8_t *data, size_t length);
bsp_uart_status_t bsp_uart_dma_status(bsp_uart_stats_t *stats);

#endif
