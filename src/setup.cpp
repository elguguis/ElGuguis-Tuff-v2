#include "setup.h"
#include "pros/abstract_motor.hpp"
#include "myFunctions.h"
#include "pros/motor_group.hpp"

pros::MotorGroup Elevator({13,-14}, pros::v5::MotorGears::red, pros::v5::MotorEncoderUnits::degrees);

pros::Motor Gripper(5,pros::v5::MotorGears::green, pros::v5::MotorEncoderUnits::degrees);

pros::Motor GripperPivot(-12, pros::v5::MotorGears::green, pros::v5::MotorEncoderUnits::degrees);

pros::Motor Funnel1(11, pros::v5::MotorGears::blue, pros::v5::MotorEncoderUnits::degrees);
pros::Motor Funnel2(15, pros::v5::MotorGears::green, pros::v5::MotorEncoderUnits::degrees);

pros::MotorGroup left_mg({-1, -2, -3,-4});    // Creates a motor group with forwards ports 1 & 3 and reversed port 2
pros::MotorGroup right_mg({6,7,8,9});

pros::IMU imu(16);

level actual_level = level::L1;
tower actual_tower = tower::SMALL;