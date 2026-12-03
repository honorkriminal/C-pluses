#include "greenhouse.hpp"
#include <iostream>

Moisture g_moisture{0};
ValveState g_valve{ValveState::Closed};
OperationCount g_operations{0};
Liters g_waterUsed{0};

void printActionError(Action action, ActionError error)
{
    if (error == ActionError::ValveAlreadyOpen)
        std::cout << (action == Action::OpenValve ? "Open denied\n" : "Pulse denied\n");
    else if (error == ActionError::MoistureTooHighForOpen)
        std::cout << "Open denied\n";
    else if (error == ActionError::MoistureTooHighForPulse)
        std::cout << "Pulse denied\n";
}

void printActionResult(Action action)
{
    switch (action)
    {
        case Action::Status:     std::cout << "Status\n"; break;
        case Action::OpenValve:  std::cout << "Valve opened\n"; break;
        case Action::CloseValve: std::cout << "Valve closed\n"; break;
        case Action::PulseWater: std::cout << "Pulse completed\n"; break;
        case Action::Exit:       break;
    }
}

void printTelemetry(ValveState valve, Moisture moisture, Liters waterUsed)
{
    std::cout << "Valve open: " << (valve == ValveState::Open) << "\n";
    std::cout << "Moisture: " << moisture << "%\n";
    std::cout << "Water used: " << waterUsed << " L\n";
}

int main()
{
    std::cout << "Moisture: ";
    if (!(std::cin >> g_moisture))
    {
        std::cout << "Input error\n";
        return static_cast<int>(ExitCode::InputError);
    }
    if (!isValidMoisture(g_moisture))
    {
        std::cout << "Invalid moisture\n";
        return static_cast<int>(ExitCode::InvalidMoisture);
    }

    std::cout << std::boolalpha;
    while (g_operations < limits::maxOperations)
    {
        int code{0};
        std::cout << "Action 0/1/2/3/4: ";
        if (!(std::cin >> code))
        {
            std::cout << "Input error\n";
            return static_cast<int>(ExitCode::InputError);
        }

        if (!isKnownAction(code))
        {
            std::cout << "Unknown action\n";
            continue;
        }
        const auto action = static_cast<Action>(code);
        if (action == Action::Exit)
        {
            break;
        }
        const ActionError error = validateAction(action, g_valve, g_moisture);
        if (error != ActionError::None)
        {
            printActionError(action, error);
            continue;
        }
        g_valve = nextValveState(action, g_valve);
        g_moisture = nextMoisture(action, g_moisture);
        g_waterUsed = nextWaterUsed(action, g_waterUsed);
        ++g_operations;
        printActionResult(action);
        printTelemetry(g_valve, g_moisture, g_waterUsed);
    }

    std::cout << "Operations: " << g_operations << "\n";
    std::cout << "Total water: " << g_waterUsed << " L\n";
    return static_cast<int>(ExitCode::Success);
}
