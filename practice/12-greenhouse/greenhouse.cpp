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
    if (g_moisture < limits::minMoisture || g_moisture > limits::maxMoisture)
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
            if ((g_valve == ValveState::Open))
            {
                std::cout << "Open denied\n";
            }
            else if (g_moisture >= limits::openThreshold)
            {
                std::cout << "Open denied\n";
            }
            else
            {
                g_valve = ValveState::Open;
                ++g_operations;
                std::cout << "Valve opened\n";
                std::cout << "Valve open: " << (g_valve == ValveState::Open) << "\n";
                std::cout << "Moisture: " << g_moisture << "%\n";
                std::cout << "Water used: " << g_waterUsed << " L\n";
            }
        }
        else if (action == Action::CloseValve)
        {
            g_valve = ValveState::Closed;
            ++g_operations;
            std::cout << "Valve closed\n";
            std::cout << "Valve open: " << (g_valve == ValveState::Open) << "\n";
            std::cout << "Moisture: " << g_moisture << "%\n";
            std::cout << "Water used: " << g_waterUsed << " L\n";
        }
        else if (action == Action::PulseWater)
        {
            if ((g_valve == ValveState::Open))
            {
                std::cout << "Pulse denied\n";
            }
            else if (g_moisture >= limits::pulseThreshold)
            {
                std::cout << "Pulse denied\n";
            }
            else
            {
                g_moisture += limits::pulseIncrease;
                if (g_moisture > limits::maxMoisture)
                {
                    g_moisture = limits::maxMoisture;
                }
                g_waterUsed += limits::pulseLiters;
                ++g_operations;
                std::cout << "Pulse completed\n";
                std::cout << "Valve open: " << (g_valve == ValveState::Open) << "\n";
                std::cout << "Moisture: " << g_moisture << "%\n";
                std::cout << "Water used: " << g_waterUsed << " L\n";
            }
        }
        else
        {
            std::cout << "Unknown action\n";
        }
    }

    std::cout << "Operations: " << g_operations << "\n";
    std::cout << "Total water: " << g_waterUsed << " L\n";
    return static_cast<int>(ExitCode::Success);
}
