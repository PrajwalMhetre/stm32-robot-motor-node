# Firmware Architecture

## Status and scope

This document describes the intended architecture for the STM32 robot motor node. It is a design baseline, not a claim that every module is already implemented. The currently recorded implementation is limited to P1 MCU bring-up; see the root README and roadmap for status.

## Design goals

- Deterministic control execution
- Explicit ownership of peripheral resources
- Separation between hardware-specific drivers and application logic
- Safe behavior on startup, reset, communication loss and detected faults
- Testable modules with clear interfaces
- Traceable requirements and verification evidence

## Proposed layered architecture

```text
Application / Robot Interface
        |
Control and Safety Supervisory Logic
        |
Real-Time Tasks (FreeRTOS - planned)
        |
Drivers / HAL Adapters
        |
STM32 Peripherals and External Hardware
```

### Application layer

Owns high-level operating modes, command interpretation, telemetry packaging and system state transitions. It should not access peripheral registers directly.

### Control layer

Contains motor-control algorithms and limits. A PID controller is in the project scope, but gains, sample rate, anti-windup strategy and validated operating range must be documented when implemented.

### Real-time task layer

FreeRTOS is planned for task scheduling. The final task list must specify each task's priority, period or trigger, stack size, deadline and failure response. Avoid blocking calls in control-critical paths.

### Driver / hardware abstraction layer

Encapsulates GPIO, timers, ADC, UART, CAN and other peripheral operations. Drivers should expose bounded, documented APIs and report errors explicitly.

### Diagnostics and fault handling

Centralizes fault codes, event capture, watchdog supervision and safe-state requests. Fault handling should not depend solely on a communication link or a non-critical task.

## Data flow

The intended control cycle is:

1. Receive or sample feedback.
2. Validate data and detect stale / out-of-range values.
3. Update control state.
4. Compute a bounded command.
5. Apply the command to the motor interface.
6. Publish diagnostics and telemetry.

The final implementation must document the control period, jitter budget, input freshness limits and maximum command slew.

## Concurrency and ownership

- Assign a single owner to each peripheral or shared resource.
- Use queues, task notifications or other RTOS primitives for task-to-task communication.
- Use critical sections only for short, measured operations.
- Define DMA buffer ownership and cache coherency requirements for the selected MCU.
- Avoid sharing mutable state without an explicit synchronization strategy.

## Fault-state model

A proposed state model is:

- **BOOT:** initialize clocks and essential peripherals; outputs remain disabled.
- **STANDBY:** system initialized; motor enable remains inactive.
- **READY:** required sensors and communication checks are healthy.
- **ACTIVE:** control outputs are permitted within configured limits.
- **FAULT:** outputs transition to the defined safe state; fault reason is latched.
- **RECOVERY:** explicit checks and operator / host action are required before re-entry.

This state model must be reconciled with the selected motor driver and hardware enable circuitry before implementation.

## Timing and resource documentation

For each real-time task, record:

| Property | Required record |
|---|---|
| Trigger | Periodic, event-driven or DMA callback |
| Priority | RTOS priority |
| Deadline | Maximum completion time |
| Stack | Configured size and measured high-water mark |
| Shared resources | Peripherals, buffers and synchronization |
| Fault response | Behavior when data or execution is late |

## Open design decisions

- Exact STM32 part number and board revision
- Motor driver and command interface
- Encoder / feedback source and resolution
- Control-loop frequency and timing budget
- CAN protocol and message identifiers
- RS-485 / Modbus role, baud rate and register map
- Bootloader partitioning and update authentication
- Safe-state behavior and hardware interlock
