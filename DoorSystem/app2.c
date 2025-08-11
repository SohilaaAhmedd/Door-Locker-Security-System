/*
 * app2.c
 *
 *  Created on: Nov 4, 2023
 *      Author: Sohaila Ahmed
 */


#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>
#include"common_macros.h"
#include"app2.h"
#include"std_types.h"
#include"external_eeprom.h"
#include"twi.h"
#include"DC_Motor.h"
#include"Timer1.h"
#include"uart.h"
#include"Buzzer.h"

/*******************************************************************************
 *                           Global Variables                                  *
 *******************************************************************************/

uint8 receivedpass[5];  // Array stores received password from MC1
uint16 recieve;         // variable stores all flags received from MC1
uint8 checkedPass[5];     // Array stores password read from EEPROM
uint16 g_tick=0;        // variable stores number of overflows of timer


/*******************************************************************************
 *                                 Main Function                               *
 *******************************************************************************/

int main(void)
{
	/* Enable global interrupt */
	SREG |= (1<<7);

	/*
	 * Configuration Structure for the UART:
	 * Baud rate = 9600
	 * Eight bits data mode
	 * One stop bit
	 * No parity bits
	 */
	UART_ConfigType UART ={bit_8,Disabled,STOP_1bit,BR9600};
	UART_init(&UART);

	/*
	 * Configuration Structure for the TWI:
	 * SCL Frequency
	 * SLAVE_ADDRESS = 0x02
	 */
	TWI_ConfigType TWI = {0x02,400000};
	TWI_init(&TWI);

	/*
	 * Configuration structure for the timer:
	 * 1.Compare Mode
	 * 2.initial value=0
	 * 3.prescaler = 1024
	 * 4.compare value = 7813
	 */
	Timer1_ConfigType Timer1 = {0,7813,CLK_1024,CTC_ICR};

	DcMotor_init();  // Set direction for motor pins
	BUZZER_init();   // Set direction for buzzer pin

	while(1)
	{
		recieve = UART_recieveByte();        // receive and store all flags from MC1

		switch(recieve)                		 // switch on received flag
		{
		case STORE_PASS:
			recievePassword(); 	// receive password from MC1
			savePassword();    	// save password received from MC1 in EEPROM
			break;

		case  CHECK_PASS:
			recievePassword();          // receive password from MC1
			if(checkPassword() == 1)    // if password mathes
			{ UART_sendByte(CORRECT_PASSWORD); }  // send flag to MC1
			else
			{ UART_sendByte(FALSE_PASSWORD); }    // send flag to MC1

			break;

		case ROTATE_MOTOR_CW:
			// Make motor rotate Clockwise for 15 s
			DcMotor_rotate(CW);
			// assigning call back function of the timer
			Timer1_setCallBack(g_tickCounterMotor_CW);
			// send config. of timer
			Timer1_init(&Timer1);
			break;

		case  DELAY_3_SEC:
			// Hold motor for 3 sec
			DcMotor_rotate(OFF);
			// assigning call back function of the timer
			Timer1_setCallBack(g_tickHoldMotor);
			// send config. of timer
			Timer1_init(&Timer1);

			break;

		case ROTATE_MOTOR_ACW:
			// Make motor rotate Anti Clockwise for 15 sec
			DcMotor_rotate(A_CW);
			// assigning call back function of the timer
			Timer1_setCallBack(g_tickCounterMotor_ACW);
			// send config. of timer
			Timer1_init(&Timer1);

			break;

		case ALARM:
			// Make buzzer ring for 1 minute
			// Set pin of buzzer to 1
			bUZZER_on();
			// assigning call back function of the timer
			Timer1_setCallBack(g_tickCounter_Alarm);
			// send config. of timer
			Timer1_init(&Timer1);
			break;

		case CHECK_OLD_PASS:
			recievePassword();            // receive password from MC1
			if (checkOldPassword() == 1)  // if password matches
			{
				UART_sendByte(CORRECT_PASSWORD);  // send flag to MC1
			}
			else
			{
				UART_sendByte(FALSE_PASSWORD);    // send flag to MC1
			}
			break;

		}

	}

}


/*******************************************************************************
 *                                 Functions Definitions                       *
 *******************************************************************************/


//Function to receive password from MC1
void recievePassword()
{
	for(int i=0; i<5; i++ )
	{
		receivedpass[i] = UART_recieveByte();   // receive password in Array
	}

}

// save password received from MC1 in EEPROM
void savePassword()
{

	for (int i = 0; i < 5; i++)
	{
		EEPROM_writeByte(0x0311 + i, receivedpass[i]);  // save received password in EEPROM
		_delay_ms(100);
	}

}

// checks if received Password from MC1 matches the Password saved in EEPROM
uint8
checkPassword()
{
	for (int i = 0; i < 5; i++)
	{
		EEPROM_readByte(0x0311 + i, &checkedPass[i]);   // read saved password in EEPROM
		_delay_ms(100);
	}

	for (int i = 0; i < 5; i++)
	{
		if(receivedpass[i] !=  checkedPass[i])             // Check if passwords are matching
			return 0;
	}

	return 1;

}


// checks if received Password from MC1 matches the Old Password saved in EEPROM
uint8
checkOldPassword()
{
	for (int i = 0; i < 5; i++)
	{
		EEPROM_readByte(0x0311 + i, &checkedPass[i]);   // read saved password in EEPROM
		_delay_ms(100);
	}


	for (int i = 0; i < 5; i++)
	{
		if (receivedpass[i] != checkedPass[i])           // Check if passwords are matching
			return 0;
	}

	return 1;
}


/*
 *  Description : Function to handle a time-dependant operation
 * 	Counts 15 seconds to open the door
 */
void g_tickCounterMotor_CW()
{
	g_tick++;

	if(g_tick == 15)
	{
		Timer1_deinit();                      // Turn off timer
		g_tick=0;                             // start g_ticks from 0 again
		UART_sendByte(FINISHED_ROTATING_CW);  // send flag to MC1 that motor finished rotating Clockwise

	}

}

/*
 * Description : Function to handle the time-dependant operation
 * Counts 3 seconds in which the motor is stopped
 */

void g_tickHoldMotor()
{
	if(g_tick == 3)
	{
		Timer1_deinit();                 // Turn off timer
		g_tick=0;                        // start g_ticks from 0 again
		UART_sendByte(FINISHED_DELAY);   // send flag to MC1 that motor finished his holding delay
	}

}


/*
 * Description : Function to handle the time-dependant operation
 * Counts 15 seconds while closing the door then stops the motor
 */
void g_tickCounterMotor_ACW()
{
	g_tick++;

	if(g_tick== 15)
	{
		Timer1_deinit();                       // Turn off timer
		g_tick=0;                              // start g_ticks from 0 again
		DcMotor_rotate(OFF);                   // Turn off motor
		UART_sendByte(FINISHED_TOTAL_CYCLE);   // send flag to MC1 that motor finished rotating totally
	}

}

/*
 * Description : Function to handle the time-dependant operation
 * Counts 60 seconds in case of 3 wrong password entries and then turns off buzzer
 */
void g_tickCounter_Alarm()
{
	g_tick++;

	if(g_tick == 60)
	{
		Timer1_deinit();                  // Turn off timer
		g_tick=0;                         // start g_ticks from 0 again
		BUZZER_off();                     // Turn off buzzer
		UART_sendByte(FINISHED_ALARM);    // send flag to MC1 that alarm finished
	}
}

