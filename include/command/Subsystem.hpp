#pragma once

#include <memory>

namespace cmd {

class Command;
using CommandPtr = std::shared_ptr<Command>;

class Subsystem {
public:
    virtual ~Subsystem() = default;

    virtual void periodic() {}

    void setDefaultCommand(CommandPtr command);
    CommandPtr getDefaultCommand() const { return defaultCommand_; }

private:
    CommandPtr defaultCommand_;
};

} // namespace cmd
