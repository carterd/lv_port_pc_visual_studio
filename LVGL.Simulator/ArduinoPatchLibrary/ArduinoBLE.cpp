#include "ArduinoBLE.h"
#include "ArduinoBLETester.h""

std::unordered_map<String, BLEDeviceState> BLEDevice::deviceState;
std::unordered_map<String, BLECharacteristicState> BLECharacteristic::characteristicState;

//
//  BLELocalDevice -----------------------------------------------------------------
//

BLECharacteristic::BLECharacteristic(String uuid) {
    this->uuid = uuid;
}

int BLECharacteristic::writeValue(uint8_t value[], int length, bool withResponse)
{
    return true;
}

int BLECharacteristic::writeValue(uint16_t value, bool withResponse) {
    if (this->characteristicState.find(this->uuid) != this->characteristicState.end()) {
        this->characteristicState[uuid].writeValue = value;
    }
    ArduinoBLETester::characteristicWriteValue(this->uuid, value, withResponse);
    return true;
}

int BLECharacteristic::readValue(uint8_t value[], int length)
{
    //if (this->characteristicState.find(this->uuid) != this->characteristicState.end()) {
    //    memcpy(value, this->characteristicState[uuid].readValue, length > 0 && length <= 32 ? length : 32);
    //}
    ArduinoBLETester::characteristicReadValue(this->uuid, value, length);
    return length;
}

bool BLECharacteristic::canSubscribe() {
    return true;
};

bool BLECharacteristic::subscribe() {
    return true;
}

void BLECharacteristic::setEventHandler(int event, BLECharacteristicEventHandler eventHandler) {
    if (this->characteristicState.find(this->uuid) != this->characteristicState.end()) {
        this->characteristicState[uuid].eventHandlers[event] = eventHandler;
    }
    ArduinoBLETester::characteristicSetEventHandler(this->uuid, event, eventHandler);
}

//
//  BLELocalDevice -----------------------------------------------------------------
//

BLEDevice::BLEDevice()
{
}

BLEDevice::BLEDevice(String address, String deviceName, String localName)
{
    this->s_address = address;
    this->s_deviceName = deviceName;
    this->s_localName = localName;
    if (this->deviceState.find(this->s_address) == this->deviceState.end()) {
        this->deviceState[this->s_address] = BLEDeviceState();
    }
}

BLEDevice& BLEDevice::operator=(const BLEDevice& other)
{
    this->s_address = other.s_address;
    this->s_deviceName = other.s_deviceName;
    this->s_localName = other.s_localName;
    return *this;
}

BLEDevice::operator bool() const
{
    return this->s_address.size() > 0;
}

bool BLEDevice::hasLocalName() {
    return this->s_localName.size() > 0;
}

BLECharacteristic BLEDevice::characteristic(const char* uuid)
{
    if (this->deviceState.find(this->s_address) != this->deviceState.end()) {
        std::unordered_map<String, BLECharacteristic>& characteristics = this->deviceState[this->s_address].characteristics;
        if (characteristics.find(String(uuid)) == characteristics.end()) {
            characteristics[String(uuid)] = BLECharacteristic(uuid);
            return characteristics[String(uuid)];
        }
    }
    return BLECharacteristic();
}

std::string BLEDevice::deviceName()
{
    return this->s_deviceName;
}

std::string BLEDevice::address()
{
    return this->s_address;
}

std::string BLEDevice::localName()
{
    return this->s_localName;
}

bool BLEDevice::connect() {
    if (this->deviceState.find(this->s_address) != this->deviceState.end()) {
        bool& connected = this->deviceState[this->s_address].connected;
        connected = true;
        return true;
    }
    return false;
}

bool BLEDevice::discoverAttributes() {
    return true;
}

bool BLEDevice::discoverService(const char* uuid) {
    if (this->deviceState.find(this->s_address) != this->deviceState.end()) {
        std::unordered_map<String, BLEService>& services = this->deviceState[this->s_address].services;
        if (services.find(uuid) != services.end()) {
            return true;
        }
    }
    return false;
};

bool BLEDevice::hasService(const char* uuid) {
    if (this->deviceState.find(this->s_address) != this->deviceState.end()) {
        std::unordered_map<String, BLEService>& services = this->deviceState[this->s_address].services;
        if (services.find(uuid) != services.end()) {
            return true;
        }
    }
    return false;
};

bool BLEDevice::disconnect() {
    if (this->deviceState.find(this->s_address) != this->deviceState.end()) {
        bool& connected = this->deviceState[this->s_address].connected;
        connected = false;
        return true;
    }
    return false;
};

void BLEDevice::poll() {

};

void BLEDevice::poll(unsigned long timeout) {

};

bool BLEDevice::connected() {
    if (this->deviceState.find(this->s_address) != this->deviceState.end()) {
        bool& connected = this->deviceState[this->s_address].connected;
        return connected;
    }
    return false;
};

void BLEDevice::_testAddService(const char* uuid) {
    if (this->deviceState.find(this->s_address) != this->deviceState.end()) {
        std::unordered_map<String, BLEService>& services = this->deviceState[this->s_address].services;
        services[String(uuid)] = BLEService();
    }
}

//
//  BLELocalDevice -----------------------------------------------------------------
//

void BLELocalDevice::setEventHandler(BLEDeviceEvent event, BLEDeviceEventHandler eventHandler) {
    this->_eventHandler[event] = eventHandler;
}

int BLELocalDevice::begin() {
    return this->_begin;
}

void BLELocalDevice::end() {

}

void BLELocalDevice::poll() {
};

void BLELocalDevice::poll(unsigned long timeout) {
};

bool BLELocalDevice::connected() {
    return this->_connected;
};

bool BLELocalDevice::disconnect() {
    return this->_disconnect;
};

int BLELocalDevice::scan(bool withDuplicates) {
    this->_scan_called = true;
    return this->_scan;
};

void BLELocalDevice::stopScan() {
    this->_scan_called = false;
};

BLEDevice BLELocalDevice::available() {
    BLEDevice available = this->_available;
    if (available) {
        this->_available = BLEDevice();
    }
    return available;
}


//
// The BLE root local device
//
BLELocalDevice BLE;
