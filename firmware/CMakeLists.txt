cmake_minimum_required(VERSION 3.20)
project(stm32_robot_motor_node C ASM)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(CUBE_F4_DIR "${CMAKE_CURRENT_SOURCE_DIR}/third_party/STM32CubeF4")
set(HAL_DIR "${CUBE_F4_DIR}/Drivers/STM32F4xx_HAL_Driver")
set(CMSIS_CORE_DIR "${CUBE_F4_DIR}/Drivers/CMSIS/Core")
set(CMSIS_DEVICE_DIR "${CUBE_F4_DIR}/Drivers/CMSIS/Device/ST/STM32F4xx")

add_compile_definitions(STM32F446xx USE_HAL_DRIVER)
add_compile_options(-Wall -Wextra -Wconversion -Werror -fstack-usage -ffunction-sections -fdata-sections)

set(HAL_SOURCES
    ${HAL_DIR}/Src/stm32f4xx_hal.c
    ${HAL_DIR}/Src/stm32f4xx_hal_rcc.c
    ${HAL_DIR}/Src/stm32f4xx_hal_rcc_ex.c
    ${HAL_DIR}/Src/stm32f4xx_hal_pwr.c
    ${HAL_DIR}/Src/stm32f4xx_hal_pwr_ex.c
    ${HAL_DIR}/Src/stm32f4xx_hal_cortex.c
    ${HAL_DIR}/Src/stm32f4xx_hal_flash.c
    ${HAL_DIR}/Src/stm32f4xx_hal_flash_ex.c
    ${HAL_DIR}/Src/stm32f4xx_hal_gpio.c
    ${HAL_DIR}/Src/stm32f4xx_hal_dma.c
    ${HAL_DIR}/Src/stm32f4xx_hal_uart.c
    ${HAL_DIR}/Src/stm32f4xx_hal_iwdg.c
)

add_executable(firmware
    app/main.c
    app/app_fault.c
    app/app_watchdog.c
    drivers/bsp_clock.c
    drivers/bsp_gpio.c
    drivers/bsp_exti.c
    drivers/bsp_uart_dma.c
    drivers/ring_buffer.c
    ${CMSIS_DEVICE_DIR}/Source/Templates/system_stm32f4xx.c
    ${CMSIS_DEVICE_DIR}/Source/Templates/gcc/startup_stm32f446xx.s
    ${HAL_SOURCES}
)

target_include_directories(firmware PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/app
    ${CMAKE_CURRENT_SOURCE_DIR}/drivers
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${HAL_DIR}/Inc
    ${CMSIS_CORE_DIR}/Include
    ${CMSIS_DEVICE_DIR}/Include
)

set_source_files_properties(${CMSIS_DEVICE_DIR}/Source/Templates/gcc/startup_stm32f446xx.s PROPERTIES LANGUAGE ASM)
set_source_files_properties(${HAL_SOURCES} PROPERTIES COMPILE_FLAGS "-Wno-conversion -Wno-unused-parameter")
target_compile_options(firmware PRIVATE -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard)
target_link_options(firmware PRIVATE
    -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard
    -T${CMAKE_CURRENT_SOURCE_DIR}/stm32f446re_flash.ld
    -Wl,--gc-sections -Wl,--cref -Wl,-Map=${CMAKE_BINARY_DIR}/firmware.map
)

add_custom_command(TARGET firmware POST_BUILD
    COMMAND ${CMAKE_SIZE} $<TARGET_FILE:firmware>
    COMMAND ${CMAKE_OBJCOPY} -O ihex $<TARGET_FILE:firmware> ${CMAKE_BINARY_DIR}/firmware.hex
    COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:firmware> ${CMAKE_BINARY_DIR}/firmware.bin
)
