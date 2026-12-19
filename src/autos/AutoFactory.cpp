#include "autos/AutoFactory.hpp"

#include <memory>

#include "command/Commands.hpp"
#include "commands/ElevatorMoveToPositionCommand.hpp"
#include "commands/LemLibCommands.hpp"
#include "lemlib/asset.hpp"

ASSET(rutaPrueba1_txt);
ASSET(rutaPrueba2_txt);
ASSET(path1_txt);
ASSET(path2_txt);

cmd::CommandPtr AutoFactory::build(AutoMode mode,
                                   DrivetrainSubsystem& drivetrain,
                                   ElevatorSubsystem& elevator,
                                   BannerCallbackFn bannerCallback) {
    switch (mode) {
        case AutoMode::AUTO1:
            return buildAuto1(drivetrain);
        case AutoMode::AUTO2:
            return buildAuto2(drivetrain, elevator);
        case AutoMode::AUTO_TEST:
            return buildAutoTest(drivetrain, elevator);
        case AutoMode::AUTO_OFFSET:
            return buildAutoOffset(drivetrain, std::move(bannerCallback));
        default:
            return cmd::instant([] {});
    }
}

cmd::CommandPtr AutoFactory::buildAuto1(DrivetrainSubsystem& drivetrain) {
    return cmd::sequence({
        cmd::instant([&drivetrain] { drivetrain.setPose(0.0f, -64.0f, 0.0f); }, {&drivetrain}),
        std::make_shared<FollowPathCommand>(drivetrain, rutaPrueba2_txt, 18.0f, 6500),
        std::make_shared<MoveToPointCommand>(drivetrain, 0.0f, -64.0f, 2000),
        std::make_shared<TurnToHeadingCommand>(drivetrain, 0.0f, 1000),
        std::make_shared<MoveToPointCommand>(
            drivetrain, 0.0f, -64.0f, 2000, lemlib::MoveToPointParams{.forwards = false}),
    });
}

cmd::CommandPtr AutoFactory::buildAuto2(DrivetrainSubsystem& drivetrain,
                                        ElevatorSubsystem& elevator) {
    return cmd::sequence({
        cmd::instant([&drivetrain] { drivetrain.setPose(0.0f, -64.0f, 0.0f); }, {&drivetrain}),
        std::make_shared<FollowPathCommand>(drivetrain, path1_txt, 18.0f, 4000),
        std::make_shared<TurnToHeadingCommand>(drivetrain, 180.0f, 750),
        std::make_shared<ElevatorMoveToPositionCommand>(elevator, 5000.0, 1500),
        std::make_shared<MoveToPointCommand>(
            drivetrain, 0.0f, 0.0f, 1000, lemlib::MoveToPointParams{.maxSpeed = 80}),
        cmd::parallel({
            std::make_shared<MoveToPointCommand>(
                drivetrain,
                0.0f,
                24.0f,
                1000,
                lemlib::MoveToPointParams{.forwards = false, .maxSpeed = 80}),
            std::make_shared<ElevatorMoveToPositionCommand>(elevator, 500.0, 1500),
        }),
        std::make_shared<TurnToHeadingCommand>(drivetrain, 135.0f, 750),
        std::make_shared<FollowPathCommand>(drivetrain, path2_txt, 18.0f, 4000),
        std::make_shared<TurnToHeadingCommand>(drivetrain, 0.0f, 750),
        std::make_shared<MoveToPointCommand>(
            drivetrain,
            0.0f,
            -64.0f,
            3000,
            lemlib::MoveToPointParams{.forwards = false, .maxSpeed = 80}),
    });
}

cmd::CommandPtr AutoFactory::buildAutoTest(DrivetrainSubsystem& drivetrain,
                                           ElevatorSubsystem& elevator) {
    return cmd::sequence({
        cmd::instant([&drivetrain] { drivetrain.setPose(0.0f, 0.0f, 0.0f); }, {&drivetrain}),
        cmd::parallel({
            std::make_shared<MoveToPointCommand>(
                drivetrain, 0.0f, 32.0f, 1250, lemlib::MoveToPointParams{.maxSpeed = 80}),
            std::make_shared<ElevatorMoveToPositionCommand>(elevator, 2300.0, 1000),
        }),
        cmd::wait(1000),
        cmd::parallel({
            std::make_shared<MoveToPointCommand>(
                drivetrain,
                0.0f,
                15.0f,
                1250,
                lemlib::MoveToPointParams{.forwards = false, .maxSpeed = 80}),
            std::make_shared<ElevatorMoveToPositionCommand>(elevator, 200.0, 1000),
        }),
        std::make_shared<TurnToHeadingCommand>(
            drivetrain, 40.0f, 750, lemlib::TurnToHeadingParams{.maxSpeed = 80}),
        std::make_shared<MoveToPointCommand>(
            drivetrain, 11.5f, 22.5f, 1250, lemlib::MoveToPointParams{.maxSpeed = 80}),
        std::make_shared<SwingToHeadingCommand>(
            drivetrain,
            0.0f,
            lemlib::DriveSide::LEFT,
            750,
            lemlib::SwingToHeadingParams{.maxSpeed = 80}),
        std::make_shared<MoveToPointCommand>(
            drivetrain, 11.5f, 56.5f, 1250, lemlib::MoveToPointParams{.maxSpeed = 80}),
        std::make_shared<TurnToHeadingCommand>(
            drivetrain, -90.0f, 750, lemlib::TurnToHeadingParams{.maxSpeed = 80}),
        std::make_shared<MoveToPointCommand>(
            drivetrain, -19.0f, 56.5f, 1250, lemlib::MoveToPointParams{.maxSpeed = 80}),
        std::make_shared<TurnToHeadingCommand>(
            drivetrain, -180.0f, 750, lemlib::TurnToHeadingParams{.maxSpeed = 80}),
        std::make_shared<MoveToPointCommand>(
            drivetrain, -19.0f, 25.0f, 1250, lemlib::MoveToPointParams{.maxSpeed = 80}),
        std::make_shared<MoveToPointCommand>(
            drivetrain, 0.0f, 0.0f, 1250, lemlib::MoveToPointParams{.maxSpeed = 80}),
        std::make_shared<TurnToHeadingCommand>(
            drivetrain, 0.0f, 750, lemlib::TurnToHeadingParams{.maxSpeed = 80}),
        std::make_shared<MoveToPointCommand>(
            drivetrain,
            0.0f,
            0.0f,
            1250,
            lemlib::MoveToPointParams{.forwards = false, .maxSpeed = 80}),
    });
}

cmd::CommandPtr AutoFactory::buildAutoOffset(DrivetrainSubsystem& drivetrain,
                                             BannerCallbackFn bannerCallback) {
    return std::make_shared<CalibrateOffsetCommand>(drivetrain, std::move(bannerCallback));
}
