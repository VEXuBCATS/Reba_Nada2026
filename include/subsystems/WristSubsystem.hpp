#pragma once

#include "command/Subsystem.hpp"
#include "pros/adi.hpp"

class WristSubsystem : public cmd::Subsystem {
public:
    WristSubsystem();

    void extend();
    void retract();
    void toggle();
    bool isExtended() const;

private:
    pros::adi::Pneumatics wrist_;
};
