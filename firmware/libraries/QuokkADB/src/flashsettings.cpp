//---------------------------------------------------------------------------
//  HIDHopper ADB
//  This project is based on QuokkaADB:
//
//	QuokkaADB ADB keyboard and mouse adapter
//
//	   Copyright (C) 2017 bbraun
//	   Copyright (C) 2021-2022 akuker
//     Copyright (C) 2022 Rabbit Hole Computing LLC
//
//  This file is part of the QuokkaADB project.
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
//  with the file. If not, see <https://www.gnu.org/licenses/>.
//
//---------------------------------------------------------------------------
#include "flashsettings.h"
#include <EEPROM.h>

// The core's EEPROM library keeps a copy of the settings in RAM and writes
// it to the last flash sector on commit(). The commit stops the other core
// while the flash write runs. If the commit stopped the ADB core while it
// held the ADB data line low, the long low level would reset the ADB bus.
// So the ADB core does the save itself, between two ADB commands.
void FlashSettings::init(void)
{
    EEPROM.begin(sizeof(QuokkADBSettings));
    EEPROM.get(0, _settings);

    if (_settings.magic_number != QUOKKADB_SETTINGS_MAGIC_NUMBER)
    {
        // set default values
        memset(&_settings, 0, sizeof(_settings));
        _settings.magic_number = QUOKKADB_SETTINGS_MAGIC_NUMBER;
        _settings.led_on = 1;
    }

}

void FlashSettings::save(void)
{
    EEPROM.put(0, _settings);
    EEPROM.commit();
}

void FlashSettings::save_if_pending(void)
{
    if (_save_pending)
    {
        _save_pending = false;
        save();
    }
}
