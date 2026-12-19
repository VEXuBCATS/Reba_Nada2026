#include "main.h"

#include <memory>

#include "Constants.hpp"
#include "RobotContainer.hpp"
#include "command/CommandScheduler.hpp"

namespace {
std::unique_ptr<RobotContainer> robotContainer;
}

void initialize() {
    robotContainer = std::make_unique<RobotContainer>();
    robotContainer->initialize();
}

void disabled() {
    if (robotContainer != nullptr) {
        robotContainer->onDisabled();
    }
}

void competition_initialize() {}

void autonomous() {
    if (robotContainer == nullptr) {
        return;
    }

    robotContainer->onAutonomousInit();

    auto& scheduler = cmd::CommandScheduler::getInstance();
    cmd::CommandPtr autoCommand = robotContainer->getAutonomousCommand();
    if (autoCommand == nullptr) {
        return;
    }

    scheduler.schedule(autoCommand);
    while (scheduler.isScheduled(autoCommand)) {
        scheduler.run();
        pros::delay(Constants::Controls::LOOP_DT_MS);
    }
}

void opcontrol() {
    if (robotContainer == nullptr) {
        return;
    }

    robotContainer->onTeleopInit();

    auto& scheduler = cmd::CommandScheduler::getInstance();
    while (true) {
        robotContainer->processDisplayRequests();
        scheduler.run();
        pros::delay(Constants::Controls::LOOP_DT_MS);
    }
}
