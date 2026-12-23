//---------------------------------------------------------------------------
//  2Way ADB firmware for the Seeed Studio XIAO RP2350
//
//  This file is free software: you can redistribute it and/or modify it under
//  the terms of the GNU General Public License as published by the Free
//  Software Foundation, either version 3 of the License, or (at your option)
//  any later version.
//
//  This file is distributed in the hope that it will be useful, but WITHOUT ANY
//  WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
//  FOR A PARTICULAR PURPOSE. See the GNU General Public License for more
//  details.
//
//  You should have received a copy of the GNU General Public License along
//  with this file. If not, see <https://www.gnu.org/licenses/>.
//----------------------------------------------------------------------------

// USB-to-ADB mode. Core 0 is the ADB device. Core 1 is the USB host on the
// host port, through a PIO-USB port.
//
// Board options: USB Stack "Adafruit TinyUSB", CPU Speed 120 MHz, and
// Debug Port "Serial1". PIO-USB needs a system clock that is a multiple
// of 12 MHz.

#include "pio_usb.h"
#include "Adafruit_TinyUSB.h"
#include "quokkadb.h"

// Host port D+ pin. D- is the next pin, GPIO7.
#define PIN_USB_HOST_DP 6

#if F_CPU % 12000000
#error "PIO-USB needs a CPU speed that is a multiple of 12 MHz. Set CPU Speed to 120 MHz."
#endif

Adafruit_USBH_Host USBHost;

void setup() {
  quokkadb_setup();
  // Let core 1 start the USB host
  rp2040.fifo.push(1);
}

void loop() {
  quokkadb_loop();
}

void setup1() {
  // Wait until core 0 has set up the LED and the saved settings
  rp2040.fifo.pop();

  pio_usb_configuration_t pio_cfg = PIO_USB_DEFAULT_CONFIG;
  pio_cfg.pin_dp = PIN_USB_HOST_DP;
  USBHost.configure_pio_usb(1, &pio_cfg);

  // Run the host stack on root hub port 1, the PIO-USB port
  USBHost.begin(1);

  quokkadb_usb_setup();
}

void loop1() {
  USBHost.task();
  quokkadb_usb_loop();
}
