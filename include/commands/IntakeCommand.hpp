#pragma once

#include "command/Command.hpp"
#include "subsystems/ClawSubsystem.hpp"
#include "subsystems/ElevatorSubsystem.hpp"
#include "subsystems/WristSubsystem.hpp"

class IntakeCommand : public cmd::Command {
public:
    IntakeCommand(ElevatorSubsystem& elevator, ClawSubsystem& claw, WristSubsystem& wrist);

    void initialize() override;
    void execute() override;

private:
    ElevatorSubsystem& elevator_;
    ClawSubsystem& claw_;
    WristSubsystem& wrist_;
};
