---
status: accepted
---

# Build the firmware as an Arduino sketch with arduino-cli and arduino-pico

The firmware was a pico-sdk project for the RP2040 Pico, built with CMake. The XIAO RP2350 needs a new build. We build the firmware as an Arduino sketch with `arduino-cli` and the arduino-pico core, not as a pico-sdk project with CMake.

## Considered Options

- **pico-sdk with CMake and the core's compiler.** The compiler builds the firmware for the RP2350, but the link fails. Its C library expects retargetable lock functions, and only the Arduino core supplies them.
- **pico-sdk with CMake and a second ARM toolchain.** It works, but each machine and the CI must install and maintain one more toolchain.
- **An Arduino sketch with arduino-cli and arduino-pico (chosen).** The owner's machines and CI already build XIAO RP2350 sketches this way for another repo. The core includes pico-sdk 2.3.0, the `seeed_xiao_rp2350` board definition, and Adafruit TinyUSB with PIO-USB host support.

## Consequences

- The Adafruit TinyUSB library owns the TinyUSB configuration. The repo has no `tusb_config.h`. The host stack supports one hub and four USB devices, and it skips a HID report descriptor longer than 256 bytes.
- The build uses the Adafruit TinyUSB copy that the core includes. `make setup` installs the "Pico PIO USB" library with no dependencies, because its dependency list would add a second Adafruit TinyUSB copy that `arduino-cli` prefers to the one in the core.
- `arduino-cli.yaml` sets the Arduino user folder to `.arduino/` in the repo. The shared user folder serves other Arduino projects on the same machine, and a library installed there changes their builds.
- The core owns `main` and the clock setting. The board option sets the CPU speed to 120 MHz, a multiple of 12 MHz for PIO-USB.
- The board option "Debug Port: Serial1" sends `printf` output to the debug serial port on GPIO0.
- The existing code lives in repo-local Arduino libraries under `firmware/libraries/`, one for each former `lib/` folder.
