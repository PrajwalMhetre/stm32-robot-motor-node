#include "bsp_gpio.h"
#include "stm32f4xx_hal.h"

bsp_gpio_status_t bsp_gpio_init(void)
{
    GPIO_InitTypeDef gpio = {0};

    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOC_CLK_ENABLE();

    gpio.Pin = GPIO_PIN_5;
    gpio.Mode = GPIO_MODE_OUTPUT_PP;
    gpio.Pull = GPIO_NOPULL;
    gpio.Speed = GPIO_SPEED_FREQ_LOW;
    (void)HAL_GPIO_Init(GPIOA, &gpio);

    gpio.Pin = GPIO_PIN_13;
    gpio.Mode = GPIO_MODE_INPUT;
    gpio.Pull = GPIO_PULLUP;
    (void)HAL_GPIO_Init(GPIOC, &gpio);

    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);
    return BSP_GPIO_OK;
}

bsp_gpio_status_t bsp_gpio_led_set(uint32_t on)
{
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, (on != 0U) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    return BSP_GPIO_OK;
}
