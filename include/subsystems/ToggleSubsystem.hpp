#pragma once

#include "Constants.hpp"
#include "command/Subsystem.hpp"
#include "pros/motors.hpp"
#include "pros/optical.hpp"

class ToggleSubsystem : public cmd::Subsystem {
public:
    ToggleSubsystem();

    void setVelocity(int rpm);
    void stop();
    void setLedPwm(int pwm);

    double getHue() const;
    bool isRed() const;
    bool isBlue() const;
    bool isYellow() const;
    bool matchesAlliance(AllianceColor alliance) const;

private:
    pros::Motor motor_;
    mutable pros::Optical sensor_;
};
