#include "command/Subsystem.hpp"
#include "command/CommandScheduler.hpp"

namespace cmd {

void Subsystem::setDefaultCommand(CommandPtr command) {
    defaultCommand_ = command;
    CommandScheduler::getInstance().setDefaultCommand(this, std::move(command));
}

} // namespace cmd
