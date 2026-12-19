#pragma once

#include <cstdint>
#include <functional>
#include <string>

#include "Constants.hpp"
#include "command/Command.hpp"
#include "subsystems/DrivetrainSubsystem.hpp"
#include "subsystems/ElevatorSubsystem.hpp"

class AutoFactory {
public:
    using BannerCallbackFn =
        std::function<void(const std::string&, const std::string&, std::uint32_t)>;

    static cmd::CommandPtr build(AutoMode mode,
                                 DrivetrainSubsystem& drivetrain,
                                 ElevatorSubsystem& elevator,
                                 BannerCallbackFn bannerCallback = nullptr);

    static cmd::CommandPtr buildAuto1(DrivetrainSubsystem& drivetrain);
    static cmd::CommandPtr buildAuto2(DrivetrainSubsystem& drivetrain,
                                      ElevatorSubsystem& elevator);
    static cmd::CommandPtr buildAutoTest(DrivetrainSubsystem& drivetrain,
                                         ElevatorSubsystem& elevator);
    static cmd::CommandPtr buildAutoOffset(DrivetrainSubsystem& drivetrain,
                                           BannerCallbackFn bannerCallback = nullptr);
};
