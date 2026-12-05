#include "greenhouse.hpp"
#include <iostream>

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

ExitCode runController(Moisture initialMoisture)
{
    Moisture moisture{initialMoisture};
    ValveState valve{ValveState::Closed};
    OperationCount operations{};
    Liters waterUsed{};

    std::cout << std::boolalpha;
    while (operations < limits::maxOperations)
    {
        int code{0};
        std::cout << "Action 0/1/2/3/4: ";
        if (!(std::cin >> code))
        {
            std::cout << "Input error\n";
            return ExitCode::InputError;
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
        const ActionError error = validateAction(action, valve, moisture);
        if (error != ActionError::None)
        {
            printActionError(action, error);
            continue;
        }
        valve = nextValveState(action, valve);
        moisture = nextMoisture(action, moisture);
        waterUsed = nextWaterUsed(action, waterUsed);
        ++operations;
        printActionResult(action);
        printTelemetry(valve, moisture, waterUsed);
    }

    std::cout << "Operations: " << operations << "\n";
    std::cout << "Total water: " << waterUsed << " L\n";
    return ExitCode::Success;
}

int main()
{
    Moisture initialMoisture{};
    std::cout << "Moisture: ";
    if (!(std::cin >> initialMoisture))
    {
        std::cout << "Input error\n";
        return static_cast<int>(ExitCode::InputError);
    }
    if (!isValidMoisture(initialMoisture))
    {
        std::cout << "Invalid moisture\n";
        return static_cast<int>(ExitCode::InvalidMoisture);
    }

    return static_cast<int>(runController(initialMoisture));
}
