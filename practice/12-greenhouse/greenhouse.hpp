#pragma once

using Moisture = int;
using Liters = int;
using OperationCount = int;

enum class Action { Exit = 0, Status, OpenValve, CloseValve, PulseWater };
enum class ValveState { Closed, Open };
enum class ActionError { None, ValveAlreadyOpen, MoistureTooHighForOpen, MoistureTooHighForPulse };
enum class ExitCode { Success = 0, InputError = 1, InvalidMoisture = 2 };

namespace limits
{
    constexpr Moisture minMoisture{0};
    constexpr Moisture maxMoisture{100};
    constexpr Moisture openThreshold{60};
    constexpr Moisture pulseThreshold{85};
    constexpr Moisture pulseIncrease{20};
    constexpr Liters pulseLiters{5};
    constexpr OperationCount maxOperations{8};
}

constexpr bool isValidMoisture(Moisture moisture)
{
    return moisture >= limits::minMoisture && moisture <= limits::maxMoisture;
}

constexpr bool isKnownAction(int code)
{
    return code >= static_cast<int>(Action::Exit) && code <= static_cast<int>(Action::PulseWater);
}

constexpr ActionError validateAction(Action action, ValveState valve, Moisture moisture)
{
    if ((action == Action::OpenValve || action == Action::PulseWater) && valve == ValveState::Open)
        return ActionError::ValveAlreadyOpen;
    if (action == Action::OpenValve && moisture >= limits::openThreshold)
        return ActionError::MoistureTooHighForOpen;
    if (action == Action::PulseWater && moisture >= limits::pulseThreshold)
        return ActionError::MoistureTooHighForPulse;
    return ActionError::None;
}

constexpr ValveState nextValveState(Action action, ValveState valve)
{
    if (action == Action::OpenValve)
        return ValveState::Open;
    if (action == Action::CloseValve)
        return ValveState::Closed;
    return valve;
}

constexpr Moisture nextMoisture(Action action, Moisture moisture)
{
    if (action != Action::PulseWater)
        return moisture;
    const Moisture increased = moisture + limits::pulseIncrease;
    return increased > limits::maxMoisture ? limits::maxMoisture : increased;
}

constexpr Liters nextWaterUsed(Action action, Liters waterUsed)
{
    return action == Action::PulseWater ? waterUsed + limits::pulseLiters : waterUsed;
}
