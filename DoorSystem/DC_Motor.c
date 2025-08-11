/*
 * DC_Motor.c
 *
 *  Created on: Oct 13, 2023
 *      Author: Sohaila Ahmed
 */

#include"DC_Motor.h"
#include"common_macros.h"
#include"gpio.h"


void DcMotor_init(void)
{
	/*make the two pins output*/
	GPIO_setupPinDirection(DC_MOTOR_PORT,DC_MOTOR_IN_1,PIN_OUTPUT);
	GPIO_setupPinDirection(DC_MOTOR_PORT,DC_MOTOR_IN_2,PIN_OUTPUT);
	/*stop the motor at fisrt*/
	GPIO_writePin(DC_MOTOR_PORT,DC_MOTOR_IN_1,LOGIC_LOW);
	GPIO_writePin(DC_MOTOR_PORT,DC_MOTOR_IN_2,LOGIC_LOW);
}


void DcMotor_rotate(DcMotor_State state)
{
	/* Rotate Motor ClockWise */
	if (state == CW)
		{
			GPIO_writePin(DC_MOTOR_IN_2, DC_MOTOR_IN_2, LOGIC_LOW);
			GPIO_writePin(DC_MOTOR_IN_1, DC_MOTOR_IN_1, LOGIC_HIGH);
		}

		/* Rotate Motor Anti-ClockWise */
	else if (state == A_CW)
		{
			GPIO_writePin(DC_MOTOR_IN_2, DC_MOTOR_IN_2, LOGIC_HIGH);
			GPIO_writePin(DC_MOTOR_IN_1, DC_MOTOR_IN_1, LOGIC_LOW);
		}

		/* Stop motor */
	else if (state == OFF)
		{
			GPIO_writePin(DC_MOTOR_IN_1, DC_MOTOR_IN_1, LOGIC_LOW);
			GPIO_writePin(DC_MOTOR_IN_2, DC_MOTOR_IN_2, LOGIC_LOW);

		}
}
