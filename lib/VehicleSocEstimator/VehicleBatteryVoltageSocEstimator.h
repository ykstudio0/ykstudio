//-------------------------------------------------------------
// File : VehicleBatteryVoltageSocEstimator.h
// Author : JongOh Kim + ChatGPT
// Date : 2026-12-18
// Project : SVEMS Vehicle Battery SOC Estimator
// Version : 0.9.2
// Description : Vehicle battery voltage-based SOC estimator
//-------------------------------------------------------------

#pragma once

#include <stdint.h>

class VehicleBatteryVoltageSocEstimator
{
public:

    enum class State : uint8_t
    {
        InvalidVoltage = 0,
        VehicleActive,
        Charging,
        Resting,
        Sampling,
        Valid
    };

    static bool Calculate(
        float voltage,
        float& soc
    );

    void Update(
        float voltage,
        bool voltageOnline,
        bool vehicleActive,
        bool reverseChargeEnabled,
        uint32_t nowMs
    );

    bool GetSoc(
        float& soc
    ) const;

    bool GetEstimate(
        float& soc
    ) const;

    State GetState() const;

private:

    void Reset(
        State state
    );

    static constexpr uint32_t
        REST_INTERVAL_MS = 10800000UL;

    static constexpr uint32_t
        SAMPLE_INTERVAL_MS = 1000UL;

    static constexpr uint32_t
        MAX_UPDATE_GAP_MS = 5000UL;

    static constexpr uint16_t
        SAMPLE_COUNT = 300U;

    State m_state =
        State::InvalidVoltage;

    float m_soc = 0.0f;

    bool m_restStarted = false;
    bool m_restComplete = false;

    uint32_t m_restStartMs = 0U;
    uint32_t m_lastUpdateMs = 0U;
    uint32_t m_lastSampleMs = 0U;

    float m_voltageSamples[SAMPLE_COUNT]{};

    float m_voltageSum = 0.0f;

    uint16_t m_sampleIndex = 0U;
    uint16_t m_sampleCount = 0U;
};