#include "bsp_exti.h"
#include "stm32f4xx_hal.h"
#include <stdatomic.h>

static atomic_uint_fast32_t interrupt_count;
static uint32_t candidate_pressed;
static uint32_t candidate_since;
static uint32_t stable_pressed;

void EXTI15_10_IRQHandler(void)
{
    HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_13);
}

void HAL_GPIO_EXTI_Callback(uint16_t gpio_pin)
{
    if (gpio_pin == GPIO_PIN_13) {
        (void)atomic_fetch_add(&interrupt_count, 1U);
    }
}

bsp_exti_status_t bsp_exti_init(void)
{
    GPIO_InitTypeDef gpio = {0};

    __HAL_RCC_SYSCFG_CLK_ENABLE();
    gpio.Pin = GPIO_PIN_13;
    gpio.Mode = GPIO_MODE_IT_RISING_FALLING;
    gpio.Pull = GPIO_PULLUP;
    (void)HAL_GPIO_Init(GPIOC, &gpio);

    HAL_NVIC_SetPriority(EXTI15_10_IRQn, 5U, 0U);
    HAL_NVIC_EnableIRQ(EXTI15_10_IRQn);
    return BSP_EXTI_OK;
}

uint32_t bsp_exti_was_pressed(uint32_t now_ms)
{
    uint32_t result = 0U;
    uint32_t sample_pressed = (HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_13) == GPIO_PIN_RESET) ? 1U : 0U;

    (void)atomic_load(&interrupt_count);
    if (sample_pressed != candidate_pressed) {
        candidate_pressed = sample_pressed;
        candidate_since = now_ms;
    } else if ((now_ms - candidate_since) >= 20U) {
        if ((candidate_pressed != 0U) && (stable_pressed == 0U)) {
            stable_pressed = 1U;
            result = 1U;
        } else if (candidate_pressed == 0U) {
            stable_pressed = 0U;
        }
    }
    return result;
}
