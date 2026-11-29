#include "bsp_clock.h"
#include "stm32f4xx_hal.h"
#include <stdatomic.h>

static volatile uint32_t milliseconds;
static atomic_uint_fast32_t brownout_detected;

bsp_clock_status_t bsp_clock_init(void)
{
    RCC_OscInitTypeDef oscillator = {0};
    RCC_ClkInitTypeDef clocks = {0};

    if (HAL_Init() != HAL_OK) {
        return BSP_CLOCK_ERROR;
    }

    __HAL_RCC_PWR_CLK_ENABLE();
    __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

    PWR_PVDTypeDef pvd = {0};
    pvd.PVDLevel = PWR_PVDLEVEL_4;
    pvd.Mode = PWR_PVD_MODE_IT_RISING_FALLING;
    HAL_PWR_ConfigPVD(&pvd);
    HAL_PWR_EnablePVD();
    HAL_NVIC_SetPriority(PVD_IRQn, 1U, 0U);
    HAL_NVIC_EnableIRQ(PVD_IRQn);

    oscillator.OscillatorType = RCC_OSCILLATORTYPE_HSE;
    oscillator.HSEState = RCC_HSE_ON;
    oscillator.PLL.PLLState = RCC_PLL_ON;
    oscillator.PLL.PLLSource = RCC_PLLSOURCE_HSE;
    oscillator.PLL.PLLM = 8U;
    oscillator.PLL.PLLN = 336U;
    oscillator.PLL.PLLP = RCC_PLLP_DIV2;
    oscillator.PLL.PLLQ = 7U;

    if (HAL_RCC_OscConfig(&oscillator) != HAL_OK) {
        return BSP_CLOCK_ERROR;
    }

    clocks.ClockType = RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_HCLK |
                       RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
    clocks.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
    clocks.AHBCLKDivider = RCC_SYSCLK_DIV1;
    clocks.APB1CLKDivider = RCC_HCLK_DIV4;
    clocks.APB2CLKDivider = RCC_HCLK_DIV2;

    if (HAL_RCC_ClockConfig(&clocks, FLASH_LATENCY_5) != HAL_OK) {
        return BSP_CLOCK_ERROR;
    }

    return BSP_CLOCK_OK;
}

void SysTick_Handler(void)
{
    ++milliseconds;
    HAL_IncTick();
}

uint32_t bsp_clock_get_milliseconds(void)
{
    return milliseconds;
}

void PVD_IRQHandler(void)
{
    HAL_PWR_PVD_IRQHandler();
}

void HAL_PWR_PVDCallback(void)
{
    atomic_store(&brownout_detected, 1U);
}

uint32_t bsp_clock_brownout_detected(void)
{
    return atomic_load(&brownout_detected);
}

void HAL_MspInit(void)
{
}
