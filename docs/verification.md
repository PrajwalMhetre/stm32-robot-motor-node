# Verification and Test Plan

## Purpose

Define repeatable verification for firmware and hardware changes. Test status must be supported by recorded results; a source-code implementation alone does not prove hardware behavior.

## Verification levels

### 1. Static and build checks

- Compiler warnings reviewed and treated consistently
- Build configuration and toolchain version recorded
- Linker memory usage checked against target limits
- Static analysis and formatting checks added as the project matures
- No unresolved symbols or unexpected linker sections

### 2. Unit tests

Test hardware-independent logic where practical:

- PID arithmetic, saturation and anti-windup behavior
- Command range validation
- State-machine transitions
- Fault-code mapping
- Protocol parsing and malformed-frame handling
- Scaling and conversion functions

### 3. Hardware-in-the-loop / bench tests

- Clock and peripheral initialization
- GPIO and EXTI behavior
- UART DMA transfer and error recovery
- ADC DMA sampling and buffer integrity
- Timer / PWM frequency and duty-cycle accuracy
- CAN and RS-485 communication under nominal and fault conditions
- Watchdog timeout and recovery
- Motor enable / disable and safe-state behavior

Only test interfaces that exist on the actual hardware revision.

## P1 bring-up acceptance checklist

The current README records the following P1 items as implemented, with bench verification required:

- [ ] Confirm 168 MHz clock configuration on the target board
- [ ] Verify SysTick behavior and time base
- [ ] Verify GPIO initialization and output levels
- [ ] Verify EXTI trigger and interrupt handling
- [ ] Verify UART DMA transfer, completion and error handling
- [ ] Verify IWDG timeout and reset behavior
- [ ] Exercise fault handlers using controlled test conditions
- [ ] Record board revision, firmware commit and measured evidence

Checkboxes are intentionally unchecked until test results are recorded.

## Test record template

For each test, record:

| Field | Description |
|---|---|
| Test ID | Unique identifier |
| Requirement | Requirement or feature being verified |
| Setup | Board revision, wiring, supply and instrumentation |
| Firmware | Commit SHA / build identifier |
| Procedure | Reproducible steps |
| Expected result | Measurable pass criteria |
| Actual result | Observed behavior / measurements |
| Status | Pass, fail, blocked or not run |
| Evidence | Log, screenshot, scope capture or report |
| Owner / date | Person performing test and date |

## Fault-injection scenarios

When the relevant hardware and firmware are available, test:

- Missing or stale feedback
- Invalid command values
- UART framing / DMA error
- CAN bus-off or communication timeout
- ADC out-of-range input
- Watchdog expiration
- Brownout / reset during initialization
- Motor-driver fault indication
- Emergency-stop activation

Fault injection must be performed with appropriate risk controls and safe loads.

## Release criteria

A release candidate should not be considered validated until:

- Required tests pass on the declared hardware revision
- Known failures and limitations are documented
- Safety-related behavior is verified independently where possible
- Build and flashing steps are reproducible
- Test evidence is linked from the release notes
