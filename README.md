# HIDHopper ADB

> **Status:** this fork is becoming 2Way ADB, which runs on a Seeed Studio XIAO RP2350 on a new carrier board. The build and flash steps below are current. The other sections still describe the HIDHopper board and its Raspberry Pi Pico. See `GLOSSARY.md` and `docs/adr/` for the new design.

HIDHopper ADB is a modified (forked) version of adbuino and QuokkADB.  It is a Raspberry Pi Pico based hardware device which converts USB keyboard and mouse inputs to the Apple Desktop Bus (ADB) standard.

# The Name
HIDHopper comes from the USB "HID" standard, for Human Interface Device.  Hopper just sounded right after HID.

# Usage
See the file [doc/HIDHopper.md](https://github.com/TechByAndroda/HIDHopper_ADB/blob/master/doc/HIDHopper.md) for more full documentation

# Quick Usage
- For Base HIDHopper without USB Hub, *before* turning on your computer:
   - Plug in your desired USB peripheral (keyboard or mouse)
   - Plug HIDHopper into the ADB bus
   - Start computer
   - Hot-plug *is not supported*, don't unplug from the ADB Bus *or* unplug the USB device that is connected while the computer is on
- For HIDHopper with the USB Hub Hat, *before* turning on your computer:
   - Ensure the Hub is solidly secured in place with the two mounting screws and top cover plate
   - Plug HIDHopper into the ADB bus
   - Plug in your external 5v USB-C power supply to the connector on the Hub
      - You *must use USB-C External Power* to avoid blowing the ADB Power fuse on your motherboard!
   - Plug in your desired USB keyboard and mouse
   - Hot-plug *is not supported*, don't unplug from the ADB Bus *or* unplug USB devices that are connected while the computer is on
      - Hot-plug of USB devices is finicky, sometimes it works and other times it does not
      - Best to connect before startup, that always works

# Background

This repo is a fork of [HIDHopper ADB](https://github.com/TechByAndroda/HIDHopper_ADB). The HIDHopper board design files are in that repo, not in this one.

This is a fork of Difegue's version of the [adbuino](https://github.com/Difegue/Chaotic-Realm), which was a modified version of [bbraun's](http://synack.net/svn/adbduino/) PS/2 to ADB arduino sketch, with some extra code added to alleviate issues with his own PS/2 keyboard.  For Difegue's original write-up, please read more info [here.](https://tvc-16.science/adbuino-ps2.html).

# How to build and flash the firmware

The firmware is an Arduino sketch for the Seeed Studio XIAO RP2350. It builds with `arduino-cli` and the arduino-pico core. The build runs on macOS and Linux.

1. Install `arduino-cli` and `make`.
2. From the top level of this project, run `make setup` once. It installs the arduino-pico core and the USB libraries.
3. Run `make build`. The build writes the `.uf2`, `.bin`, and `.elf` files to `dist/`.
4. To flash over USB, connect the XIAO RP2350 to your computer through its USB-C socket and run `make upload PORT=<port>`. Run `arduino-cli board list` to find the port.

To flash by hand:

1. Hold the BOOT button on the XIAO RP2350 and connect its USB-C socket to your computer. Then release the button.
2. An "RP2350" drive appears on your computer.
3. Drag `dist/twoway-adb.ino.uf2` onto that drive. The XIAO RP2350 restarts when the copy is complete.

# References
![ADB Pinout](images/adb_pinout.png)

## Protocol/Software Documentation
- [Apple ADB Manager Documenation](https://developer.apple.com/library/archive/documentation/mac/pdf/Devices/ADB_Manager.pdf)
- [ADB Overview](https://www.lopaciuk.eu/2021/03/26/apple-adb-protocol.html)
- [Microchip Application Note AN591](http://www.t-es-t.hu/download/microchip/an591b.pdf)
- [TMK Documentation](https://github.com/tmk/tmk_keyboard/wiki/Apple-Desktop-Bus)

## Other libraries
- [TinyUSB Library](https://github.com/raspberrypi/tinyusb)
- [MiSTER adb hardware emulation](https://github.com/mist-devel/plus_too/blob/master/adb.v)

## Development resources
- [Running OpenOCD without root](https://forgge.github.io/theCore/guides/running-openocd-without-sudo.html)

## Hardware Links
- [ADB Connector - mouser](https://www.mouser.com/ProductDetail/TE-Connectivity/5749181-1?qs=XlZqES4cpWbRcAMR%2FcJqkQ%3D%3D)
