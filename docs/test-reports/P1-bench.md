# P1 Bench Verification

## Host verification

- Firmware builds with arm-none-eabi-gcc 14.3.1, CMake, and Ninja.
- Ring-buffer test passes with CTest.
- `arm-none-eabi-size` reports 17016 text, 28 data, 4792 BSS bytes in the current build.

## Bench procedure

1. OpenOCD flash: `openocd -f board/st_nucleo_f4.cfg -c "program build/firmware/firmware.bin 0x08000000 verify reset exit"`.
2. Open a 115200 8-N-1 serial terminal on the ST-Link virtual COM port.
3. Capture PA2 TX and PC13 for a button press with a logic analyzer or scope.
4. Observe reset and serial output for 10 seconds.

## Expected observations

- UART idle line is high, 115200 baud, 8-N-1, first line within 100 ms: `P1 boot: 168MHz, USART2 DMA, IWDG`.
- One status frame appears every approximately 1.000 s with increasing `tick=` values.
- Press PC13: logic low for at least 20 ms. LD2 toggles once, and exactly one `button=pressed` line appears after debounce.
- Press and release quickly below 20 ms: no LED toggle and no button log.
- Pull PA2 to 0 V briefly without disturbing PA13/PA14; UART failsafe behavior must be investigated rather than assumed.
- Stop the supervisor loop or halt firmware: the board resets approximately 2 seconds later from IWDG.
- Induce a brown-out test only with controlled current-limited supply sag below the PVD threshold; board should enter fault halt/reset behavior and must not be inferred without a measurement.

## Not yet verified

Hardware bring-up and IWDG/BOR behavior remain to be measured on the Nucleo board.
