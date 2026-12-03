#include "greenhouse.hpp"
#include <iostream>

Moisture g_moisture{0};
ValveState g_valve{ValveState::Closed};
OperationCount g_operations{0};
Liters g_waterUsed{0};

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
        else if (action == Action::Status)
        {
            ++g_operations;
            std::cout << "Status\n";
            std::cout << "Valve open: " << (g_valve == ValveState::Open) << "\n";
            std::cout << "Moisture: " << g_moisture << "%\n";
            std::cout << "Water used: " << g_waterUsed << " L\n";
        }
        else if (action == Action::OpenValve)
        {
            if (validateAction(action, g_valve, g_moisture) != ActionError::None)
            {
                std::cout << "Open denied\n";
            }
            else
            {
                g_valve = nextValveState(action, g_valve);
                ++g_operations;
                std::cout << "Valve opened\n";
                std::cout << "Valve open: " << (g_valve == ValveState::Open) << "\n";
                std::cout << "Moisture: " << g_moisture << "%\n";
                std::cout << "Water used: " << g_waterUsed << " L\n";
            }
        }
        else if (action == Action::CloseValve)
        {
            g_valve = nextValveState(action, g_valve);
            ++g_operations;
            std::cout << "Valve closed\n";
            std::cout << "Valve open: " << (g_valve == ValveState::Open) << "\n";
            std::cout << "Moisture: " << g_moisture << "%\n";
            std::cout << "Water used: " << g_waterUsed << " L\n";
        }
        else if (action == Action::PulseWater)
        {
            if (validateAction(action, g_valve, g_moisture) != ActionError::None)
            {
                std::cout << "Pulse denied\n";
            }
            else
            {
                g_moisture = nextMoisture(action, g_moisture);
                g_waterUsed = nextWaterUsed(action, g_waterUsed);
                ++g_operations;
                std::cout << "Pulse completed\n";
                std::cout << "Valve open: " << (g_valve == ValveState::Open) << "\n";
                std::cout << "Moisture: " << g_moisture << "%\n";
                std::cout << "Water used: " << g_waterUsed << " L\n";
            }
        }
    }

    std::cout << "Operations: " << g_operations << "\n";
    std::cout << "Total water: " << g_waterUsed << " L\n";
    return static_cast<int>(ExitCode::Success);
}
