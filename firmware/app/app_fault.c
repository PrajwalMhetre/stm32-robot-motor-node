#include "app_fault.h"
#include "stm32f4xx.h"

static volatile uint32_t fault_reason;

void app_fault_enter(uint32_t reason)
{
    fault_reason = reason;
    __disable_irq();
    for (;;) {
        __NOP();
    }
}

void HardFault_Handler(void)
{
    app_fault_enter(1U);
}

void MemManage_Handler(void)
{
    app_fault_enter(2U);
}

void BusFault_Handler(void)
{
    app_fault_enter(3U);
}

void UsageFault_Handler(void)
{
    app_fault_enter(4U);
}

void NMI_Handler(void)
{
    app_fault_enter(5U);
}
