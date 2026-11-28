#include "setup.h"
#include "pros/abstract_motor.hpp"
#include "myFunctions.h"

pros::MotorGroup Elevator({13,-14}, pros::v5::MotorGears::green, pros::v5::MotorEncoderUnits::degrees);

pros::Motor Gripper(5,pros::v5::MotorGears::green, pros::v5::MotorEncoderUnits::degrees);

pros::Motor GripperPivot(12, pros::v5::MotorGears::green, pros::v5::MotorEncoderUnits::degrees);

pros::MotorGroup Funnel({10,15}, pros::v5::MotorGears::blue, pros::v5::MotorEncoderUnits::degrees);

level actual_level = level::L1;
tower actual_tower = tower::SMALL;