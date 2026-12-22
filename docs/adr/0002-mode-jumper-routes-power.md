---
status: accepted
---

# The mode jumper routes ADB 5 V and sets the mode

ADB 5 V must flow into the converter in USB-to-ADB mode and out of it in ADB-to-USB mode. One jumper on a 3-pin header selects the path, and the firmware reads the jumper's position to learn the mode. The power path and the mode therefore cannot disagree, and a firmware fault cannot push USB 5 V into a vintage Mac. With the jumper removed there is no power path, and the converter starts in sniffer mode.

## Considered Options

- **A switch read by the firmware, with power routed by transistors.** We rejected it because a firmware fault could then select the wrong power path.
- **A two-pole switch or two jumpers.** We rejected two jumpers because one can move without the other. The mode is read at power-up only, so a switch adds cost for no gain over a jumper.
- **One jumper that routes power, sensed by the firmware (chosen).**

## Consequences

- Each power path has a diode and a fuse: 200 mA into the converter, and 500 mA out to the ADB sockets.
- The XIAO's 5V pin and its USB-C VBUS are one net inside the XIAO, so the carrier board cannot put a diode between them. With the jumper in the USB-to-ADB position and a modern computer on the device port, ADB 5 V can reach that computer's port if the port is off. The fuse limits the current. The rule for users is: remove the mode jumper before you connect both machines.
- We rejected two ways to remove that fault. Power through the XIAO's 3V3 pin turns off the on-board RGB LED, which runs from the 5 V side. Power through the battery pads needs the back of the XIAO, which a socket cannot reach.
- The firmware needs two GPIOs to tell the three jumper states apart. Each sense line has an external pull-down of 8.2 kΩ or less, because RP2350 erratum E9 makes the internal pull-down unreliable on A2 silicon (RP2350 datasheet, appendix "Errata", RP2350-E9).
