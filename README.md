# STM32 Robot Motor Node

A modular embedded motor-control node for robotics applications, targeting an STM32 Cortex-M4 microcontroller.

The repository is intended to evolve into a production-oriented firmware and hardware platform covering real-time motor control, sensing, communication, diagnostics, and automated verification.

> **Project status:** Early bring-up stage. The current repository records Phase 1 (P1) as implemented, with bench verification still required. Phases P2–P12 are not yet started. This README distinguishes implemented work from planned capabilities.

## Project at a glance

| Area | Target / planned capability |
|---|---|
| MCU | STM32 Cortex-M4 |
| Firmware foundation | Clock setup, GPIO/EXTI, UART DMA, watchdog and fault handling |
| RTOS | FreeRTOS |
| Motor control | PID-based control loop |
| Sensing | DMA-driven ADC acquisition |
| Communication | CAN and RS-485 / Modbus |
| Update strategy | Bootloader and OTA-capable update path |
| Hardware | KiCad power / interface board |
| Verification | Python-based test automation |

The capabilities above describe the project scope. They are not all implemented or validated in the current revision.

## Current implementation status

| Phase | Scope | Status | Evidence / qualification |
|---|---|---|---|
| P1 | MCU bring-up | Implemented; bench verification required | 168 MHz clock configuration, SysTick, GPIO/EXTI, UART DMA, IWDG and fault handlers are listed in the project status |
| P2–P12 | Remaining firmware, control, communication, hardware and validation milestones | Not started | No completion claim is made |

Update this table as work is implemented and verified. A feature should be marked complete only after its acceptance criteria and corresponding test evidence are recorded.

## Visual overview

### System architecture

![STM32 Robot Motor Node system architecture](docs/images/system-architecture.svg)

### Control and feedback flow

![Conceptual control and feedback data flow](docs/images/control-feedback-flow.svg)

> These are conceptual engineering illustrations of the intended design, not screenshots or measured results from a completed hardware implementation. Dashed blocks indicate planned functionality.

## System concept

The intended node is a real-time controller between a host / robot supervisory system and motor-drive hardware.

At a high level, the planned data flow is:

1. Acquire sensor and feedback data.
2. Validate and timestamp input data.
3. Execute deterministic control tasks.
4. Apply bounded motor commands through the selected drive interface.
5. Publish telemetry and diagnostic status.
6. Detect faults and transition to a defined safe state.

The exact task graph, motor-driver interface, board pinout and safety behavior must be finalized against the selected hardware.

## Repository documentation

- [Architecture and firmware design](docs/architecture.md)
- [Hardware integration notes](docs/hardware.md)
- [Verification and test plan](docs/verification.md)
- [Development roadmap](docs/roadmap.md)

## Getting started

### 1. Clone the repository

```bash
git clone https://github.com/PrajwalMhetre/stm32-robot-motor-node.git
cd stm32-robot-motor-node
```

### 2. Review the current firmware baseline

Before building or flashing, confirm the target MCU part number, board revision, toolchain, linker script, startup code and project build configuration.

The repository's current documented status does not yet specify a reproducible build command or a complete board-specific configuration. Do not assume a generic STM32 build configuration is safe for your target.

### 3. Configure your development environment

The eventual workflow is expected to use an STM32-compatible toolchain and debugger, for example:

- STM32CubeIDE / GNU Arm Embedded Toolchain
- STM32CubeProgrammer or an equivalent flashing utility
- ST-LINK or a compatible debug probe
- A serial terminal for UART diagnostics

Use the exact toolchain versions and target settings selected by the project once they are committed to the repository.

### 4. Build, flash and verify

Follow the board-specific build and flashing instructions when they are available. For first power-up:

- Use a current-limited bench supply.
- Keep motor power disabled until logic rails and MCU startup are confirmed.
- Verify clock and UART output with a debugger or serial terminal.
- Confirm watchdog behavior and fault handling before enabling actuator outputs.
- Record the board revision, firmware commit and test results.

## Safety

This repository is a development project, not a certified motor-control or functional-safety product.

- Do not connect motors or high-current power stages until the electrical design and protection are reviewed.
- Provide a hardware-level emergency stop / disable path independent of firmware.
- Define safe output states for reset, boot, communication loss and detected faults.
- Validate current limiting, thermal protection, reverse polarity protection and transient suppression on the actual hardware.
- Test with the motor disconnected or a safe dummy load before powered motion tests.

## Development principles

The project is intended to follow these engineering practices:

- Deterministic timing and explicit task priorities
- Bounded execution time for control-critical work
- Clear separation of hardware abstraction, drivers, control logic and application behavior
- Non-blocking communication and DMA where appropriate
- Defensive input validation and fault containment
- Versioned configuration and reproducible builds
- Automated regression tests and documented bench evidence

## Contribution workflow

1. Create a focused branch for the change.
2. Keep changes small and reviewable.
3. Add or update tests and documentation.
4. Record hardware assumptions and any timing impact.
5. Do not mark a milestone complete without verification evidence.

## License

No license is currently specified in this README. Until a license file is added, all rights remain with the repository owner and reuse should not be assumed to be permitted.

## Maintainer

**Mhetre Prajwal Kalidas**  
GitHub: [@PrajwalMhetre](https://github.com/PrajwalMhetre)
