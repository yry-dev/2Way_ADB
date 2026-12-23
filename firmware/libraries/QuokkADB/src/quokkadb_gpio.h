//---------------------------------------------------------------------------
//  HIDHopper ADB
//  Copyright 2023 Tech by Androda, LLC
//  This project is based on adbuino and QuokkADB:
//
//	QuokkADB ADB keyboard and mouse adapter
//
//     Copyright (C) 2022 Rabbit Hole Computing LLC
//
//  This file is part of QuokkADB.
//
//  This file is free software: you can redistribute it and/or modify it under 
//  the terms of the GNU General Public License as published by the Free 
//  Software Foundation, either version 3 of the License, or (at your option) 
// any later version.
//
//  This file is distributed in the hope that it will be useful, but WITHOUT ANY 
//  WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS 
//  FOR A PARTICULAR PURPOSE. See the GNU General Public License for more 
//  details.
//
//  You should have received a copy of the GNU General Public License along 
//  with this file. If not, see <https://www.gnu.org/licenses/>.
//
//  Portions of this code were originally released under a Modified BSD 
//  License. See LICENSE in the root of this repository for more info.
//
//----------------------------------------------------------------------------



#pragma once
#include "stdlib.h"
#include "hardware/gpio.h"


// Status LED: the XIAO RP2350 user LED. A low level turns it on.
#define LED_GPIO     25
#define LED_ON()    gpio_put(LED_GPIO, false)
#define LED_OFF()   gpio_put(LED_GPIO, true)

// ADB GPIOs
// ADB out drives the gate of a 2N7000 transistor. A high level on the pin
// pulls the ADB data line low, so the pin is low when the bus is released.
#define ADB_IN_GPIO   3
#define ADB_OUT_GPIO  2
#define ADB_OUT_HIGH() gpio_put(ADB_OUT_GPIO, false)
#define ADB_OUT_LOW()  gpio_put(ADB_OUT_GPIO, true)
#define ADB_OUT_IS_RELEASED() (!gpio_get_out_level(ADB_OUT_GPIO))
#define ADB_IN_GET() (gpio_get(ADB_IN_GPIO))

// The debug serial port is Serial1, TX on GPIO0. The board option
// "Debug Port: Serial1" sends printf output to it.

void adb_gpio_init(void);
void led_gpio_init(void);
void led_blink(uint8_t times);


inline void led_on(void) {
    LED_ON();
}

inline void led_off(void) {
    LED_OFF();
}