#pragma once

#include "command/Subsystem.hpp"
#include "pros/adi.hpp"

class ClawSubsystem : public cmd::Subsystem {
public:
    ClawSubsystem();

    void extend();
    void retract();
    void toggle();
    bool isExtended() const;

private:
    pros::adi::Pneumatics piston_;
};
