#include "main.h"
#include "pros/adi.hpp"
#include "pros/rtos.hpp"
#include "pros/motors.hpp"
#include "pros/vision.hpp"

using namespace pros;

// Motor ports match lesson 5. Negative ports reverse motor direction.
#define LEFT_WHEELS_PORT 11
#define RIGHT_WHEELS_PORT -1
#define ARM_PORT 9
#define CLAW_PORT 15


/**
 * This function is called when the center button on the V5 LCD is pressed.
 * It can be used to perform actions such as starting a program or displaying
 * a message.
 */
void on_center_button() {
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

	pros::lcd::register_btn1_cb(on_center_button);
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
void autonomous() {}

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
	// Drivetrian definitions
	Motor left_wheels (LEFT_WHEELS_PORT);
    Motor right_wheels (RIGHT_WHEELS_PORT);
	// Practice: Try using the code above to define the right wheels

	// Claw and arm definitions
	Motor claw (CLAW_PORT);
	Motor arm (ARM_PORT); 
	arm.set_brake_mode(MOTOR_BRAKE_HOLD);

	// Controller definitions
	Controller master (CONTROLLER_MASTER);

	while (true) {
		// Finish the code so that the left stick controls the drive! (Tank drive)
		int power = master.get_analog(E_CONTROLLER_ANALOG_LEFT_Y);
		int turn = master.get_analog( E_CONTROLLER_ANALOG_LEFT_X );

		//  Now try setting the left and right wheels to move based on the left and right analog sticks (Arcade Drive)
		// Think about the advantages and disadvantages of both

		// What input from the controller will control the turning?
		int left = power + turn;
		int right = power - turn;
		
		left_wheels.move(left);
		right_wheels.move(right);
			

		// Set the arm to move based on the left bumpers
		if (master.get_digital(DIGITAL_L1)) {
			arm.move_velocity(100);
		}
		else if (master.get_digital(DIGITAL_L2)) {
			arm.move_velocity(-100);
		}
		else {
			arm.move_velocity(0);
		}

		// Set the claw to move based on the right bumpers
		// R1 and R2 move the claw in opposite directions; release to stop.
		if (master.get_digital(DIGITAL_R1)) {
			claw.move_velocity(100);
		}
		else if (master.get_digital(DIGITAL_R2)) {
			claw.move_velocity(-100);
		}
		else {
			claw.move_velocity(0);
		}

		pros::delay(2);
	}
}
