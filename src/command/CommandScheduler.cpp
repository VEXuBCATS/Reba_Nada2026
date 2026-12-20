#include "command/CommandScheduler.hpp"

#include <algorithm>

namespace cmd {

CommandScheduler& CommandScheduler::getInstance() {
    static CommandScheduler instance;
    return instance;
}

void CommandScheduler::registerSubsystem(Subsystem* subsystem) {
    if (subsystem == nullptr) {
        return;
    }
    if (std::find(subsystems_.begin(), subsystems_.end(), subsystem) == subsystems_.end()) {
        subsystems_.push_back(subsystem);
    }
}

void CommandScheduler::setDefaultCommand(Subsystem* subsystem, CommandPtr command) {
    if (subsystem == nullptr) {
        return;
    }
    registerSubsystem(subsystem);
    if (command != nullptr) {
        command->addRequirement(subsystem);
        defaultCommands_[subsystem] = std::move(command);
    } else {
        defaultCommands_.erase(subsystem);
    }
}

void CommandScheduler::schedule(CommandPtr command) {
    if (command == nullptr || isScheduled(command)) {
        return;
    }

    // Collect conflicting commands before mutating state
    std::vector<CommandPtr> conflicts;
    for (Subsystem* req : command->getRequirements()) {
        auto it = requirements_.find(req);
        if (it != requirements_.end() && it->second != nullptr) {
            if (std::find(conflicts.begin(), conflicts.end(), it->second) == conflicts.end()) {
                conflicts.push_back(it->second);
            }
        }
    }

    for (const CommandPtr& conflict : conflicts) {
        cancel(conflict);
    }

    scheduledCommands_.push_back(command);
    for (Subsystem* req : command->getRequirements()) {
        requirements_[req] = command;
    }

    command->initialize();
}

void CommandScheduler::cancel(const CommandPtr& command) {
    if (command == nullptr || !isScheduled(command)) {
        return;
    }

    removeCommand(command);
    command->end(true);
}

void CommandScheduler::cancelAll() {
    std::vector<CommandPtr> active = scheduledCommands_;
    scheduledCommands_.clear();
    requirements_.clear();

    for (const CommandPtr& command : active) {
        if (command != nullptr) {
            command->end(true);
        }
    }
}

bool CommandScheduler::isScheduled(const CommandPtr& command) const {
    return std::find(scheduledCommands_.begin(), scheduledCommands_.end(), command) !=
           scheduledCommands_.end();
}

CommandPtr CommandScheduler::requiring(Subsystem* subsystem) const {
    auto it = requirements_.find(subsystem);
    if (it != requirements_.end()) {
        return it->second;
    }
    return nullptr;
}

void CommandScheduler::addTriggerPoll(std::function<void(bool)> pollFn) {
    if (pollFn) {
        triggerPolls_.push_back(std::move(pollFn));
    }
}

void CommandScheduler::clearTriggers() {
    triggerPolls_.clear();
}

void CommandScheduler::setTriggersEnabled(bool enabled) {
    triggersEnabled_ = enabled;
}

void CommandScheduler::setDefaultCommandsEnabled(bool enabled) {
    defaultCommandsEnabled_ = enabled;
}

void CommandScheduler::run() {
    // 1. Run subsystem periodic updates
    for (Subsystem* subsystem : subsystems_) {
        if (subsystem != nullptr) {
            subsystem->periodic();
        }
    }

    // 2. Poll triggers (teleop bindings). They always track their state, but
    //    only schedule commands while enabled.
    for (std::size_t i = 0; i < triggerPolls_.size(); ++i) {
        triggerPolls_[i](triggersEnabled_);
    }

    // 3. Execute scheduled commands over a snapshot to stay re-entrancy safe
    std::vector<CommandPtr> active = scheduledCommands_;
    for (const CommandPtr& command : active) {
        if (!isScheduled(command)) {
            continue;
        }

        command->execute();

        if (isScheduled(command) && command->isFinished()) {
            removeCommand(command);
            command->end(false);
        }
    }

    // 4. Schedule default commands for idle subsystems (when enabled, e.g., teleop)
    if (defaultCommandsEnabled_) {
        for (Subsystem* subsystem : subsystems_) {
            if (subsystem == nullptr) {
                continue;
            }
            if (requirements_.find(subsystem) == requirements_.end()) {
                auto it = defaultCommands_.find(subsystem);
                if (it != defaultCommands_.end() && it->second != nullptr) {
                    schedule(it->second);
                }
            }
        }
    }
}

void CommandScheduler::removeCommand(const CommandPtr& command) {
    scheduledCommands_.erase(
        std::remove(scheduledCommands_.begin(), scheduledCommands_.end(), command),
        scheduledCommands_.end());

    for (auto it = requirements_.begin(); it != requirements_.end();) {
        if (it->second == command) {
            it = requirements_.erase(it);
        } else {
            ++it;
        }
    }
}

} // namespace cmd
