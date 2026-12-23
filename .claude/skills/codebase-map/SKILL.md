---
name: codebase-map
description: Use when navigating, extending, building, or reviewing this embedded-homework repository; identifies module layout, firmware entry points, platform commands, architecture boundaries, and repository conventions.
---
# Codebase map
## Repository identity
- Educational embedded systems monorepo.
- Primary language: Ukrainian documentation.
- Firmware languages: C++17, C11, C.
- Targets: ESP32-S3 and STM32F411CE.
- Frameworks: Arduino, ESP-IDF, STM32Cube HAL.
- Build frontend: mostly PlatformIO.
- One legacy CubeMX project uses CMake.
- Each firmware folder is standalone.
- Repository root is not buildable.
- No web server, routes, database, or migrations.
- No runtime `.env` configuration exists.
## Toolchain and resolved versions
- PlatformIO configs do not pin platform versions.
- Local resolution recorded December 2026:
- PlatformIO Core `6.2.0`.
- `espressif32` platform `8.0.0`.
- Arduino ESP32 package `4.30312.261024`.
- Arduino ESP32-S3 libraries `3.3.12`.
- ESP-IDF package `4.60100.0`.
- ESP GCC toolchains `14.2.0` or `15.2.0`.
- `ststm32` platform `20.0.0`.
- STM32CubeF4 framework `1.28.3`.
- ARM GCC package `1.70201.0`.
- OpenOCD package `3.1200.7`.
- CubeMX CMake minimum version `3.22`.
- CubeMX preset generator: Ninja.
- Plot scripts require Python 3 stdlib only.
- Treat resolved versions as informative, not pinned.
## Boards and environment names
- ESP board: `freenove_esp32_s3_wroom`.
- STM32 board: `blackpill_f411ce`.
- ESP Arduino env names: `esp32s3` or board name.
- ESP-IDF env names: `esp32s3` or `esp32idf`.
- STM32 env names: `stm32f411` or board name.
- Some timer lessons add `_debug` environments.
- Module 3.5 adds `stm32f411-continuous`.
- STM32 upload/debug protocol is ST-Link.
- Serial monitoring normally uses `115200`.
## Build, upload, monitor
- First enter folder containing `platformio.ini`.
- Build default environment: `pio run`.
- Build named environment: `pio run -e <env>`.
- Clean build: `pio run -t clean`.
- Upload default environment: `pio run -t upload`.
- Upload named environment: `pio run -e <env> -t upload`.
- Monitor explicit UART: `pio device monitor -b 115200`.
- Show resolved packages: `pio pkg list -e <env>`.
- Example encoder build:
- `cd module-3.6/classwork/stm32`
- `pio run -e stm32f411`
- Example encoder upload:
- `pio run -e stm32f411 -t upload`
- Example servo variants:
- `cd module-3.5/classwork/stm32`
- `pio run -e stm32f411`
- `pio run -e stm32f411-continuous`
- CubeMX superloop configure:
- `cd module-2.3/stm32`
- `cube-cmake --preset Debug`
- CubeMX superloop build:
- `cube-cmake --build --preset Debug`
## Lint and tests
- No repository-wide lint configuration exists.
- No formatter configuration exists.
- No `test/` or `tests/` suites exist.
- PlatformIO static check, when requested:
- `pio check -e <env>`
- PlatformIO test command, once tests exist:
- `pio test -e <env>`
- Current validation is compilation per changed environment.
- Run `git diff --check` before commit.
- Build every affected platform variant.
- Hardware behavior needs physical board verification.
## Utility scripts
- ADC log plotter:
- `cd module-3.2/homework/tools`
- `python3 plot_adc.py input.log -o adc-calibration.svg`
- Debounce waveform plotter:
- `cd module-2.6/homework/esp32-idf`
- `python3 tools/plot_bounce.py logs/device-monitor.log`
- Both scripts emit dependency-free SVG.
## Key directory tree
```text
.
├── README.md                         module index and board list
├── module-1.1/                       RLC measurement theory
├── module-1.2/                       LED electrical safety
├── module-1.3/                       ESP32-S3 blink exercises
│   ├── task-01/                      first Arduino firmware
│   └── task-02/                      second Arduino firmware
├── module-1.4/                       GPIO and pinout
│   ├── task-01/                      GPIO class exercise
│   ├── task-02/                      GPIO class exercise
│   └── homework/                     GPIO homework firmware
├── module-1.5/                       signals and buttons
│   ├── task-01/                      signal class exercise
│   └── homework/                     button homework firmware
├── module-1.6/                       ADC and light
│   ├── task-01/                      ADC class exercise
│   └── homework/                     ADC homework firmware
├── module-1.7/                       sensor actuator mini-project
│   ├── src/                          student firmware source
│   └── teacher-solution/             reference firmware project
├── module-1.8/                       flexible research slot
├── module-2.1/                       MCU C++ fundamentals
├── module-2.2/                       high-power load control
│   ├── classwork/                    Arduino class firmware
│   └── homework/                     motor and relay projects
├── module-2.3/                       nonblocking superloop
│   ├── esp32/                        Arduino implementation
│   └── stm32/                        CubeMX CMake implementation
├── module-2.4/                       hardware interrupts
│   ├── classwork/stm32/              STM32 interrupt exercise
│   └── homework/                     ESP32 and STM32 variants
├── module-2.5/                       hardware timers
│   ├── classwork/                    ESP32 and STM32 variants
│   └── homework/                     timer homework variants
├── module-2.6/                       timer-based debounce
│   ├── classwork/                    ESP32 and STM32 variants
│   └── homework/                     ESP-IDF and STM32 variants
├── module-2.7/                       traffic-light mini-project
│   ├── classwork/stm32/              STM32 class firmware
│   └── homework/                     ESP-IDF and STM32 variants
├── module-3.1/                       ADC acquisition
├── module-3.2/                       ADC physical conversion
│   └── homework/tools/               serial graph generator
├── module-3.3/                       PWM power control
├── module-3.4/                       DAC and generated waveforms
├── module-3.5/                       SG90 servo control
│   ├── classwork/stm32/              servo class firmware
│   └── homework/                     three platform variants
├── module-3.6/                       incremental encoders
│   ├── docs/                         quadrature signal diagram
│   └── classwork/stm32/              encoder-servo firmware
├── module-3.7/                       safe: STM32, Arduino, ESP-IDF
├── module-3.8/                       ESP-IDF PCNT encoder + LEDC servo
├── module-4.1/                       UART + encoder servo control
│   ├── classwork/                    shared ESP32/STM32 firmware
│   └── homework/                     bidirectional button/LED UART
├── module-4.2/                       I²C/TWI theory
│   └── docs/                         I²C bus diagram
└── .claude/skills/codebase-map/      navigation skill location
```
## Per-module documentation shape
- Root `README.md` links every module.
- Module `README.md` is short index.
- `THEORY.md` contains lesson theory.
- `docs/` stores SVG diagrams and media.
- `classwork/README.md` explains practical exercise.
- `homework/README.md` compares target variants.
- Firmware `README.md` documents pins and commands.
- Update root table when adding modules.
- Keep YouTube/LMS links near relevant theory.
- Prefer repository SVG over external hotlinks.
## Firmware project shape
- `platformio.ini` defines one local project.
- `include/Core/` contains portable domain logic.
- `include/Application/` contains use-case controllers.
- `include/Stm32/` contains HAL-specific adapters.
- `include/Esp32/` contains Arduino adapters.
- `include/EspIdf/` contains ESP-IDF adapters.
- `src/Core/` implements portable components.
- `src/Application/` implements orchestration rules.
- `src/<Platform>/Hardware/` owns peripheral APIs.
- `src/<Platform>/Application.*` composes objects.
- `<Platform>/Config.hpp` owns pins and constants.
- `build_src_filter` selects platform source trees.
- ESP-IDF `src/CMakeLists.txt` lists every source.
## Entry points
- Arduino: `src/Esp32/main.cpp`.
- Arduino lifecycle: `setup()` then `loop()`.
- ESP-IDF: `src/EspIdf/main.cpp`.
- ESP-IDF lifecycle: `extern "C" app_main()`.
- STM32 PlatformIO: `src/Stm32/main.cpp`.
- STM32 lifecycle: `Board::init()`, `appInit()`, `appUpdate()`.
- STM32 loops often sleep using `__WFI()`.
- CubeMX legacy entry: `module-2.3/stm32/Core/Src/main.c`.
- CubeMX C++ bridge: `app_init()` and `app_update()`.
- No application routing layer exists.
- No database access layer exists.
## Architectural rules
- Keep `Core` independent from HAL/framework headers.
- Hide peripherals behind narrow interfaces.
- Put hardware implementations in platform folders.
- Put cross-component workflows in `Application`.
- Keep pin assignments in platform `Config.hpp`.
- Use constructor injection for hardware dependencies.
- Compose long-lived objects in platform Application.
- Prefer fixed-size storage on MCU paths.
- Avoid heap allocation in control loops.
- Avoid exceptions and RTTI assumptions.
- Use explicit-width integer types.
- Keep ISR work minimal and nonblocking.
- Communicate ISR state using safe primitives.
- Prefer hardware timers, PWM, ADC, and counters.
- Derive timer prescalers from actual clocks.
- Do not hardcode teacher clock assumptions.
- Avoid `delay()`, `HAL_Delay()`, and busy waits.
- Implement state machines with monotonic timestamps.
- Log state changes, not every loop iteration.
- Preserve active-low polarity in abstractions.
- Clamp actuator commands to safe ranges.
- Validate configuration during `init()`.
- Return initialization failure to platform handler.
- Keep reusable sensor semantics unit-agnostic.
- Keep degrees or volts in use-case controllers.
- Keep classwork KISS; avoid unused abstractions.
- Do not merge standalone projects without request.
## Module 3.6 reference architecture
- Data flow: TIM4 → encoder → controller → SG90.
- EC11 pins: PB6/TIM4_CH1 and PB7/TIM4_CH2.
- SG90 signal: PA1/TIM2_CH2.
- UART log: PA2/USART2_TX at 115200.
- `IEncoderCounter` abstracts hardware counts.
- `EncoderTimer` implements TIM4 X4 mode.
- `IEncoder` exposes counts, detents, and delta.
- `IncrementalEncoder` clamps logical position.
- `EncoderServoController` maps detents to degrees.
- One detent equals four counts.
- One detent commands five degrees.
- Initial logical angle is 90 degrees.
- SG90 range is 0–180 degrees.
- Servo PWM is 50 Hz.
- Servo pulse range is 500–2400 microseconds.
## Hardware and safety constraints
- STM32 logic level is `3.3 V`.
- ESP32-S3 logic level is `3.3 V`.
- Never power motors or servos from GPIO.
- SG90 uses external regulated `5 V`.
- Always join external and MCU grounds.
- Place bulk capacitance near servo power.
- Verify electrolytic capacitor polarity.
- Document every pin in firmware README.
- Treat board schematic as pin authority.
- Confirm alternate-function mapping before coding.
- Physical direction may invert with A/B wiring.
## Change checklist
- Read target module README and THEORY first.
- Identify exact nested firmware project.
- Preserve neighboring naming and folder style.
- Update `platformio.ini` source filters if needed.
- Update ESP-IDF component source list if needed.
- Update platform Config instead of scattering pins.
- Update wiring and safety documentation.
- Build every modified environment.
- Run `git diff --check`.
- Never commit `.pio`, build, cache, or logs.
- Never add credentials or machine-local paths.
