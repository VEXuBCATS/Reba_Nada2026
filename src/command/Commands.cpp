#include "command/Commands.hpp"

#include <utility>

#include "pros/rtos.hpp"

namespace cmd {

InstantCommand::InstantCommand(std::function<void()> action,
                               std::initializer_list<Subsystem*> reqs)
    : action_(std::move(action)) {
    addRequirements(reqs);
}

void InstantCommand::initialize() {
    if (action_) {
        action_();
    }
}

RunCommand::RunCommand(std::function<void()> action, std::initializer_list<Subsystem*> reqs)
    : action_(std::move(action)) {
    addRequirements(reqs);
}

void RunCommand::execute() {
    if (action_) {
        action_();
    }
}

FunctionalCommand::FunctionalCommand(std::function<void()> onInit,
                                     std::function<void()> onExecute,
                                     std::function<void(bool)> onEnd,
                                     std::function<bool()> isFinished,
                                     std::initializer_list<Subsystem*> reqs)
    : onInit_(std::move(onInit)),
      onExecute_(std::move(onExecute)),
      onEnd_(std::move(onEnd)),
      isFinished_(std::move(isFinished)) {
    addRequirements(reqs);
}

void FunctionalCommand::initialize() {
    if (onInit_) {
        onInit_();
    }
}

void FunctionalCommand::execute() {
    if (onExecute_) {
        onExecute_();
    }
}

void FunctionalCommand::end(bool interrupted) {
    if (onEnd_) {
        onEnd_(interrupted);
    }
}

bool FunctionalCommand::isFinished() {
    return isFinished_ ? isFinished_() : false;
}

WaitCommand::WaitCommand(std::uint32_t durationMs, std::initializer_list<Subsystem*> reqs)
    : durationMs_(durationMs) {
    addRequirements(reqs);
}

void WaitCommand::initialize() {
    startTimeMs_ = pros::millis();
}

bool WaitCommand::isFinished() {
    return (pros::millis() - startTimeMs_) >= durationMs_;
}

ConditionalCommand::ConditionalCommand(CommandPtr onTrue,
                                       CommandPtr onFalse,
                                       std::function<bool()> condition)
    : onTrue_(std::move(onTrue)),
      onFalse_(std::move(onFalse)),
      condition_(std::move(condition)) {
    if (onTrue_ != nullptr) {
        addRequirements(onTrue_->getRequirements());
    }
    if (onFalse_ != nullptr) {
        addRequirements(onFalse_->getRequirements());
    }
}

void ConditionalCommand::initialize() {
    selected_ = (condition_ && condition_()) ? onTrue_ : onFalse_;
    if (selected_ != nullptr) {
        selected_->initialize();
    }
}

void ConditionalCommand::execute() {
    if (selected_ != nullptr) {
        selected_->execute();
    }
}

bool ConditionalCommand::isFinished() {
    return selected_ == nullptr || selected_->isFinished();
}

void ConditionalCommand::end(bool interrupted) {
    if (selected_ != nullptr) {
        selected_->end(interrupted);
        selected_.reset();
    }
}

SequentialCommandGroup::SequentialCommandGroup(std::vector<CommandPtr> commands) {
    for (auto& command : commands) {
        if (command != nullptr) {
            addRequirements(command->getRequirements());
            commands_.push_back(std::move(command));
        }
    }
}

void SequentialCommandGroup::initialize() {
    currentIndex_ = 0;
    if (!commands_.empty()) {
        commands_[0]->initialize();
    }
}

void SequentialCommandGroup::execute() {
    if (currentIndex_ >= commands_.size()) {
        return;
    }

    CommandPtr& current = commands_[currentIndex_];
    current->execute();

    if (current->isFinished()) {
        current->end(false);
        ++currentIndex_;
        if (currentIndex_ < commands_.size()) {
            commands_[currentIndex_]->initialize();
        }
    }
}

bool SequentialCommandGroup::isFinished() {
    return currentIndex_ >= commands_.size();
}

void SequentialCommandGroup::end(bool interrupted) {
    if (interrupted && currentIndex_ < commands_.size()) {
        commands_[currentIndex_]->end(true);
    }
    currentIndex_ = commands_.size();
}

ParallelCommandGroup::ParallelCommandGroup(std::vector<CommandPtr> commands) {
    for (auto& command : commands) {
        if (command != nullptr) {
            addRequirements(command->getRequirements());
            commands_.push_back(std::move(command));
        }
    }
    finished_.resize(commands_.size(), false);
}

void ParallelCommandGroup::initialize() {
    finished_.assign(commands_.size(), false);
    for (auto& command : commands_) {
        command->initialize();
    }
}

void ParallelCommandGroup::execute() {
    for (std::size_t i = 0; i < commands_.size(); ++i) {
        if (finished_[i]) {
            continue;
        }
        commands_[i]->execute();
        if (commands_[i]->isFinished()) {
            commands_[i]->end(false);
            finished_[i] = true;
        }
    }
}

bool ParallelCommandGroup::isFinished() {
    for (bool done : finished_) {
        if (!done) {
            return false;
        }
    }
    return true;
}

void ParallelCommandGroup::end(bool interrupted) {
    if (interrupted) {
        for (std::size_t i = 0; i < commands_.size(); ++i) {
            if (!finished_[i]) {
                commands_[i]->end(true);
                finished_[i] = true;
            }
        }
    }
}

ParallelDeadlineGroup::ParallelDeadlineGroup(CommandPtr deadline, std::vector<CommandPtr> others)
    : deadline_(std::move(deadline)) {
    if (deadline_ != nullptr) {
        addRequirements(deadline_->getRequirements());
    }
    for (auto& command : others) {
        if (command != nullptr) {
            addRequirements(command->getRequirements());
            others_.push_back(std::move(command));
        }
    }
    othersFinished_.resize(others_.size(), false);
}

void ParallelDeadlineGroup::initialize() {
    deadlineFinished_ = (deadline_ == nullptr);
    othersFinished_.assign(others_.size(), false);
    if (deadline_ != nullptr) {
        deadline_->initialize();
    }
    for (auto& command : others_) {
        command->initialize();
    }
}

void ParallelDeadlineGroup::execute() {
    if (!deadlineFinished_ && deadline_ != nullptr) {
        deadline_->execute();
        if (deadline_->isFinished()) {
            deadline_->end(false);
            deadlineFinished_ = true;
        }
    }

    for (std::size_t i = 0; i < others_.size(); ++i) {
        if (othersFinished_[i]) {
            continue;
        }
        others_[i]->execute();
        if (others_[i]->isFinished()) {
            others_[i]->end(false);
            othersFinished_[i] = true;
        }
    }
}

bool ParallelDeadlineGroup::isFinished() {
    return deadlineFinished_;
}

void ParallelDeadlineGroup::end(bool interrupted) {
    if (interrupted && !deadlineFinished_ && deadline_ != nullptr) {
        deadline_->end(true);
        deadlineFinished_ = true;
    }
    for (std::size_t i = 0; i < others_.size(); ++i) {
        if (!othersFinished_[i]) {
            others_[i]->end(true);
            othersFinished_[i] = true;
        }
    }
}

} // namespace cmd
