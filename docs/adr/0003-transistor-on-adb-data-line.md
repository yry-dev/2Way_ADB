---
status: accepted
---

# A transistor and a series resistor isolate the GPIOs from the ADB data line

The RP2350's GPIOs accept 5 V only while the chip has power. Without power the limit is 3.63 V (RP2350 datasheet, absolute maximum ratings, "Voltage at IO (FT)"), and a vintage Mac holds the ADB data line at 5 V while the converter is off. That state is normal in sniffer mode and with a misplaced mode jumper. So the GPIOs do not connect to the bus directly. A 2N7000 transistor pulls the bus low for the ADB out pin, and a 10 kΩ series resistor feeds the ADB in pin. A pull-up from the data line to ADB 5 V serves ADB-to-USB mode, in which no vintage Mac supplies one.

## Considered Options

- **A direct GPIO connection.** It needs no parts, but it breaks the pin's rating when the converter has no power. The pin's 12 mA limit is also close to the current that a strong bus pull-up needs.
- **A buffer chip, as on the HIDHopper board.** It works, but a buffer chip that accepts 5 V with its supply off comes only in surface-mount packages. The carrier board is all through-hole.
- **A transistor and a series resistor (chosen).**

## Consequences

- The transistor inverts the ADB out signal. A high level on the pin pulls the bus low.
- ADB out and ADB in stay on separate pins, as in the HIDHopper firmware.
