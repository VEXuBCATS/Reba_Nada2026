#pragma once

#include <initializer_list>
#include <memory>
#include <unordered_set>

namespace cmd {

class Subsystem;
class Command;
using CommandPtr = std::shared_ptr<Command>;

class Command {
public:
    virtual ~Command() = default;

    virtual void initialize() {}
    virtual void execute() {}
    virtual bool isFinished() { return false; }
    virtual void end(bool /*interrupted*/) {}

    virtual bool runsWhenDisabled() const { return false; }

    const std::unordered_set<Subsystem*>& getRequirements() const { return requirements_; }

    bool hasRequirement(Subsystem* subsystem) const {
        return requirements_.find(subsystem) != requirements_.end();
    }

    void addRequirement(Subsystem* subsystem) {
        if (subsystem != nullptr) {
            requirements_.insert(subsystem);
        }
    }

    void addRequirements(std::initializer_list<Subsystem*> subsystems) {
        for (Subsystem* subsystem : subsystems) {
            addRequirement(subsystem);
        }
    }

    void addRequirements(const std::unordered_set<Subsystem*>& subsystems) {
        for (Subsystem* subsystem : subsystems) {
            addRequirement(subsystem);
        }
    }

private:
    std::unordered_set<Subsystem*> requirements_;
};

} // namespace cmd
