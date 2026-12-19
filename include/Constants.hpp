#pragma once

#include <array>
#include <cstdint>

#include "lemlib/pose.hpp"

enum class AllianceColor {
    RED,
    BLUE,
    ANY
};

enum class AutoMode {
    AUTO1 = 0,
    AUTO2,
    AUTO_TEST,
    AUTO_OFFSET,
    COUNT
};

inline constexpr std::array<const char*, static_cast<std::size_t>(AutoMode::COUNT)>
    kAutoModeNames = {
        "auto1",
        "auto2",
        "autoTest",
        "autoOffset",
};

inline const char* allianceColorName(AllianceColor color) {
    switch (color) {
        case AllianceColor::RED:
            return "RED";
        case AllianceColor::BLUE:
            return "BLUE";
        default:
            return "ANY";
    }
}

namespace Constants {

namespace Ports {
inline constexpr std::int8_t LEFT_MOTOR_1 = -11;
inline constexpr std::int8_t LEFT_MOTOR_2 = -12;
inline constexpr std::int8_t LEFT_MOTOR_3 = 19;

inline constexpr std::int8_t RIGHT_MOTOR_1 = 1;
inline constexpr std::int8_t RIGHT_MOTOR_2 = 2;
inline constexpr std::int8_t RIGHT_MOTOR_3 = -9;

// Synced with origin/main (3fcd644)
inline constexpr std::int8_t ELEVATOR_MOTOR_1 = -15;
inline constexpr std::int8_t ELEVATOR_MOTOR_2 = -8;

inline constexpr std::int8_t TOGGLE_MOTOR = 17;

inline constexpr std::uint8_t IMU = 10;
inline constexpr std::int8_t HORIZONTAL_ENCODER = 18;
inline constexpr std::int8_t VERTICAL_ENCODER = -4;
inline constexpr std::uint8_t OPTICAL_SENSOR = 13;
inline constexpr std::uint8_t AI_VISION = 14;

// Synced with origin/main (ece803b): claw on B, wrist (180 turn) on A
inline constexpr char CLAW_PISTON = 'B';
inline constexpr char WRIST_PISTON = 'A';
} // namespace Ports

namespace Drivetrain {
inline constexpr float TRACK_WIDTH = 15.0f;
inline constexpr float RPM = 360.0f;
inline constexpr float HORIZONTAL_DRIFT = 2.0f;

inline constexpr float HORIZONTAL_WHEEL_OFFSET = -7.5f;
inline constexpr float VERTICAL_WHEEL_OFFSET = 3.5f;
inline constexpr double TRACKING_WHEEL_DIAMETER = 2.0; // inches

inline constexpr float LATERAL_KP = 12.5f;
inline constexpr float LATERAL_KI = 0.0f;
inline constexpr float LATERAL_KD = 38.0f;

inline constexpr float ANGULAR_KP = 2.75f;
inline constexpr float ANGULAR_KI = 0.0f;
inline constexpr float ANGULAR_KD = 25.0f;
inline constexpr float ANGULAR_SLEW = 3.0f;

inline const lemlib::Pose INITIAL_POSE(0.0f, -64.0f, 0.0f);
} // namespace Drivetrain

namespace Field {
inline const std::array<lemlib::Pose, 5> GOAL_POSES = {
    lemlib::Pose(0.0f, 0.0f),
    lemlib::Pose(-47.0f, 23.5f),
    lemlib::Pose(-47.0f, -23.5f),
    lemlib::Pose(-23.5f, -47.0f),
    lemlib::Pose(23.5f, -47.0f),
};
} // namespace Field

namespace Elevator {
inline constexpr int MIN_HEIGHT = 15;
inline constexpr int MAX_HEIGHT = 5950; // Synced with origin/main (ece803b)
inline constexpr int MIN_WRIST_POSITION = 200;

inline constexpr int MIN_LEVEL = 0;
inline constexpr int MAX_LEVEL = 6; // Synced with origin/main (ece803b)
inline constexpr int DEFAULT_LEVEL = 1;

inline constexpr int VELOCITY = 200;
inline constexpr double SCORE_DROP_DELTA = -300.0;
inline constexpr std::uint32_t INTAKE_RELEASE_DELAY_MS = 250;

// Goal groups matching calculateNearGoal() buckets:
// 0 -> goal 0 | 1 -> goals 1 or 4 | 2 -> goals 2 or 3
inline constexpr int goalGroup(int goalIndex) {
    if (goalIndex == 0) {
        return 0;
    }
    if (goalIndex == 1 || goalIndex == 4) {
        return 1;
    }
    return 2;
}

// Levels 0..6 synced with origin/main (ece803b)
inline constexpr std::array<std::array<int, 3>, 7> LEVEL_HEIGHTS = {{
    {15, 15, 15},       // Level 0
    {1750, 1300, 950},  // Level 1
    {2600, 2200, 1750}, // Level 2
    {3600, 3200, 2820}, // Level 3
    {4600, 4050, 3800}, // Level 4 (goal 0 fixed 3600 -> 4600)
    {5600, 4900, 4780}, // Level 5
    {5950, 5250, 5130}, // Level 6 (level 5 + 350)
}};
} // namespace Elevator

namespace Toggle {
inline constexpr int RUN_VELOCITY = 100;
inline constexpr int LED_PWM = 100;

inline constexpr double RED_HUE_HIGH = 345.0;
inline constexpr double RED_HUE_LOW = 15.0;
inline constexpr double BLUE_HUE_MIN = 180.0;
inline constexpr double BLUE_HUE_MAX = 300.0;
inline constexpr double YELLOW_HUE_MIN = 30.0;
inline constexpr double YELLOW_HUE_MAX = 80.0;
} // namespace Toggle

namespace Autonomous {
inline constexpr std::uint32_t TIMED_AUTO_COUNTDOWN_S = 3;
inline constexpr std::uint32_t TIMED_AUTO_DURATION_MS = 30000;
inline constexpr std::uint32_t TIMED_AUTO_STATUS_HOLD_MS = 2500;
inline constexpr std::uint32_t OFFSET_DISPLAY_HOLD_MS = 3000;
} // namespace Autonomous

namespace Controls {
inline constexpr int LEVEL_STICK_THRESHOLD = 120;
inline constexpr std::uint32_t LOOP_DT_MS = 20;
inline constexpr std::uint32_t DISPLAY_DT_MS = 50;
} // namespace Controls

} // namespace Constants
