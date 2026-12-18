//-------------------------------------------------------------
// File : TelemetryJson.cpp
// Author : JongOh Kim + ChatGPT
// Date : 2026-08-09
// Project : SVEMS
// Version : 0.6.0
// Description : Telemetry JSON Serializer
//-------------------------------------------------------------

#include "TelemetryJson.h"

#include <ArduinoJson.h>

#include "EpeverStatusParser.h"

namespace
{
    const char* HttpStateToString(
        uint8_t state)
    {
        switch (state)
        {
            case 0U:
                return "Ready";

            case 1U:
                return "Sending";

            case 2U:
                return "Retry";

            default:
                return "Unknown";
        }
    }
}

namespace SVEMS::Telemetry
{
    static const char* ToString(
        TelemetryState state)
    {
        switch (state)
        {
            case TelemetryState::Online:
                return "Online";

            case TelemetryState::Stale:
                return "Stale";

            case TelemetryState::Offline:
            default:
                return "Offline";
        }
    }

    bool TelemetryJson::Serialize(
        const TelemetryData& data,
        String& output)
    {
        JsonDocument doc;

        char timestamp[24];

        snprintf(
            timestamp,
            sizeof(timestamp),
            "%04u-%02u-%02uT%02u:%02u:%02u",
            static_cast<unsigned>(
                data.timestamp.year),
            static_cast<unsigned>(
                data.timestamp.month),
            static_cast<unsigned>(
                data.timestamp.day),
            static_cast<unsigned>(
                data.timestamp.hour),
            static_cast<unsigned>(
                data.timestamp.minute),
            static_cast<unsigned>(
                data.timestamp.second));

        doc["timestamp"] =
            timestamp;

        //---------------------------------------------------------
        // Solar
        //---------------------------------------------------------

        JsonObject solar =
            doc["solar"].to<JsonObject>();

        solar["voltage"] =
            data.solar.voltage;

        solar["current"] =
            data.solar.current;

        solar["power"] =
            data.solar.power;

        doc["solar"]["dailyEnergy"] =
            data.solar.dailyEnergy;

        doc["solar"]["totalEnergy"] =
            data.solar.totalEnergy;

        solar["stage"] =
            EpeverStatusParser::ToString(
                data.solar.stage);

        solar["input"] =
            EpeverStatusParser::ToString(
                data.solar.inputVoltage);

        solar["online"] =
            data.solar.online;

        //---------------------------------------------------------
        // Battery
        //---------------------------------------------------------

        JsonObject battery =
            doc["battery"].to<JsonObject>();

        battery["voltage"] =
            data.battery.voltage;

        battery["current"] =
            data.battery.current;

        battery["power"] =
            data.battery.power;

        battery["soc"] =
            data.battery.soc;

        battery["remainingCapacity"] =
            data.battery.remainingCapacity;

        battery["totalCapacity"] =
            data.battery.totalCapacity;

        battery["temperature"] =
            data.battery.temperature;

        battery["cell1"] =
            data.battery.cellVoltage[0];

        battery["cell2"] =
            data.battery.cellVoltage[1];

        battery["cell3"] =
            data.battery.cellVoltage[2];

        battery["cell4"] =
            data.battery.cellVoltage[3];

        battery["online"] =
            data.battery.online;

        // PowerBank 충전 보호 상태
        // true  = 충전 차단 (GPIO42 HIGH)
        // false = 충전 허용 (GPIO42 LOW)
        battery["chargeProtectionActive"] =
            data.battery.chargeProtectionActive;

        //---------------------------------------------------------
        // Load
        //---------------------------------------------------------

        JsonObject load =
            doc["load"].to<JsonObject>();

        load["voltage"] =
            data.load.voltage;

        load["current"] =
            data.load.current;

        load["power"] =
            data.load.power;

        load["online"] =
            data.load.online;

        //---------------------------------------------------------
        // Temperature
        //---------------------------------------------------------

        JsonObject temperature =
            doc["temperature"].to<JsonObject>();

        temperature["battery"] =
            data.temperature.battery;

        temperature["bms"] =
            data.temperature.bms;

        temperature["powerBankExternal"] =
            data.temperature.powerBankExternal;

        temperature["controller"] =
            data.temperature.controller;

        temperature["controllerBoard"] =
            data.temperature.controllerBoard;

        temperature["cabinState"] =
            ToString(
                data.temperature.cabinState
            );

        temperature["powerBankState"] =
            ToString(
                data.temperature.powerBankState
            );

        temperature["controllerState"] =
            ToString(
                data.temperature.controllerState
            );
            
        //---------------------------------------------------------
        // Environment
        //---------------------------------------------------------

        JsonObject environment =
            doc["environment"].to<JsonObject>();

        environment["temperature"] =
            data.environment.cabinTemperature;

        environment["humidity"] =
            data.environment.cabinHumidity;

        environment["online"] =
            data.environment.online;

        //---------------------------------------------------------
        // Communication
        //---------------------------------------------------------

        JsonObject communication =
            doc["communication"].to<JsonObject>();

        communication["rs485"] =
            data.communication.rs485Ready;

        communication["modbus"] =
            data.communication.modbusReady;

        communication["rs485CommunicationError"] =
            data.communication.rs485CommunicationError;

        communication["modbusCommunicationError"] =
            data.communication.modbusCommunicationError;

        communication["solarState"] =
            ToString(
                data.communication.solarState
            );

        communication["solarTimeout"] =
            data.communication.solarTimeoutCount;

        communication["solarOffline"] =
            data.communication.solarOfflineCount;

        communication["chargeState"] =
            ToString(
                data.communication.chargeState
            );

        communication["chargeTimeout"] =
            data.communication.chargeTimeoutCount;

        communication["chargeOffline"] =
            data.communication.chargeOfflineCount;

        JsonObject modbusErrors =
            communication["modbusErrors"]
                .to<JsonObject>();

        modbusErrors["noResponse"] =
            data.communication.modbusNoResponseCount;

        modbusErrors["frameTooShort"] =
            data.communication.modbusFrameTooShortCount;

        modbusErrors["invalidSlave"] =
            data.communication.modbusInvalidSlaveCount;

        modbusErrors["invalidFunction"] =
            data.communication.modbusInvalidFunctionCount;

        modbusErrors["invalidLength"] =
            data.communication.modbusInvalidLengthCount;

        modbusErrors["crcError"] =
            data.communication.modbusCrcErrorCount;

        modbusErrors["exception"] =
            data.communication.modbusExceptionCount;

        modbusErrors["invalidByteCount"] =
            data.communication.modbusInvalidByteCount;

        communication["bmsOffline"] =
            data.communication.bmsOfflineCount;

        JsonObject http =
            communication["http"].to<JsonObject>();

        http["online"] =
            data.communication.http.online;

        http["state"] =
            HttpStateToString(
                data.communication.http.state);
        
        http["success"] =
            data.communication.http.successCount;

        http["failure"] =
            data.communication.http.failureCount;

        http["consecutiveFailures"] =
            data.communication.http.consecutiveFailures;

        http["maxConsecutiveFailures"] =
            data.communication.http.maxConsecutiveFailures;

        http["lastErrorCode"] =
            data.communication.http.lastErrorCode;

        //---------------------------------------------------------
        // System
        //---------------------------------------------------------

        JsonObject system =
            doc["system"].to<JsonObject>();

        system["deviceId"] =
            data.system.deviceId;

        system["uptime"] =
            data.system.uptimeSeconds;

        system["bootCount"] =
            data.system.bootCount;

        system["resetReason"] =
            data.system.resetReason;

        system["wifi"] =
            data.system.wifiConnected;

        system["rssi"] =
            data.system.wifiRssi;

        system["deviceCount"] =
            data.system.deviceCount;

        system["deviceTotal"] =
            data.system.deviceTotal;

        system["counterResetCount"] =
            data.system.counterResetCount;

        JsonObject deviceConfig =
            doc["deviceConfig"].to<JsonObject>();

        deviceConfig["mppt"] =
            data.deviceConfig.mppt;

        deviceConfig["bms"] =
            data.deviceConfig.bms;

        deviceConfig["sht40"] =
            data.deviceConfig.sht40;

        deviceConfig["rtc"] =
            data.deviceConfig.rtc;

        JsonObject deviceStatus =
            doc["deviceStatus"].to<JsonObject>();

        deviceStatus["mppt"] =
            data.deviceStatus.mppt;

        deviceStatus["bms"] =
            data.deviceStatus.bms;

        deviceStatus["sht40"] =
            data.deviceStatus.sht40;

        deviceStatus["rtc"] =
            data.deviceStatus.rtc;

        //---------------------------------------------------------
        // Vehicle
        //---------------------------------------------------------

        JsonObject vehicle =
            doc["vehicle"].to<JsonObject>();

        vehicle["active"] =
            data.vehicle.active;

        vehicle["voltage"] =
            data.vehicle.voltage;

        vehicle["reverseChargeEnabled"] =
            data.vehicle.reverseChargeEnabled;

        vehicle["reverseChargeMode"] =
            data.vehicle.reverseChargeMode;

        vehicle["reverseChargeState"] =
            data.vehicle.reverseChargeState;

        vehicle["reverseChargeSafety"] =
            data.vehicle.reverseChargeSafety;

        // Vehicle SOC telemetry concept
        vehicle["soc"] =
            data.vehicle.soc;

        vehicle["socValid"] =
            data.vehicle.socValid;
        
        //---------------------------------------------------------
        // Vehicle Battery Voltage SOC
        //---------------------------------------------------------

        if (data.vehicle.voltageSocAvailable)
        {
            vehicle["voltageSoc"] =
                data.vehicle.voltageSoc;
        }
        else
        {
            vehicle["voltageSoc"] =
                nullptr;
        }

        vehicle["voltageSocValid"] =
            data.vehicle.voltageSocValid;

        vehicle["voltageSocState"] =
            data.vehicle.voltageSocState;

        //---------------------------------------------------------
        // GNSS
        //---------------------------------------------------------

        JsonObject gnss =
            doc["gnss"].to<JsonObject>();

        gnss["state"] =
            data.gnss.state;

        gnss["valid"] =
            data.gnss.valid;

        gnss["latitude"] =
            data.gnss.latitude;

        gnss["longitude"] =
            data.gnss.longitude;

        gnss["altitude"] =
            data.gnss.altitude;

        gnss["speedKmh"] =
            data.gnss.speedKmh;

        gnss["satellites"] =
            data.gnss.satellites;

        gnss["fixQuality"] =
            data.gnss.fixQuality;

        gnss["hdop"] =
            data.gnss.hdop;

        gnss["utcTimestamp"] =
            data.gnss.utcTimestamp;

        gnss["lastUpdateMs"] =
            data.gnss.lastUpdateMs;

        //---------------------------------------------------------
        // Serialize
        //---------------------------------------------------------

        output = "";

        const size_t written =
            serializeJson(
                doc,
                output);

        return written > 0U;
    }

}