#pragma once

#include <Arduino.h>
#include "..\..\..\..\Arduino\BTSpecializedDisplay\src\dev\BluetoothController.h"

class TestBluetoothBikeController : public BluetoothController
{
public:
    TestBluetoothBikeController(BluetoothBike* bluetoothBike, BluetoothHeartRateMonitor* bluetoothHeartRateMonitor, BluetoothScanner* bluetoothScanner, bool connectionRequiresScanStop);
    void addBLEDevice(BLEDevice* bleDetails);
    void testDisconnect();
};
