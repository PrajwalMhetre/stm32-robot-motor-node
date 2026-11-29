#include "bsp_uart_dma.h"
#include "ring_buffer.h"
#include "stm32f4xx_hal.h"
#include <stdatomic.h>
#include <string.h>

#define UART_TX_RING_SIZE 1024U
#define UART_TX_CHUNK_SIZE 1024U

static UART_HandleTypeDef uart;
static DMA_HandleTypeDef dma_tx;
static ring_buffer_t tx_ring;
static uint8_t tx_ring_storage[UART_TX_RING_SIZE];
static uint8_t tx_chunk[UART_TX_CHUNK_SIZE];
static atomic_uint_fast32_t tx_active;
static volatile uint32_t tx_overflow_count;
static volatile uint32_t uart_error_count;

static void start_next_dma_transfer(void)
{
    size_t count;

    if (atomic_exchange(&tx_active, 1U) != 0U) {
        return;
    }

    count = ring_buffer_read(&tx_ring, tx_chunk, UART_TX_CHUNK_SIZE);
    if (count == 0U) {
        atomic_store(&tx_active, 0U);
        return;
    }

    if (HAL_UART_Transmit_DMA(&uart, tx_chunk, (uint16_t)count) != HAL_OK) {
        atomic_store(&tx_active, 0U);
        ++uart_error_count;
    }
}

bsp_uart_status_t bsp_uart_dma_init(void)
{
    GPIO_InitTypeDef gpio = {0};

    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_USART2_CLK_ENABLE();
    __HAL_RCC_DMA1_CLK_ENABLE();

    gpio.Pin = GPIO_PIN_2 | GPIO_PIN_3;
    gpio.Mode = GPIO_MODE_AF_PP;
    gpio.Pull = GPIO_PULLUP;
    gpio.Speed = GPIO_SPEED_FREQ_HIGH;
    gpio.Alternate = GPIO_AF7_USART2;
    HAL_GPIO_Init(GPIOA, &gpio);

    dma_tx.Instance = DMA1_Stream6;
    dma_tx.Init.Channel = DMA_CHANNEL_4;
    dma_tx.Init.Direction = DMA_MEMORY_TO_PERIPH;
    dma_tx.Init.PeriphInc = DMA_PINC_DISABLE;
    dma_tx.Init.MemInc = DMA_MINC_ENABLE;
    dma_tx.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
    dma_tx.Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;
    dma_tx.Init.Mode = DMA_NORMAL;
    dma_tx.Init.Priority = DMA_PRIORITY_LOW;
    dma_tx.Init.FIFOMode = DMA_FIFOMODE_DISABLE;
    dma_tx.Init.FIFOThreshold = DMA_FIFO_THRESHOLD_FULL;
    dma_tx.Init.MemBurst = DMA_MBURST_SINGLE;
    dma_tx.Init.PeriphBurst = DMA_PBURST_SINGLE;

    if (HAL_DMA_Init(&dma_tx) != HAL_OK) {
        return BSP_UART_ERROR;
    }

    uart.Instance = USART2;
    uart.Init.BaudRate = 115200U;
    uart.Init.WordLength = UART_WORDLENGTH_8B;
    uart.Init.StopBits = UART_STOPBITS_1;
    uart.Init.Parity = UART_PARITY_NONE;
    uart.Init.Mode = UART_MODE_TX_RX;
    uart.Init.HwFlowCtl = UART_HWCONTROL_NONE;
    uart.Init.OverSampling = UART_OVERSAMPLING_16;

    uart.hdmatx = &dma_tx;
    dma_tx.Parent = &uart;

    if (HAL_UART_Init(&uart) != HAL_OK) {
        return BSP_UART_ERROR;
    }

    ring_buffer_init(&tx_ring, tx_ring_storage, UART_TX_RING_SIZE);
    atomic_init(&tx_active, 0U);

    HAL_NVIC_SetPriority(DMA1_Stream6_IRQn, 6U, 0U);
    HAL_NVIC_EnableIRQ(DMA1_Stream6_IRQn);
    HAL_NVIC_SetPriority(USART2_IRQn, 7U, 0U);
    HAL_NVIC_EnableIRQ(USART2_IRQn);

    return BSP_UART_OK;
}

bsp_uart_status_t bsp_uart_dma_write(const uint8_t *data, size_t length)
{
    size_t written;

    if ((data == NULL) || (length == 0U)) {
        return BSP_UART_ERROR;
    }

    written = ring_buffer_write(&tx_ring, data, length);
    if (written != length) {
        ++tx_overflow_count;
    }

    if (atomic_load(&tx_active) == 0U) {
        start_next_dma_transfer();
    }

    return (written == length) ? BSP_UART_OK : BSP_UART_BUSY;
}

bsp_uart_status_t bsp_uart_dma_status(bsp_uart_stats_t *stats)
{
    if (stats == NULL) {
        return BSP_UART_ERROR;
    }
    stats->tx_overflow_count = tx_overflow_count;
    stats->uart_error_count = uart_error_count;
    return BSP_UART_OK;
}

void DMA1_Stream6_IRQHandler(void)
{
    HAL_DMA_IRQHandler(&dma_tx);
}

void USART2_IRQHandler(void)
{
    HAL_UART_IRQHandler(&uart);
}

void HAL_UART_TxCpltCallback(UART_HandleTypeDef *handle)
{
    if (handle == &uart) {
        atomic_store(&tx_active, 0U);
        start_next_dma_transfer();
    }
}

void HAL_UART_ErrorCallback(UART_HandleTypeDef *handle)
{
    if (handle == &uart) {
        ++uart_error_count;
        atomic_store(&tx_active, 0U);
        (void)HAL_UART_AbortTransmit(&uart);
        start_next_dma_transfer();
    }
}
