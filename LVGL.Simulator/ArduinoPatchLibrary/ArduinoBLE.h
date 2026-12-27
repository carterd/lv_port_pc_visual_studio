#pragma once

#include <Arduino.h>
#include <string>
#include <unordered_map>

enum BLECharacteristicEvent {
    BLESubscribed = 0,
    BLEUnsubscribed = 1,
    //BLERead = 2, // defined in BLEProperties.h
    BLEWritten = 3,
    BLEUpdated = BLEWritten, // alias

    BLECharacteristicEventLast
};


class BLECharacteristic;
class BLEDevice;

typedef void (*BLECharacteristicEventHandler)(BLEDevice device, BLECharacteristic characteristic);

extern std::unordered_map<String, uint64_t> BLECharacteristic_writeValues;
extern std::unordered_map<String, uint64_t> BLECharacteristic_readValues;

class BLEService {

};

class BLECharacteristicState {
public:
    std::unordered_map<int, BLECharacteristicEventHandler> eventHandlers;
    bool subscribe = true;
    bool canSubscribe = true;
    uint16_t writeValue;
    uint8_t readValue[32];
};

class BLECharacteristic
{
public:
    String uuid;
    static std::unordered_map<String, BLECharacteristicState> characteristicState;

public:
    BLECharacteristic(String uuid = "");
    int writeValue(uint8_t value[], int length, bool withResponse = true);
    int writeValue(uint16_t value, bool withResponse = true);
    int readValue(uint8_t value[], int length);
    bool canSubscribe();
    bool subscribe();
    void setEventHandler(int event, BLECharacteristicEventHandler eventHandler);
};

class BLEDeviceState {
public:
    bool connected = false;
    std::unordered_map<String, BLECharacteristic> characteristics;
    std::unordered_map<String, BLEService> services;
};

class BLEDevice
{
public:
    String s_deviceName;
    String s_address;
    String s_localName;

    static std::unordered_map<String, BLEDeviceState> deviceState;
public:
    BLEDevice();
    BLEDevice(String address, String deviceName, String localName);
    BLEDevice& operator=(const BLEDevice& other);
    operator bool() const;
    String deviceName();
    String address();
    String localName();
    bool hasLocalName();
    bool connect();
    bool discoverAttributes();
    bool discoverService(const char* serviceUuid);
    bool hasService(const char* uuid);
    BLECharacteristic characteristic(const char* uuid);
    bool disconnect();
    void poll();
    void poll(unsigned long timeout);
    bool connected();

    void _testAddService(const char* uuid);
};

typedef void (*BLEDeviceEventHandler)(BLEDevice device);

enum BLEDeviceEvent {
    BLEConnected = 0,
    BLEDisconnected = 1,
    BLEDiscovered = 2,
    BLEDeviceLastEvent
};

class BLELocalDevice {
public:
    std::unordered_map<BLEDeviceEvent, BLEDeviceEventHandler> _eventHandler;
    int _begin = 1;
    int _scan = 1;
    bool _connected = true;
    bool _disconnect = true;
    BLEDevice _available;
    bool _scan_called = false;
public:
    void setEventHandler(BLEDeviceEvent event, BLEDeviceEventHandler eventHandler);
    int begin();
    void end();

    virtual void poll();
    virtual void poll(unsigned long timeout);

    virtual bool connected();
    virtual bool disconnect();

    virtual int scan(bool withDuplicates = false);
    virtual void stopScan();

    virtual BLEDevice available();
};

extern BLELocalDevice BLE;
