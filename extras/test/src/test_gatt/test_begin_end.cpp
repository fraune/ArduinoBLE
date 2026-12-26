/*
  This file is part of the ArduinoBLE library.
  Copyright (c) 2018 Arduino SA. All rights reserved.

  This library is free software; you can redistribute it and/or
  modify it under the terms of the GNU Lesser General Public
  License as published by the Free Software Foundation; either
  version 2.1 of the License, or (at your option) any later version.

  This library is distributed in the hope that it will be useful,
  but WITHOUT ANY WARRANTY; without even the implied warranty of
  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
  Lesser General Public License for more details.

  You should have received a copy of the GNU Lesser General Public
  License along with this library; if not, write to the Free Software
  Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA  02110-1301  USA
*/

#include <catch2/catch_test_macros.hpp>

#define private public
#define protected public

#include "BLECharacteristic.h"
#include "BLEProperty.h"
#include "BLEService.h"
#include "GATT.h"

// CI runs these tests with Valgrind, which also reports memory that is
// used after it was freed or that is never freed.

TEST_CASE("GATT can be started and stopped repeatedly", "[ArduinoBLE::GATT]")
{
  WHEN("The sketch has no services")
  {
    for (int i = 0; i < 3; i++) {
      GATT.begin();
      REQUIRE(GATT.attributeCount() > 0);
      GATT.end();
      REQUIRE(GATT.attributeCount() == 0);
    }
  }

  WHEN("GATT is stopped twice")
  {
    GATT.begin();
    GATT.end();
    GATT.end();
    REQUIRE(GATT.attributeCount() == 0);
  }

  WHEN("The sketch has a service")
  {
    static BLEService service("180F");
    static BLECharacteristic characteristic("2A19", BLERead, 1);

    for (int i = 0; i < 3; i++) {
      GATT.begin();
      unsigned int builtIn = GATT.attributeCount();

      service.addCharacteristic(characteristic);
      GATT.addService(service);
      // one service, one characteristic declaration, one value
      REQUIRE(GATT.attributeCount() == builtIn + 3);

      GATT.end();
      REQUIRE(GATT.attributeCount() == 0);
    }
  }

  WHEN("The sketch creates a new service every time")
  {
    for (int i = 0; i < 3; i++) {
      GATT.begin();

      BLEService service("180F");
      BLECharacteristic characteristic("2A19", BLERead, 1);
      service.addCharacteristic(characteristic);
      GATT.addService(service);

      GATT.end();
      // only the sketch still uses them, so they are deleted with its objects
      REQUIRE(service._local->_refCount == 1);
      REQUIRE(characteristic._local->_refCount == 1);
    }
  }

  WHEN("The sketch's service is gone before GATT is stopped")
  {
    GATT.begin();
    {
      BLEService service("180F");
      BLECharacteristic characteristic("2A19", BLERead, 1);
      service.addCharacteristic(characteristic);
      GATT.addService(service);
    }
    GATT.end();
    REQUIRE(GATT.attributeCount() == 0);
  }
}
