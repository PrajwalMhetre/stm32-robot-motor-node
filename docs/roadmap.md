# Development Roadmap

## Status convention

- **Implemented:** code exists and is integrated.
- **Verified:** acceptance tests have passed with recorded evidence.
- **In progress:** active development; not complete.
- **Planned:** not yet implemented.
- **Blocked:** progress depends on a documented decision or dependency.

Do not use "verified" without test evidence.

## Milestones

| Phase | Workstream | Current status | Exit criteria |
|---|---|---|---|
| P1 | MCU bring-up | Implemented; bench verification required | Clock, SysTick, GPIO/EXTI, UART DMA, IWDG and fault handlers tested on target |
| P2 | Build system and reproducibility | Planned | Clean build from documented toolchain and configuration |
| P3 | Board support / peripheral abstraction | Planned | Versioned pin map and tested driver interfaces |
| P4 | FreeRTOS integration | Planned | Task list, priorities, timing and stack measurements documented |
| P5 | ADC / DMA feedback pipeline | Planned | Validated sampling, scaling, buffer handling and error recovery |
| P6 | Motor driver interface and PWM | Planned | Safe enable sequencing and measured output behavior |
| P7 | PID control | Planned | Unit tests, bounded outputs, tuning procedure and stable bench results |
| P8 | CAN communication | Planned | Protocol specification, error handling and bus tests |
| P9 | RS-485 / Modbus | Planned | Register map, framing, timeout and interoperability tests |
| P10 | Diagnostics and fault supervision | Planned | Fault catalog, safe-state transitions and recovery tests |
| P11 | Bootloader / firmware update | Planned | Defined memory map, integrity checks and recovery strategy |
| P12 | Hardware, automation and release validation | Planned | KiCad artifacts, automated test suite, release checklist and evidence |

## Recommended execution order

1. Complete P1 bench verification and publish evidence.
2. Establish a reproducible build and target-specific configuration.
3. Define hardware interfaces and safe output behavior.
4. Bring up peripheral drivers independently.
5. Integrate FreeRTOS and measure timing / stack usage.
6. Implement feedback acquisition and motor output control.
7. Add control algorithms with unit and bench tests.
8. Add communication protocols and diagnostics.
9. Implement update mechanisms only after a reliable recovery path exists.
10. Complete board validation and release documentation.

## Definition of done

A phase is complete only when:

- Scope and interfaces are documented
- Implementation is merged
- Relevant tests pass
- Hardware assumptions are stated
- Known limitations are listed
- Evidence is attached or linked
- README and roadmap status are updated
