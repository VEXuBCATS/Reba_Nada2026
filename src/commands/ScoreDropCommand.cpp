#include "commands/ScoreDropCommand.hpp"

#include "Constants.hpp"

ScoreDropCommand::ScoreDropCommand(ElevatorSubsystem& elevator, ClawSubsystem& claw)
    : elevator_(elevator), claw_(claw) {
    addRequirements({&elevator_, &claw_});
}

void ScoreDropCommand::initialize() {
    claw_.extend();
    if (elevator_.getTargetLevel() != 0) {
        elevator_.moveRelative(Constants::Elevator::SCORE_DROP_DELTA,
                               Constants::Elevator::VELOCITY);
    }
}
