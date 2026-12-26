//-------------------------------------------------------------
// File : VehicleBatteryVoltageSocEstimator.cpp
// Author : JongOh Kim + ChatGPT
// Date : 2026-12-18
// Project : SVEMS Vehicle Battery SOC Estimator
// Version : 0.9.2
// Description : Vehicle battery voltage-based SOC estimator
//-------------------------------------------------------------

#include <cmath>

#include "VehicleBatteryVoltageSocEstimator.h"

namespace
{
    struct VoltageSocPoint
    {
        float voltage;
        float soc;
    };

    //---------------------------------------------------------
    // Delkor Calcium Lead-acid Battery OCV Table
    //---------------------------------------------------------

    constexpr VoltageSocPoint VoltageSocTable[] =
    {
        {11.78f,   0.0f},
        {12.07f,  25.0f},
        {12.32f,  50.0f},
        {12.47f,  65.0f},
        {12.65f,  85.0f},
        {12.78f, 100.0f}
    };

    constexpr size_t TableSize =
        sizeof(VoltageSocTable) /
        sizeof(VoltageSocTable[0]);

    //---------------------------------------------------------
    // Preliminary SOC voltage limit
    //---------------------------------------------------------

    constexpr float
        MAX_PRELIMINARY_VOLTAGE = 13.20f;
}

//-------------------------------------------------------------
// Calculate
//-------------------------------------------------------------

bool VehicleBatteryVoltageSocEstimator::Calculate(
    float voltage,
    float& soc)
{
    soc = 0.0f;

    //---------------------------------------------------------
    // Validate input voltage
    //---------------------------------------------------------

    if (!std::isfinite(voltage))
    {
        return false;
    }

    //---------------------------------------------------------
    // Check OCV table range
    //---------------------------------------------------------

    if (
        voltage < VoltageSocTable[0].voltage ||
        voltage > VoltageSocTable[TableSize - 1].voltage
    )
    {
        return false;
    }

    //---------------------------------------------------------
    // Linear interpolation
    //---------------------------------------------------------

    for (size_t i = 1; i < TableSize; ++i)
    {
        const auto& lower =
            VoltageSocTable[i - 1];

        const auto& upper =
            VoltageSocTable[i];

        if (voltage <= upper.voltage)
        {
            const float ratio =
                (voltage - lower.voltage) /
                (upper.voltage - lower.voltage);

            soc =
                lower.soc +
                ratio *
                (upper.soc - lower.soc);

            return true;
        }
    }

    return false;
}

//-------------------------------------------------------------
// Reset
//-------------------------------------------------------------

void VehicleBatteryVoltageSocEstimator::Reset(
    State state)
{
    m_state = state;

    m_soc = 0.0f;

    m_restStarted = false;
    m_restComplete = false;

    m_restStartMs = 0U;
    m_lastUpdateMs = 0U;
    m_lastSampleMs = 0U;

    m_voltageSum = 0.0f;

    m_sampleIndex = 0U;
    m_sampleCount = 0U;
}

//-------------------------------------------------------------
// Update
//-------------------------------------------------------------

void VehicleBatteryVoltageSocEstimator::Update(
    float voltage,
    bool voltageOnline,
    bool vehicleActive,
    bool reverseChargeEnabled,
    uint32_t nowMs)
{
    //---------------------------------------------------------
    // Reverse charge detection
    //---------------------------------------------------------

    if (reverseChargeEnabled)
    {
        Reset(State::Charging);
        return;
    }

    //---------------------------------------------------------
    // Vehicle active detection
    //---------------------------------------------------------

    if (vehicleActive)
    {
        Reset(State::VehicleActive);
        return;
    }

    //---------------------------------------------------------
    // Voltage sensor validation
    //---------------------------------------------------------

    if (
        !voltageOnline ||
        !std::isfinite(voltage)
    )
    {
        Reset(State::InvalidVoltage);
        return;
    }

    //---------------------------------------------------------
    // Preliminary SOC voltage limit
    //---------------------------------------------------------

    if (
        voltage >
            MAX_PRELIMINARY_VOLTAGE
    )
    {
        Reset(State::InvalidVoltage);
        return;
    }

    //---------------------------------------------------------
    // Possible surface charge
    //
    // Voltage exceeds the OCV table range.
    // Display preliminary SOC without marking it as valid.
    //---------------------------------------------------------

    if (
        voltage >
            VoltageSocTable[TableSize - 1].voltage
    )
    {
        if (
            m_restStarted ||
            m_state != State::Resting
        )
        {
            Reset(State::Resting);
        }

        m_soc = 100.0f;

        return;
    }

    //---------------------------------------------------------
    // Detect interrupted monitoring
    //---------------------------------------------------------

    if (
        m_restStarted &&
        nowMs - m_lastUpdateMs >
            MAX_UPDATE_GAP_MS
    )
    {
        Reset(State::Resting);
    }

    m_lastUpdateMs = nowMs;

    //---------------------------------------------------------
    // Start resting period
    //---------------------------------------------------------

    if (!m_restStarted)
    {
        m_restStarted = true;

        m_restStartMs = nowMs;
    }

    //---------------------------------------------------------
    // Wait for battery voltage stabilization
    //---------------------------------------------------------

    if (!m_restComplete)
    {
        //-----------------------------------------------------
        // Preliminary SOC during resting
        //-----------------------------------------------------

        if (Calculate(voltage, m_soc))
        {
            m_state = State::Resting;
        }
        else
        {
            m_state = State::InvalidVoltage;
        }

        //-----------------------------------------------------
        // Check resting interval
        //-----------------------------------------------------

        if (
            nowMs - m_restStartMs <
                REST_INTERVAL_MS
        )
        {
            return;
        }

        m_restComplete = true;

        m_lastSampleMs =
            nowMs - SAMPLE_INTERVAL_MS;

        m_state = State::Sampling;
    }

    //---------------------------------------------------------
    // Sampling interval
    //---------------------------------------------------------

    if (
        nowMs - m_lastSampleMs <
            SAMPLE_INTERVAL_MS
    )
    {
        return;
    }

    m_lastSampleMs = nowMs;

    //---------------------------------------------------------
    // Remove oldest sample
    //---------------------------------------------------------

    if (m_sampleCount == SAMPLE_COUNT)
    {
        m_voltageSum -=
            m_voltageSamples[m_sampleIndex];
    }
    else
    {
        ++m_sampleCount;
    }

    //---------------------------------------------------------
    // Add new sample
    //---------------------------------------------------------

    m_voltageSamples[m_sampleIndex] =
        voltage;

    m_voltageSum += voltage;

    m_sampleIndex =
        (m_sampleIndex + 1U) %
            SAMPLE_COUNT;

    //---------------------------------------------------------
    // Calculate averaged voltage
    //---------------------------------------------------------

    const float averageVoltage =
        m_voltageSum /
        static_cast<float>(m_sampleCount);

    //---------------------------------------------------------
    // Validate averaged OCV and calculate SOC
    //---------------------------------------------------------

    if (!Calculate(averageVoltage, m_soc))
    {
        // Preserve resting state and voltage samples.
        // Resume SOC estimation when averaged voltage
        // returns to the valid OCV range.

        m_state = State::InvalidVoltage;

        return;
    }

    //---------------------------------------------------------
    // Determine SOC validity
    //---------------------------------------------------------

    if (m_sampleCount < SAMPLE_COUNT)
    {
        m_state = State::Sampling;
    }
    else
    {
        m_state = State::Valid;
    }
}

//-------------------------------------------------------------
// GetSoc
//-------------------------------------------------------------

bool VehicleBatteryVoltageSocEstimator::GetSoc(
    float& soc) const
{
    soc = 0.0f;

    if (m_state != State::Valid)
    {
        return false;
    }

    soc = m_soc;

    return true;
}

//-------------------------------------------------------------
// GetEstimate
// Returns preliminary or stabilized voltage-based SOC.
//-------------------------------------------------------------

bool VehicleBatteryVoltageSocEstimator::GetEstimate(
    float& soc) const
{
    soc = 0.0f;

    switch (m_state)
    {
        case State::Resting:
        case State::Sampling:
        case State::Valid:

            soc = m_soc;

            return true;

        default:

            return false;
    }
}

//-------------------------------------------------------------
// GetState
//-------------------------------------------------------------

VehicleBatteryVoltageSocEstimator::State
    VehicleBatteryVoltageSocEstimator::GetState() const
{
    return m_state;
}