#pragma once
#include "setup.h"

void intake(int hopper_speed, float gripper_speed);

void gripper_pivot_to(int degrees, float power);

void elevate_to_distance(float inches);

void intake_mode();

void elevate_level(tower tower, level level);

void place_pin(void);

void intake_in();
void intake_hold();

void prepare_place();
void eject_pin();
void stop_gripper();

void prepare_toggle();
void toggle();

//chassis maybe..?
float in_to_deg(float inches);

void stop_drive(void);

void drive(float speeeeeeed,float time_seconds);