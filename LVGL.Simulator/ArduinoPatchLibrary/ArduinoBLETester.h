#pragma once

#include "ArduinoBLE.h"
#include "..\..\..\..\..\Arduino\BTSpecializedDisplay\src\dev\BluetoothBikeDefinitions.h"
#include "..\..\..\..\..\Arduino\BTSpecializedDisplay\src\dev\BluetoothBikeState.h"

class BLEDevice;

class ArduinoBLETester {
private:
    static EbikeStatusArea writeKeyEbikeStatusArea;
    static EbikeStatusBattery writeKeyEbikeStatusBattery;
    static EbikeStatusMotor writeKeyEbikeStatusMotor;
    static EbikeStatusOther writeKeyEbikeStatusOther;

    static BikeState bikeState;

    static BLECharacteristicEventHandler cscMeasurementEventHandler;


public:
    static void update();

    static void scanning();

    static void scanDiscoveresBLEDevice(BLEDevice* bleDevice);

    static void characteristicWriteValue(String uuid, uint16_t value, bool withResponse);

    static void characteristicReadValue(String uuid, uint8_t value[], int length);

    static void characteristicSetEventHandler(String uuid, int event, BLECharacteristicEventHandler eventHandler);

    static void cscMeasurementEvent(BLEDevice device, BLECharacteristic characteristic);

    static BikeState getBikeState() { return ArduinoBLETester::bikeState; }

    static void setBikeState(BikeState bikeState) { ArduinoBLETester::bikeState = bikeState; }
};
