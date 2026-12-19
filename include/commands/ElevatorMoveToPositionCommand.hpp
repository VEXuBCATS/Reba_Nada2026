#pragma once

#include <cstdint>

#include "Constants.hpp"
#include "command/Command.hpp"
#include "subsystems/ElevatorSubsystem.hpp"

class ElevatorMoveToPositionCommand : public cmd::Command {
public:
    ElevatorMoveToPositionCommand(ElevatorSubsystem& elevator,
                                  double targetPosition,
                                  std::uint32_t durationMs,
                                  int velocity = Constants::Elevator::VELOCITY);

    void initialize() override;
    bool isFinished() override;

private:
    ElevatorSubsystem& elevator_;
    double targetPosition_;
    std::uint32_t durationMs_;
    int velocity_;
    std::uint32_t startTimeMs_ = 0;
};
