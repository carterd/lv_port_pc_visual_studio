#include "ArduinoBLETester.h"

#include "..\..\..\..\..\Arduino\BTSpecializedDisplay\src\dev\BluetoothBikeDefinitions.h"
#include "ArduinoBLE.h"
#include <string>

BikeState ArduinoBLETester::bikeState;
EbikeStatusArea ArduinoBLETester::writeKeyEbikeStatusArea;
EbikeStatusBattery ArduinoBLETester::writeKeyEbikeStatusBattery;
EbikeStatusMotor ArduinoBLETester::writeKeyEbikeStatusMotor;
EbikeStatusOther ArduinoBLETester::writeKeyEbikeStatusOther;

BLECharacteristicEventHandler ArduinoBLETester::cscMeasurementEventHandler;

void ArduinoBLETester::update()
{
    if (BLE._scan_called) {

    }
}

void ArduinoBLETester::scanning()
{
}

void ArduinoBLETester::scanDiscoveresBLEDevice(BLEDevice* bleDevice)
{
    // Test we are infact scanning
    if (BLE._scan_called) {
        BLE._available = *bleDevice;
    }
}

void ArduinoBLETester::characteristicWriteValue(String uuid, uint16_t value, bool withResponse)
{
    if (uuid == UUID_SPECIALIZED_READ_KEY_CHARACTERISTIC_GEN1) {
        uint8_t statusArea = value & 0xff;
        ArduinoBLETester::writeKeyEbikeStatusArea = static_cast<EbikeStatusArea>(statusArea);
        uint8_t statusAttribute = (value >> 8) & 0xff;
        switch (ArduinoBLETester::writeKeyEbikeStatusArea) {
        case EbikeStatusArea::BATTERY: {
                ArduinoBLETester::writeKeyEbikeStatusBattery = static_cast<EbikeStatusBattery>(statusAttribute);
            } break;
        case EbikeStatusArea::MOTOR: {
                ArduinoBLETester::writeKeyEbikeStatusMotor = static_cast<EbikeStatusMotor>(statusAttribute);
            } break;
        case EbikeStatusArea::OTHER: {
                ArduinoBLETester::writeKeyEbikeStatusOther = static_cast<EbikeStatusOther>(statusAttribute);
            } break;
        }
    }
    if (uuid == UUID_SPECIALIZED_WRITE_KEY_VALUE_CHARACTERISTIC_GEN1) {
    }
}

void ArduinoBLETester::characteristicSetEventHandler(String uuid, int event, BLECharacteristicEventHandler eventHandler) {
    if (uuid == UUID_CSC_MEASUREMENT_CHARACTERISTIC) {
        ArduinoBLETester::cscMeasurementEventHandler = eventHandler;
    }
}

void ArduinoBLETester::cscMeasurementEvent(BLEDevice device, BLECharacteristic characteristic)
{
    if (cscMeasurementEventHandler) {
        cscMeasurementEventHandler(device, characteristic);
    }
}

void uint32ToBuffer(uint8_t buffer[], int offset, uint32_t data) {
    buffer[offset] = data & 0xFF;
    buffer[offset + 1] = (data >> 8) & 0xFF;
    buffer[offset + 2] = (data >> 16) & 0xFF;
    buffer[offset + 3] = (data >> 24) & 0xFF;
}
void uint16ToBuffer(uint8_t buffer[], int offset, uint16_t data) {
    buffer[offset] = data & 0xFF;
    buffer[offset + 1] = (data >> 8) & 0xFF;
}

void ArduinoBLETester::characteristicReadValue(String uuid, uint8_t value[], int length)
{
    if (uuid == UUID_CSC_MEASUREMENT_CHARACTERISTIC) {
        value[0] = 0;
        value[0] |= static_cast<int>(CscMeasurementBit::CSC_WHEEL_REV_BIT);
        // SpeedCadenceReading WHEEL_ROTATIONS
        uint32_t wheelRotations = ArduinoBLETester::bikeState.getStateAttribute(BikeStateAttributeIndex::WHEEL_ROTATIONS).bikeStateAttributeValue.cscReading.rotationCount;
        uint32_t timeStampWheel = ArduinoBLETester::bikeState.getStateAttribute(BikeStateAttributeIndex::WHEEL_ROTATIONS).bikeStateAttributeValue.cscReading.eventTime;
        uint32ToBuffer(value, 1, wheelRotations); // ROTATIONS
        uint16ToBuffer(value, 5, timeStampWheel);

        uint16_t crankRotations = ArduinoBLETester::bikeState.getStateAttribute(BikeStateAttributeIndex::CRANK_ROTATIONS).bikeStateAttributeValue.cscReading.rotationCount;
        uint32_t timeStampCranks = ArduinoBLETester::bikeState.getStateAttribute(BikeStateAttributeIndex::CRANK_ROTATIONS).bikeStateAttributeValue.cscReading.eventTime;
        value[0] |= static_cast<int>(CscMeasurementBit::CSC_CRANK_REV_BIT);
        uint16ToBuffer(value, 7, crankRotations);
        uint16ToBuffer(value, 9, timeStampCranks);
    }
    if (uuid == UUID_SPECIALIZED_READ_VALUE_CHARACTERISTIC_GEN1) {
        value[0] = static_cast<uint8_t>(ArduinoBLETester::writeKeyEbikeStatusArea);
        switch (ArduinoBLETester::writeKeyEbikeStatusArea) {
        case EbikeStatusArea::BATTERY: {
            value[1] = static_cast<uint8_t>(ArduinoBLETester::writeKeyEbikeStatusBattery);
            switch (ArduinoBLETester::writeKeyEbikeStatusBattery) {
            case EbikeStatusBattery::CHARGE_PERCENT: {auto state = ArduinoBLETester::bikeState.getStateAttribute(BikeStateAttributeIndex::BATTERY_CHARGE_PERCENT).bikeStateAttributeValue.valueUint8;  memcpy(&(value[2]), &(state), 1); } break;
            }
        } break;
        case EbikeStatusArea::MOTOR: {
            value[1] = static_cast<uint8_t>(ArduinoBLETester::writeKeyEbikeStatusMotor);
            switch (ArduinoBLETester::writeKeyEbikeStatusMotor) {
            case EbikeStatusMotor::ASSIST_LEVEL: {auto state = ArduinoBLETester::bikeState.getStateAttribute(BikeStateAttributeIndex::MOTOR_ASSIST_LEVEL).bikeStateAttributeValue.valueUint16; memcpy(&(value[2]), &(state), 2); } break;
            case EbikeStatusMotor::RIDER_POWER: {
                static float offset = 0;
                auto state = ArduinoBLETester::bikeState.getStateAttribute(BikeStateAttributeIndex::RIDER_POWER).bikeStateAttributeValue.valueUint16;
                state = (rand() % 500) + offset;
                offset += 0.1;
                if (state > 2000) { offset = 0; }
                memcpy(&(value[2]), &(state), 2);
            } break;
            case EbikeStatusMotor::MOTOR_POWER: {auto state = ArduinoBLETester::bikeState.getStateAttribute(BikeStateAttributeIndex::MOTOR_POWER).bikeStateAttributeValue.valueUint16; memcpy(&(value[2]), &(state), 2); } break;
            case EbikeStatusMotor::ODOMETER: {auto state = ArduinoBLETester::bikeState.getStateAttribute(BikeStateAttributeIndex::MOTOR_ODOMETER).bikeStateAttributeValue.valueUint32; memcpy(&(value[2]), &(state), 4); } break;
            }
        } break;
        case EbikeStatusArea::OTHER: {
            value[1] = static_cast<uint8_t>(ArduinoBLETester::writeKeyEbikeStatusOther);
            switch (ArduinoBLETester::writeKeyEbikeStatusOther) {
            case EbikeStatusOther::BIKE_SERIAL_NO: {auto state = ArduinoBLETester::bikeState.getStateAttribute(BikeStateAttributeIndex::BIKE_SERIAL_NUMBER).bikeStateAttributeValue.valueNumberString.value;  memcpy(&(value[2]), &(state), 20); } break;
            case EbikeStatusOther::BIKE_ON_OFF:    {auto state = ArduinoBLETester::bikeState.getStateAttribute(BikeStateAttributeIndex::BIKE_ON_OFF_STATE).bikeStateAttributeValue.valueUint8;  memcpy(&(value[2]), &(state), 1); } break;
            case EbikeStatusOther::WHEEL_CIRCUMFERENCE:    {auto state = ArduinoBLETester::bikeState.getStateAttribute(BikeStateAttributeIndex::WHEEL_CIRCUMFERENCE).bikeStateAttributeValue.valueUint16;  memcpy(&(value[2]), &(state), 2); } break;
            }
        } break;
        }
    }
}
