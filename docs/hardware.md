# Hardware Integration Notes

## Status

The repository scope includes a KiCad power / interface board, but a finalized schematic, PCB revision, BOM, connector pinout and electrical limits are not currently documented here. Treat this document as an integration checklist until board-specific artifacts are added.

## Required hardware definition

Before firmware is connected to a physical motor system, record:

- STM32 full part number, package and silicon revision
- Board revision and schematic / PCB release identifiers
- Logic supply range and power sequencing
- Motor supply range and maximum current
- Motor driver / H-bridge part number
- Encoder or feedback sensor type
- Connector pinout and signal voltage levels
- Debug connector and programming interface
- Grounding, shielding and isolation strategy

## Interface checklist

| Interface | Information to publish before integration |
|---|---|
| GPIO / EXTI | Pin, direction, active level, pull configuration and interrupt behavior |
| ADC / DMA | Channel mapping, reference, sampling time, scaling, buffer layout and update rate |
| PWM / timers | Timer instance, channel, frequency, polarity, dead-time requirements and output-safe state |
| UART | Instance, baud rate, framing, DMA configuration and protocol |
| CAN | Transceiver, bitrate, termination, message IDs and bus-off recovery |
| RS-485 | Transceiver, DE/RE control, baud rate, Modbus role and register map |
| Motor output | Driver interface, enable logic, current limit and fault feedback |

## First-power-up procedure

1. Inspect the board and verify component orientation.
2. Check for shorts between supply rails and ground.
3. Use a current-limited supply and start with motor power disconnected.
4. Verify logic supply voltage and sequencing.
5. Connect the debugger and confirm MCU identification.
6. Flash the known bring-up image.
7. Verify clock configuration, reset behavior and UART diagnostics.
8. Exercise watchdog and fault paths without enabling motor power.
9. Verify hardware disable / emergency-stop behavior.
10. Only then proceed to low-energy motor tests using a safe fixture.

## Electrical and safety review

Confirm the design includes suitable protection for the actual application, including:

- Reverse-polarity and overcurrent protection
- Transient suppression and inductive-load handling
- Thermal monitoring / shutdown where required
- Hardware motor-enable gating
- Emergency stop independent of firmware
- Appropriate creepage, clearance and isolation for the voltage domain

The correct protection values depend on the selected components and operating conditions; do not infer them from this generic checklist.

## Hardware release artifacts

A hardware release should include:

- Schematic PDF and native KiCad project
- PCB layout and fabrication outputs
- BOM with manufacturer part numbers
- Assembly / connector drawings
- Pin map and electrical interface table
- Bring-up checklist and measured results
- Board revision and change history
