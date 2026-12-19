#include "commands/IntakeCommand.hpp"

#include "Constants.hpp"

IntakeCommand::IntakeCommand(ElevatorSubsystem& elevator,
                             ClawSubsystem& claw,
                             WristSubsystem& wrist)
    : elevator_(elevator), claw_(claw), wrist_(wrist) {
    addRequirements({&elevator_, &claw_, &wrist_});
}

void IntakeCommand::initialize() {
    wrist_.retract();
    claw_.extend();
    elevator_.setTargetLevel(Constants::Elevator::DEFAULT_LEVEL);
    elevator_.moveToLevel(0, 0);
}

void IntakeCommand::execute() {
    wrist_.retract();
    claw_.extend();
    elevator_.moveToLevel(0, 0);
}
