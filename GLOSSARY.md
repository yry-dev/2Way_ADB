# 2Way ADB

A converter between USB and Apple Desktop Bus (ADB) keyboards and mice. It works in one of three modes, chosen before power-up.

## Language

### Modes

**Mode**:
The job that the converter does: USB-to-ADB mode, ADB-to-USB mode, or sniffer mode. The converter holds one mode from power-up to power-down.
_Avoid_: Direction, direction setting, profile

**USB-to-ADB mode**:
The mode in which a USB keyboard or mouse controls a vintage Mac. The converter is a USB host and an ADB device.
_Avoid_: Forward mode, normal mode, HIDHopper mode

**ADB-to-USB mode**:
The mode in which an ADB keyboard or mouse controls a modern computer. The converter is an ADB host and a USB device.
_Avoid_: Reverse mode, backward mode

**Sniffer mode**:
The mode in which the converter listens to an ADB bus between a vintage Mac and its ADB devices, and reports the traffic to a modern computer. The converter is neither an ADB host nor an ADB device.
_Avoid_: Monitor mode, debug mode, adbmon mode

### Machines

**Vintage Mac**:
The computer with an ADB port that receives input in USB-to-ADB mode.
_Avoid_: Host, Mac, target

**Modern computer**:
The computer with a USB port that receives input in ADB-to-USB mode.
_Avoid_: Host, PC, target

### Bus roles

**ADB host**:
The one party on an ADB bus that sends commands and polls devices. It is the vintage Mac in USB-to-ADB mode and the converter in ADB-to-USB mode.
_Avoid_: Host (alone), master

**ADB device**:
A party on an ADB bus that answers commands from the ADB host.
_Avoid_: Peripheral, slave

**USB host**:
The party that controls a USB connection. It is the converter in USB-to-ADB mode and the modern computer in ADB-to-USB mode.
_Avoid_: Host (alone)

**USB device**:
The party that a USB host controls.
_Avoid_: Peripheral, gadget

### Hardware

**Converter**:
The complete 2Way ADB unit: the XIAO RP2350 and the carrier board together.
_Avoid_: Adapter, dongle, HIDHopper

**Carrier board**:
The circuit board that holds the XIAO RP2350, the ADB sockets, and the USB host port.
_Avoid_: Base, motherboard, shield

**Mode jumper**:
The movable link on the carrier board that sets the mode. It has one position for USB-to-ADB mode and one for ADB-to-USB mode, and its absence sets sniffer mode.
_Avoid_: Direction switch, mode switch, selector

**Host port**:
The USB-A socket on the carrier board, where a USB keyboard or mouse connects in USB-to-ADB mode.
_Avoid_: Keyboard port, USB-A port

**Device port**:
The USB-C socket on the XIAO RP2350, which connects to the modern computer in ADB-to-USB mode and sniffer mode, and receives firmware updates.
_Avoid_: Upstream port, USB-C port
