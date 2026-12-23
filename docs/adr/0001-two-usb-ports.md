---
status: accepted
---

# Two USB ports: native device port and PIO-USB host port

The XIAO RP2350 has one USB-C port, and the converter must be a USB device in ADB-to-USB mode and a USB host in USB-to-ADB mode. We give each role its own port. The XIAO's USB-C socket is always the device port, and a USB-A socket on the carrier board is the host port, driven by Pico-PIO-USB on two GPIOs.

## Considered Options

- **One port for both roles.** The USB-C socket would change role with the mode. We rejected it for three reasons. The socket has pull-downs on both CC lines, so it cannot supply 5 V to a keyboard unless the carrier board feeds 5 V back through the XIAO. The user would need an OTG adapter. One socket would serve a keyboard in one mode and a modern computer in the other, so a wrong connection is easy to make.
- **Two ports (chosen).** Each port has one job and one direction of power. The device port also stays free for firmware updates in each mode.

## Consequences

- Two ports do not remove every 5 V fault. ADR 0002 records the one that remains: a modern computer on the device port while the mode jumper is in the USB-to-ADB position.
- The host port uses two GPIOs with consecutive numbers and adds Pico-PIO-USB as a dependency.
- A report against Pico-PIO-USB says a device plugged directly into a PIO port is only detected at power-up. The converter does not support hot-plug on the host port.
- The system clock must be a multiple of 12 MHz for PIO-USB.
