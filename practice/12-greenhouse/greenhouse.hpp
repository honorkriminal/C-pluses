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
