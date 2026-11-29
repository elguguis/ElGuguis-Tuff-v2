#include "myFunctions.h"
#include "liblvgl/llemu.hpp"
#include "pros/rtos.hpp"
#include "setup.h"
#include <cmath>

/*void intake(int funnel_speed, float gripper_speed){
    Funnel.move_velocity(funnel_speed);
    Gripper.move_velocity(gripper_speed);
}
*/
void gripper_pivot_to(int degrees, float power){
    GripperPivot.move_absolute(degrees, 200 * power);

}
/*
void elevate_to_distance(float inches){
    //inches to degrees
    float degrees = ((inches * 360) / ELEVATOR_CONVERSION_FACTOR);
    Elevator.move_absolute(degrees, 200);
}

void intake_mode(){
    intake(580, 0);
    gripper_pivot_to(-80, 0.5);
    elevate_to_distance(5);
    gripper_pivot_to(0, 0.5);
    intake(580, 150);
}

void post_intake_mode(){
    intake(580, 150);  
    elevate_to_distance(1);
}
*/

void elevate_level(tower tower, level level){

    switch(tower){

        case tower::SMALL:
            switch(level){
                case level::L1:
                    elevate_to_distance(TOWER_SMALL_L1);
                    break;
                case level::L2:
                    elevate_to_distance(TOWER_SMALL_L2);
                    break;
                case level::L3:
                    elevate_to_distance(TOWER_SMALL_L3);
                    break;
                case level::L4:
                    elevate_to_distance(TOWER_SMALL_L4);
                    break;
                case level::L5:
                    elevate_to_distance(TOWER_SMALL_L5);
                    break;
            }
            break; // IMPORTANTE

        case tower::MEDIUM:
            switch(level){
                case level::L1:
                    elevate_to_distance(TOWER_MEDIUM_L1);
                    break;
                case level::L2:
                    elevate_to_distance(TOWER_MEDIUM_L2);
                    break;
                case level::L3:
                    elevate_to_distance(TOWER_MEDIUM_L3);
                    break;
                case level::L4:
                    elevate_to_distance(TOWER_MEDIUM_L4);
                    break;
                case level::L5:
                    elevate_to_distance(TOWER_MEDIUM_L5);
                    break;
            }
            break; // IMPORTANTE

        case tower::TALL:
            switch(level){
                case level::L1:
                    elevate_to_distance(TOWER_TALL_L1);
                    break;
                case level::L2:
                    elevate_to_distance(TOWER_TALL_L2);
                    break;
                case level::L3:
                    elevate_to_distance(TOWER_TALL_L3);
                    break;
                case level::L4:
                    elevate_to_distance(TOWER_TALL_L4);
                    break;
                case level::L5:
                    elevate_to_distance(TOWER_TALL_L5);
                    break;
            }
            break; // IMPORTANTE
    }
}

/*
void place_pin(void){
    pros::delay(500);
    Gripper.move_velocity(100);
}

void intake_in(){
    Funnel.move_velocity(600);
    gripper_pivot_to(-80, 0.5);
    elevate_to_distance(3);
}

void intake_hold(){
    Funnel.move_velocity(0);
    Gripper.move_velocity(-180);
    gripper_pivot_to(INTAKE_ANGLE, 0.5);
}

void prepare_place(){
    if(actual_tower == tower::SMALL && (actual_level == level::L1)){
    gripper_pivot_to(PLACE_ANGLE_INCLINED, 0.5);
    } else {
    gripper_pivot_to(PLACE_ANGLE, 0.5);
    }
    Gripper.move_velocity(-200);
}

void eject_pin(){
    GripperPivot.brake();
    Gripper.move_velocity(180);
}

void stop_gripper(){
    Gripper.move_velocity(0);
}

void prepare_toggle(){
    elevate_to_distance(0);
    gripper_pivot_to(PREPARE_TOGGLE_ANGLE, 0.5);
}

void toggle(){
    elevate_to_distance(5);
}
    */

    // chassis..?
void drive(float speeeeeeed,float time_seconds){
    left_mg.move_velocity(speeeeeeed);
    right_mg.move_velocity(speeeeeeed);
    pros::delay(time_seconds*1000);
    left_mg.move_velocity(0);
    right_mg.move_velocity(0);
}