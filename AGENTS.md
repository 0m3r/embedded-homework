# Project instructions

- This repository contains independent embedded lesson projects, not one root application.
- Before editing firmware, locate the nearest `platformio.ini`, `CMakeLists.txt`, and README.
- Load the `codebase-map` skill when broad repository navigation or architecture context is needed.

## Architecture

- Keep `Core` portable and free from Arduino, ESP-IDF, and STM32 HAL headers.
- Put use-case orchestration in `Application`.
- Put peripheral implementations under `Stm32`, `Esp32`, or `EspIdf`.
- Keep pins, timer channels, limits, and calibration values in platform `Config.hpp`.
- Prefer narrow interfaces and constructor injection; avoid unused abstractions.
- Preserve the structure and naming of the surrounding lesson.

## Embedded constraints

- Keep control loops and interrupt handlers nonblocking.
- Avoid `delay()`, `HAL_Delay()`, busy waits, and heap allocation in hot paths.
- Prefer hardware timers, PWM, ADC, counters, and monotonic timestamps.
- Derive timer settings from actual peripheral clocks.
- Clamp actuator commands and validate configuration during initialization.
- Document voltage, shared-ground, and external-power requirements.

## Documentation

- Keep module `README.md`, `THEORY.md`, firmware README, wiring, and pin names consistent.
- Update the root module table when adding a module.
- Store diagrams in the module `docs/` directory.
- Do not add secrets, machine-local paths, build output, caches, or device logs.

## Verification

- Run commands from the nested project containing its build configuration.
- PlatformIO build: `pio run -e <env>`.
- STM32 upload when requested: `pio run -e <env> -t upload`.
- Build every modified platform variant.
- Run `git diff --check` before committing.
- Physical hardware behavior requires explicit board verification.
- Do not commit or push unless the user requests it.
