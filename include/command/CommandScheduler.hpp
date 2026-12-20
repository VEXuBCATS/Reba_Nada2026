#pragma once

#include <functional>
#include <unordered_map>
#include <vector>

#include "command/Command.hpp"
#include "command/Subsystem.hpp"

namespace cmd {

class CommandScheduler {
public:
    static CommandScheduler& getInstance();

    CommandScheduler(const CommandScheduler&) = delete;
    CommandScheduler& operator=(const CommandScheduler&) = delete;

    void registerSubsystem(Subsystem* subsystem);
    void setDefaultCommand(Subsystem* subsystem, CommandPtr command);

    void schedule(CommandPtr command);
    void cancel(const CommandPtr& command);
    void cancelAll();

    bool isScheduled(const CommandPtr& command) const;
    CommandPtr requiring(Subsystem* subsystem) const;

    // pollFn(enabled) se llama en cada run(); enabled = false mientras los
    // triggers están apagados (el poll solo actualiza su estado).
    void addTriggerPoll(std::function<void(bool enabled)> pollFn);
    void clearTriggers();
    void setTriggersEnabled(bool enabled);
    void setDefaultCommandsEnabled(bool enabled);

    void run();

private:
    CommandScheduler() = default;

    void removeCommand(const CommandPtr& command);

    std::vector<Subsystem*> subsystems_;
    std::vector<CommandPtr> scheduledCommands_;
    std::unordered_map<Subsystem*, CommandPtr> requirements_;
    std::unordered_map<Subsystem*, CommandPtr> defaultCommands_;
    std::vector<std::function<void(bool)>> triggerPolls_;
    bool triggersEnabled_ = false;
    bool defaultCommandsEnabled_ = true;
};

} // namespace cmd
