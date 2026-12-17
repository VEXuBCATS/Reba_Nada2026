#include "constants.h"

AllianceColor currentAlliance = RED;
bool allianceConfirmed = false;

const lemlib::Pose INITIAL_POSE(0, -64, 0);

const lemlib::Pose GOAL_POSES[GOAL_COUNT] = {
    lemlib::Pose(0, 0),          // 0: centro
    lemlib::Pose(-47, 23.5),     // 1
    lemlib::Pose(-47, -23.5),    // 2
    lemlib::Pose(-23.5, -47),    // 3
    lemlib::Pose(23.5, -47),     // 4
};
