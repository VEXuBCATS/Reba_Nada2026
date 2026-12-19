#pragma once

#include <functional>

#include "Constants.hpp"
#include "command/Command.hpp"
#include "subsystems/ToggleSubsystem.hpp"

class ToggleToAllianceColorCommand : public cmd::Command {
public:
    ToggleToAllianceColorCommand(ToggleSubsystem& toggle,
                                 std::function<AllianceColor()> allianceSupplier);

    void initialize() override;
    void execute() override;
    void end(bool interrupted) override;

private:
    ToggleSubsystem& toggle_;
    std::function<AllianceColor()> allianceSupplier_;
};
