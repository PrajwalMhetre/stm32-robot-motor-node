# P1 Bring-up Design

## Clock

The HSE is 8 MHz. PLLM=8, PLLN=336, PLLP=2, PLLQ=7 produces 336 MHz VCO, 168 MHz SYSCLK, 84 MHz APB2, and 42 MHz APB1. Flash latency is 5 wait states and PWR Scale 1. SysTick is 168 MHz/168000=1 kHz.

USART2 is 115200 baud from APB1: 42 MHz/(16*115200)=22.786; BRR is 0x16D, approximately 114942 baud, 0.05% error. TX uses PA2 AF7, DMA1 Stream6 Channel4. RX PA3 is reserved for P10 and is not DMA-enabled in P1.

## Memory and timing

A 1024-byte TX ring is statically allocated. DMA copies one 1024-byte chunk and the TC callback starts the next. The ring producer is the main loop; its consumer is DMA TC interrupt context. `used` is C11 atomic; indices have single-producer/single-consumer ownership. SysTick logs at 1 Hz. EXTI PC13 is debounced for 20 ms in the main-loop 1 ms time domain. IWDG uses LSI /32 and reload 2048, approximately 2 seconds.

## Fault behavior

HardFault, MemManage, BusFault, UsageFault, and NMI disable interrupts and halt. PVD detects the configured low-voltage threshold and enters the fault handler. The IWDG is refreshed only after both P1 supervisor check-in channels are set.

## Interview answers

1. **Why 168 MHz and not 180 MHz?** It fits the 8 MHz HSE PLL configuration and provides 84 MHz APB2 and 42 MHz APB1, while staying at the target's verified design point.
2. **Why DMA ring instead of blocking HAL transmit?** Blocking in the main loop can starve control and DMA offloads bytes to hardware while ring overflow is observable.
3. **Why atomic ring count?** Main context increments it and DMA TC context decrements it, so a plain integer can race.
4. **Why 20 ms debounce?** It is long enough to reject mechanical bounce while remaining responsive for a pushbutton.
5. **Why does the supervisor feed IWDG?** A task may appear alive while others fail; P1 channels check in independently and the supervisor refreshes only when both are seen.
