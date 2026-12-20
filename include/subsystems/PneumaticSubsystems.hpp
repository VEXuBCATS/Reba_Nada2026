#pragma once

#include "command/Subsystem.hpp"
#include "pros/adi.hpp"

// Un pistón (o par de pistones) en un puerto ADI. Garra y muñeca son
// subsistemas separados para que un comando pueda usar uno sin bloquear el otro.
class PistonSubsystem : public cmd::Subsystem {
public:
    explicit PistonSubsystem(pros::adi::Pneumatics& piston) : piston_(piston) {}

    void extend() { piston_.extend(); }
    void retract() { piston_.retract(); }
    void toggle() { piston_.toggle(); }
    bool isExtended() const { return piston_.is_extended(); }

private:
    pros::adi::Pneumatics& piston_;
};

// Garra: extendida = abierta.
class ClawSubsystem : public PistonSubsystem {
public:
    ClawSubsystem();
};

// Muñeca: gira la garra 180°.
class WristSubsystem : public PistonSubsystem {
public:
    WristSubsystem();
};
