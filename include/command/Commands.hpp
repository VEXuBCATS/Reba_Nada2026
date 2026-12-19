#pragma once

#include <cstdint>
#include <functional>
#include <initializer_list>
#include <memory>
#include <vector>

#include "command/Command.hpp"

namespace cmd {

class InstantCommand : public Command {
public:
    InstantCommand(std::function<void()> action, std::initializer_list<Subsystem*> reqs = {});

    void initialize() override;
    bool isFinished() override { return true; }

private:
    std::function<void()> action_;
};

class RunCommand : public Command {
public:
    RunCommand(std::function<void()> action, std::initializer_list<Subsystem*> reqs = {});

    void execute() override;

private:
    std::function<void()> action_;
};

class FunctionalCommand : public Command {
public:
    FunctionalCommand(std::function<void()> onInit,
                      std::function<void()> onExecute,
                      std::function<void(bool)> onEnd,
                      std::function<bool()> isFinished,
                      std::initializer_list<Subsystem*> reqs = {});

    void initialize() override;
    void execute() override;
    void end(bool interrupted) override;
    bool isFinished() override;

private:
    std::function<void()> onInit_;
    std::function<void()> onExecute_;
    std::function<void(bool)> onEnd_;
    std::function<bool()> isFinished_;
};

class WaitCommand : public Command {
public:
    explicit WaitCommand(std::uint32_t durationMs, std::initializer_list<Subsystem*> reqs = {});

    void initialize() override;
    bool isFinished() override;

private:
    std::uint32_t durationMs_;
    std::uint32_t startTimeMs_ = 0;
};

class ConditionalCommand : public Command {
public:
    ConditionalCommand(CommandPtr onTrue,
                       CommandPtr onFalse,
                       std::function<bool()> condition);

    void initialize() override;
    void execute() override;
    bool isFinished() override;
    void end(bool interrupted) override;

private:
    CommandPtr onTrue_;
    CommandPtr onFalse_;
    std::function<bool()> condition_;
    CommandPtr selected_;
};

class SequentialCommandGroup : public Command {
public:
    explicit SequentialCommandGroup(std::vector<CommandPtr> commands);

    void initialize() override;
    void execute() override;
    bool isFinished() override;
    void end(bool interrupted) override;

private:
    std::vector<CommandPtr> commands_;
    std::size_t currentIndex_ = 0;
};

class ParallelCommandGroup : public Command {
public:
    explicit ParallelCommandGroup(std::vector<CommandPtr> commands);

    void initialize() override;
    void execute() override;
    bool isFinished() override;
    void end(bool interrupted) override;

private:
    std::vector<CommandPtr> commands_;
    std::vector<bool> finished_;
};

class ParallelDeadlineGroup : public Command {
public:
    ParallelDeadlineGroup(CommandPtr deadline, std::vector<CommandPtr> others);

    void initialize() override;
    void execute() override;
    bool isFinished() override;
    void end(bool interrupted) override;

private:
    CommandPtr deadline_;
    std::vector<CommandPtr> others_;
    bool deadlineFinished_ = false;
    std::vector<bool> othersFinished_;
};

// Concise factory helpers
inline CommandPtr instant(std::function<void()> action, std::initializer_list<Subsystem*> reqs = {}) {
    return std::make_shared<InstantCommand>(std::move(action), reqs);
}

inline CommandPtr run(std::function<void()> action, std::initializer_list<Subsystem*> reqs = {}) {
    return std::make_shared<RunCommand>(std::move(action), reqs);
}

inline CommandPtr wait(std::uint32_t durationMs, std::initializer_list<Subsystem*> reqs = {}) {
    return std::make_shared<WaitCommand>(durationMs, reqs);
}

inline CommandPtr conditional(CommandPtr onTrue,
                              CommandPtr onFalse,
                              std::function<bool()> condition) {
    return std::make_shared<ConditionalCommand>(
        std::move(onTrue), std::move(onFalse), std::move(condition));
}

inline CommandPtr sequence(std::vector<CommandPtr> commands) {
    return std::make_shared<SequentialCommandGroup>(std::move(commands));
}

inline CommandPtr parallel(std::vector<CommandPtr> commands) {
    return std::make_shared<ParallelCommandGroup>(std::move(commands));
}

inline CommandPtr deadline(CommandPtr deadlineCmd, std::vector<CommandPtr> others) {
    return std::make_shared<ParallelDeadlineGroup>(std::move(deadlineCmd), std::move(others));
}

} // namespace cmd
