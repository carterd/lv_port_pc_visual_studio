#include "..\..\..\..\Arduino\BTSpecializedDisplay\src\dev\BluetoothBikeController.h"

#include <lvgl.h>

void BluetoothBikeController::init() {
    this->scanning = false;
    this->scannedDeviceAvailable = false;
    this->connected = false;
}

bool BluetoothBikeController::startScan() {
    // Scans are not possible if already connected to the device
    if (this->connected) return false;
    if (this->scanning) return true;

    this->scanning = true;
    this->scannedDeviceAvailable = false;
    return true;
}

bool BluetoothBikeController::continueScan() {
    // Scans are not possible if already connected to the device
    if (this->connected) return false;

    this->scannedDeviceAvailable = false;
    return true;
}

bool BluetoothBikeController::stopScan() {
    // Scans are not possible if already connected to the device
    if (this->connected) return false;
    if (!this->scanning) return true;

    this->scanning = false;
    this->scannedDeviceAvailable = false;
    return true;

}

bool BluetoothBikeController::connect(BLEDevice* bleDevice) {
    if (this->connected) return true;
    this->stopScan();

    this->scannedDeviceAvailable = false;
    this->connectedBikeType = BikeType::GEN2;
    this->connected = true;
    return true;
}

bool BluetoothBikeController::disconnect()
{
    if (this->connected) {
        this->connected = false;
        return true;
    }
    return true;
}

BluetoothBikeController::BluetoothBikeController()
{
    this->listener_obj = NULL;
    this->scanning = false;
    this->scannedDevice = BLEDevice("", "", "");
    this->scannedDeviceAvailable = false;
    this->connected = false;
}

BluetoothBikeController::~BluetoothBikeController()
{

}

void BluetoothBikeController::checkForChange() {
    if (this->scanning && this->scannedDeviceAvailable) {
        if (this->scannedDevice) {
            lv_event_send(this->listener_obj, LV_EVENT_REFRESH, &(this->scannedDevice));
        }
    }
    if (this->connected) {
        //this->connectedDevice.poll(20);
        // Currently we can't tell if the poll has detected any changes soo simply keep REFRESHING every 20ms
        if (this->listener_obj) {
            lv_event_send(this->listener_obj, LV_EVENT_REFRESH, this);
        }
    }
}

bool BluetoothBikeController::readBatterySerialNumber()
{
    return true;
}

bool BluetoothBikeController::readBatteryConnected()
{
    return true;
}

bool BluetoothBikeController::subscribeEbikeNotifications()
{
    return true;
}

bool BluetoothBikeController::readEbikeValue(int ebikeStatusArea, int ebikeStatusParameter)
{
    return true;
}
