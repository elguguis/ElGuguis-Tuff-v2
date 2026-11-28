#pragma once
#include "pros/motors.hpp"
#include "pros/motor_group.hpp"
#define ELEVATOR_CONVERSION_FACTOR 2.3125

#define WHEEL_DIAMETER 3.25

#define PI 3.141592653589793

#define wheelCircumference (WHEEL_DIAMETER * PI)

extern pros::MotorGroup Elevator;

extern pros::Motor Gripper;

extern pros::Motor GripperPivot;

extern pros::MotorGroup Funnel;

enum class tower{
        SMALL,
        MEDIUM,
        TALL
};

enum class level{
    L1,
    L2,
    L3,
    L4,
    L5
};

extern tower actual_tower;
extern level actual_level;

const float INTAKE_ANGLE = 0;
const float PLACE_ANGLE = -100;
const float PLACE_ANGLE_INCLINED = -55;
const float PREPARE_TOGGLE_ANGLE = -100;
const float TOGGLE_ANGLE = -140;

const float TOWER_SMALL_L1 = 0;
const float TOWER_SMALL_L2 = 0;
const float TOWER_SMALL_L3 = 10;
const float TOWER_SMALL_L4 = 18;
const float TOWER_SMALL_L5 = 26;
const float TOWER_MEDIUM_L1 = 0;
const float TOWER_MEDIUM_L2 = 1;
const float TOWER_MEDIUM_L3 = 10;
const float TOWER_MEDIUM_L4 = 18.1875;
const float TOWER_MEDIUM_L5 = 26.375;

const float TOWER_TALL_L1 = 0;
const float TOWER_TALL_L2 = 6.75;
const float TOWER_TALL_L3 = 14.9375;
const float TOWER_TALL_L4 = 23.125;
const float TOWER_TALL_L5 = 31.3125;