#pragma once

#include "command/Command.hpp"
#include "subsystems/ClawSubsystem.hpp"
#include "subsystems/ElevatorSubsystem.hpp"

class ScoreDropCommand : public cmd::Command {
public:
    ScoreDropCommand(ElevatorSubsystem& elevator, ClawSubsystem& claw);

    void initialize() override;

private:
    ElevatorSubsystem& elevator_;
    ClawSubsystem& claw_;
};
