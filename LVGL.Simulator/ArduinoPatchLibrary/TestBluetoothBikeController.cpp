#include "TestBluetoothBikeController.h"

TestBluetoothBikeController::TestBluetoothBikeController(BluetoothBike* bluetoothBike, BluetoothHeartRateMonitor* bluetoothHeartRateMonitor, BluetoothScanner* bluetoothScanner, bool connectionRequiresScanStop) :
    BluetoothController(bluetoothBike, bluetoothHeartRateMonitor, bluetoothScanner, connectionRequiresScanStop)
{
    
}

void TestBluetoothBikeController::addBLEDevice(BLEDevice* bleDevice)
{
    //this->scannedDeviceAvailable = true;
    //this->scannedDevice = *bleDevice;
    //this->connectedBikeType = BikeType::GEN1;

    //this->connectedBikeState.batteryConnected = true;
    //this->connectedBikeState.batteryCapacity = 55;
    //this->connectedBikeState.batteryChargePercent = 55;
    //this->connectedBikeState.motorAssistLevel = 3;
    //this->connectedBikeState.bikeOnOffState = 0x01;
}

void TestBluetoothBikeController::testDisconnect()
{
    //this->connected = false;
}
