#include "main.h"
#include "pros/misc.h"
#include "setup.h"
#include "myFunctions.h"

/**
 * A callback function for LLEMU's center button.
 *
 * When this callback is fired, it will toggle line 2 of the LCD text between
 * "I was pressed!" and nothing.
 */
void on_center_button() {
	static bool pressed = false;
	pressed = !pressed;
	if (pressed) {
		pros::lcd::set_text(2, "I was pressed!");
	} else {
		pros::lcd::clear_line(2);
	}
}

/**
 * Runs initialization code. This occurs as soon as the program is started.
 *
 * All other competition modes are blocked by initialize; it is recommended
 * to keep execution time for this mode under a few seconds.
 */
void initialize() {
	pros::lcd::initialize();
	pros::lcd::set_text(1, "Hello PROS User!");
  GripperPivot.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
  GripperPivot.set_zero_position(0);
	pros::lcd::register_btn1_cb(on_center_button);
  left_mg.set_gearing(pros::E_MOTOR_GEAR_BLUE);
  right_mg.set_gearing(pros::E_MOTOR_GEAR_BLUE);
  left_mg.set_encoder_units(pros::E_MOTOR_ENCODER_DEGREES);
  right_mg.set_encoder_units(pros::E_MOTOR_ENCODER_DEGREES);
  left_mg.set_brake_mode(pros::E_MOTOR_BRAKE_BRAKE);
  right_mg.set_brake_mode(pros::E_MOTOR_BRAKE_BRAKE);
  imu.reset(true);

}

/**
 * Runs while the robot is in the disabled state of Field Management System or
 * the VEX Competition Switch, following either autonomous or opcontrol. When
 * the robot is enabled, this task will exit.
 */
void disabled() {}

/**
 * Runs after initialize(), and before autonomous when connected to the Field
 * Management System or the VEX Competition Switch. This is intended for
 * competition-specific initialization routines, such as an autonomous selector
 * on the LCD.
 *
 * This task will exit when the robot is enabled and autonomous or opcontrol
 * starts.
 */
void competition_initialize() {}

/**
 * Runs the user autonomous code. This function will be started in its own task
 * with the default priority and stack size whenever the robot is enabled via
 * the Field Management System or the VEX Competition Switch in the autonomous
 * mode. Alternatively, this function may be called in initialize or opcontrol
 * for non-competition testing purposes.
 *
 * If the robot is disabled or communications is lost, the autonomous task
 * will be stopped. Re-enabling the robot will restart the task, not re-start it
 * from where it left off.
 */
void autonomous() {
  drive(100,5.67);
}
//e
/**
 * Runs the operator control code. This function will be started in its own task
 * with the default priority and stack size whenever the robot is enabled via
 * the Field Management System or the VEX Competition Switch in the operator
 * control mode.
 *
 * If no competition control is connected, this function will run immediately
 * following initialize().
 *
 * If the robot is disabled or communications is lost, the
 * operator control task will be stopped. Re-enabling the robot will restart the
 * task, not resume it from where it left off.
 */
void opcontrol() {
  pros::Controller master(pros::E_CONTROLLER_MASTER);
  
  bool elevator_changed = false;

  bool l1_was_pressed = false;

  bool r1_was_pressed = false;
  bool r1_ejecting = false;
  uint32_t r1_eject_start = 0;

  bool l2_was_pressed = false;


  while (true) {
	pros::Controller master(pros::E_CONTROLLER_MASTER);
	  // Creates a motor group with forwards port 5 and reversed ports 4 & 6


	while (true) {
		pros::lcd::print(0, "%d %d %d", (pros::lcd::read_buttons() & LCD_BTN_LEFT) >> 2,
		                 (pros::lcd::read_buttons() & LCD_BTN_CENTER) >> 1,
		                 (pros::lcd::read_buttons() & LCD_BTN_RIGHT) >> 0);  // Prints status of the emulated screen LCDs

		// Arcade control scheme
		int dir = master.get_analog(ANALOG_RIGHT_Y);    // Gets amount forward/backward from left joystick
		int turn = master.get_analog(ANALOG_LEFT_X);  // Gets the turn left/right from right joystick
		                    
		pros::delay(20);                               // Run for 20 ms then update
    
    if (master.get_digital(pros::E_CONTROLLER_DIGITAL_LEFT)){
      left_mg.move((dir + turn) * 0.3);                      // Sets left motor voltage
		  right_mg.move((dir - turn) * 0.3);// Sets right motor voltage
    } else{
      left_mg.move(dir + turn);                      // Sets left motor voltage
		  right_mg.move(dir - turn);// Sets right motor voltage
    }

    if (master.get_digital(pros::E_CONTROLLER_DIGITAL_R1)){
      Elevator.move_velocity(100);
    } else if (master.get_digital(pros::E_CONTROLLER_DIGITAL_R2)){
      Elevator.move_velocity(-100);
    } else{
      Elevator.move_velocity(0);
    }

    if(master.get_digital(pros::E_CONTROLLER_DIGITAL_UP)){
      gripper_pivot_to(-85, 0.4);
    } else if(master.get_digital(pros::E_CONTROLLER_DIGITAL_DOWN)){
      gripper_pivot_to(0, 0.4);
    }

    if(master.get_digital(pros::E_CONTROLLER_DIGITAL_L1)){
      Funnel1.move_velocity(600);
      Funnel2.move_velocity(200);
      Gripper.move_velocity(-200);
    } else if(master.get_digital(pros::E_CONTROLLER_DIGITAL_L2)){
      Funnel1.move_velocity(-600);
      Funnel2.move_velocity(-200);
      Gripper.move_velocity(200);
    } else{
      Funnel1.move_velocity(0);
      Funnel2.move_velocity(0);
      Gripper.move_velocity(0);
    }



      //DRIVING ROBOT IN ARCADE MODE 
    /*elevator_changed = false;
    if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_B)){
      actual_tower = tower::SMALL;
    } else if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_A)){
      actual_tower = tower::MEDIUM;
    } else if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_X)){
      actual_tower = tower::TALL; 
    }

    if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_DOWN)){
      actual_level = level::L1;
      elevator_changed = true;
    } else if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_RIGHT)){
      actual_level = level::L2;
      elevator_changed = true;
    } else if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_UP)){
      actual_level = level::L3;
      elevator_changed = true;
    } else if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_LEFT)){
      actual_level = level::L4;
      elevator_changed = true;
    } else if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_Y)){
      actual_level = level::L5;
      elevator_changed = true;
    }

    if (elevator_changed) {
      elevate_level(actual_tower, actual_level);
      pros::lcd::print(1, "Tower = %d Level = %d", static_cast<int>(actual_tower), static_cast<int>(actual_level));
    }

    bool l1_pressed =
    master.get_digital(pros::E_CONTROLLER_DIGITAL_L1);

if (l1_pressed) {
    intake_in();
}

if (!l1_pressed && l1_was_pressed) {
    intake_hold();
}

l1_was_pressed = l1_pressed;


// =======================
// R1 - PLACE / EJECT
// =======================

bool r1_pressed =
    master.get_digital(pros::E_CONTROLLER_DIGITAL_R1);

if (r1_pressed) {
    r1_ejecting = false;
    prepare_place();
}

// Detectar cuando se suelta R1
if (!r1_pressed && r1_was_pressed) {
    eject_pin();

    r1_ejecting = true;
    r1_eject_start = pros::millis();
}

// Después de 1000 ms detener gripper
if (r1_ejecting) {
    if (pros::millis() - r1_eject_start >= 1000) {
        stop_gripper();
        r1_ejecting = false;
    }
}

r1_was_pressed = r1_pressed;


// =======================
// L2 - TOGGLE
// =======================

bool l2_pressed =
    master.get_digital(pros::E_CONTROLLER_DIGITAL_L2);

if (l2_pressed) {
    prepare_toggle();
}

// Detectar cuando se suelta L2
if (!l2_pressed && l2_was_pressed) {
    toggle();
}

l2_was_pressed = l2_pressed;
*/
    pros::delay(20);   
		}
	}
}