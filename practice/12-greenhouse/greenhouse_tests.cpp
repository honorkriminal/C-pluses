#include "greenhouse.hpp"
#include <iostream>

int check(bool condition, int caseId)
{
    if (condition)
        return 0;
    std::cout << "Failed: " << caseId << '\n';
    return 1;
}

int main()
{
    using enum Action;
    using enum ValveState;
    using enum ActionError;

    int failures{};
    failures += check(isValidMoisture(0), 1);
    failures += check(isValidMoisture(100), 2);
    failures += check(!isValidMoisture(-1), 3);
    failures += check(!isValidMoisture(101), 4);
    failures += check(isKnownAction(0), 5);
    failures += check(isKnownAction(4), 6);
    failures += check(!isKnownAction(5), 7);
    failures += check(validateAction(OpenValve, Closed, 59) == None, 8);
    failures += check(validateAction(OpenValve, Closed, 60) == MoistureTooHighForOpen, 9);
    failures += check(validateAction(OpenValve, Open, 70) == ValveAlreadyOpen, 10);
    failures += check(validateAction(PulseWater, Closed, 84) == None, 11);
    failures += check(validateAction(PulseWater, Closed, 85) == MoistureTooHighForPulse, 12);
    failures += check(validateAction(PulseWater, Open, 90) == ValveAlreadyOpen, 13);
    failures += check(nextValveState(OpenValve, Closed) == Open, 14);
    failures += check(nextValveState(CloseValve, Open) == Closed, 15);
    failures += check(nextMoisture(PulseWater, 40) == 60, 16);
    failures += check(nextMoisture(PulseWater, 84) == 100, 17);
    failures += check(nextWaterUsed(PulseWater, 0) == 5, 18);
    failures += check(nextWaterUsed(OpenValve, 10) == 10, 19);
    return failures == 0 ? 0 : 1;
}
