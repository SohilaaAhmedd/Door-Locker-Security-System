/*
 * app1.c
 *
 *  Created on: Nov 3, 2023
 *      Author: Sohaila Ahmed
 */

#include "common_macros.h"
#include "std_types.h"
#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>
#include "keypad.h"
#include "LCD.h"
#include "Timer1.h"
#include "uart.h"
#include "app1.h"


/*******************************************************************************
 *                           Global Variables                                  *
 *******************************************************************************/
int password[PASSWORD_SIZE];			 // Array to store password
int confirmationPassword[PASSWORD_SIZE]; // Array to store re-enterd password
uint8 ifmatch = CORRECT_PASS;
uint8 press;             // stores pressed key value from keypad
uint8 receivedResponse;  // recevied flag from MC2

/*stores current state
 *  Display main options
 *  + open door
 *  - change password
 */
uint8 currentState = 0;
uint8 count1 = 0;        // counts how many times user entered wrong password
uint8 count2 = 0;       // counts how many times user entered wrong password

/*******************************************************************************
 *                               Main Function                                 *
 *******************************************************************************/

int main(void)
{
	/*
	 * Configuration Structure for the UART:
	 * Baud rate = 9600
	 * Eight bits data mode
	 * One stop bit
	 * No parity bits
	 */
	UART_ConfigType UART = {bit_8,Disabled,STOP_1bit,BR9600};
	UART_init(&UART);

	LCD_init();  //LCD initialization

	/*
	 * Display "Enter new password"
	 * Display "re-enter password"
	 * Check the password match
	 */
	passwordSystem();


	UART_sendByte(STORE_PASS); //Send flag to MC2 to store password
	sendPass();  //Function to send password to MC2

	while (1)
	{
		switch (currentState)
		{
		case 0:
			displayMainOptions(); /* display on LCD (+) open door or (-) change pass */
			press = KEYPAD_getPressedKey(); // Get pressed key from keypad
			if (press == '+')
			{
				currentState = 1;
			}
			else if (press == '-')
			{
				currentState = 2;
			}
			break;

		case 1:
			enterPass();               // Function to enter password
			UART_sendByte(CHECK_PASS); // Send flag to MC2 to check password
			sendPass();                // Send password by UART to MC2 to check
			//receive from MC2 if password is correct or not
			receivedResponse = UART_recieveByte();
			if (receivedResponse == CORRECT_PASSWORD)
			{
				// Function that triggers motor in MC2
				openDoor();
			}
			else
			{
				count1++;
				if (count1 == 3)
				{

					LCD_clearScreen();
					LCD_displayString("Robbery!!         ");
					UART_sendByte(ALARM);      // Send flag to MC2 to trigger alarm
					// wait for flag form MC2 that alarm ended
					if (UART_recieveByte() == FINISHED_ALARM)
					{
						//return to display menu
						currentState = 0;
						count1 = 0;
					}
				}
			}
			break;

		case 2:
			enterOldPass();    			     // Function to enter old password
			UART_sendByte(CHECK_OLD_PASS);   // Send flag to MC2 to check old password from EEPROM
			sendPass();                      // Send password by UART to MC2 to check
			//receive from MC2 if password is correct or not
			receivedResponse = UART_recieveByte();
			if (receivedResponse == CORRECT_PASSWORD)
			{

				/*
				 * Display "Enter new password"
				 * Display "re-enter password"
				 * Check the password match
				 */
				passwordSystem();
				//Send flag to MC2 to store password
				UART_sendByte(STORE_PASS);
				//Function to send password
				sendPass();
				currentState = 0;
			}
			else
			{
				count2++;
				if (count2 == 3)
				{
					LCD_clearScreen();
					LCD_displayString("Robbery!!          ");
					UART_sendByte(ALARM);   // Send flag to MC2 to trigger alarm

					// wait for flag form MC2 that alarm ended
					if (UART_recieveByte() == FINISHED_ALARM)
					{
						//return to display menu
						currentState = 0;
						count2 = 0;
					}
				}

			}
			break;

		}

	}

}


/*******************************************************************************
 *                                 Functions Definitions                       *
 *******************************************************************************/


/*
 * Display "Enter new password"
 * Display "re-enter password"
 * Check the password match
 */
void passwordSystem(void)
{
	do
	{
		LCD_clearScreen();
		LCD_moveCursor(0, 0);
		LCD_displayString("Enter New Pass:");
		LCD_moveCursor(1, 0);

		for (int i = 0; i < PASSWORD_SIZE; i++)
		{
			password[i] = KEYPAD_getPressedKey();   //Store each entered number from keypad in array
			LCD_displayCharacter('*');
			_delay_ms(4000);
		}

		while (KEYPAD_getPressedKey() != '=');
		_delay_ms(4000);

		LCD_clearScreen();
		LCD_moveCursor(0, 0);
		LCD_displayString("Re-Enter same Pass:");
		LCD_moveCursor(1, 0);

		for (int i = 0; i < PASSWORD_SIZE; i++)
		{
			confirmationPassword[i] = KEYPAD_getPressedKey();  //Store each entered number from keypad in array
			LCD_displayCharacter('*');
			_delay_ms(4000);
		}

		while (KEYPAD_getPressedKey() != '=')
			;
		_delay_ms(4000);

		for (int j = 0; j < PASSWORD_SIZE; j++)
		{
			if (password[j] != confirmationPassword[j]) // Check if passwords are matching
			{
				ifmatch = INCORRECT_PASS;
				break;
			}

			else
				ifmatch = CORRECT_PASS;

		}

	} while (ifmatch == INCORRECT_PASS);

}



//Function to send password to MC2
void sendPass(void)
{

	for (int i = 0; i < PASSWORD_SIZE; i++)
	{
		UART_sendByte(password[i]);
	}
}

/* display on LCD (+) open door or (-) change pass */
void displayMainOptions(void)
{
	LCD_moveCursor(0, 0);
	LCD_displayString("+:open door     ");
	LCD_moveCursor(1, 0);
	LCD_displayString("-:change pass   ");

}


// Function that triggers motor in MC2
void openDoor(void)
{
	LCD_clearScreen();
	LCD_displayString("door is unlocking");

	// Send flag to MC2 to rotate motor Clockwise
	UART_sendByte(ROTATE_MOTOR_CW);

	// Send flag to MC2 to rotate motor Clockwise
	if (UART_recieveByte() == FINISHED_ROTATING_CW)
	{
		UART_sendByte(DELAY_3_SEC);
	}
	if (UART_recieveByte() == FINISHED_DELAY)
	{
		LCD_clearScreen();
		LCD_displayString("door is locking  ");
		// Send flag to MC2 to rotate motor Clockwise
		UART_sendByte(ROTATE_MOTOR_ACW);
	}
	if (UART_recieveByte() == FINISHED_TOTAL_CYCLE)
	{
		currentState = 0;
	}

}

// Function to enter password
void enterPass(void)
{
	LCD_clearScreen();
	LCD_moveCursor(0, 0);
	LCD_displayString("Enter Pass: ");
	LCD_moveCursor(1, 0);
	_delay_ms(4000);

	for (int i = 0; i < PASSWORD_SIZE; i++)
	{
		password[i] = KEYPAD_getPressedKey(); //Store each entered number from keypad in array
		LCD_displayCharacter('*');
		_delay_ms(4000);
	}

	while (KEYPAD_getPressedKey() != '=');
	_delay_ms(2000);

}

// Function to enter old password
void enterOldPass(void)
{
	LCD_clearScreen();
	LCD_displayString("Enter old Pass: ");
	LCD_moveCursor(1, 0);
	_delay_ms(4000);

	for (int i = 0; i < PASSWORD_SIZE; i++)
	{
		password[i] = KEYPAD_getPressedKey(); //Store each entered number from keypad in array
		LCD_displayCharacter('*');
		_delay_ms(4000);
	}

	while (KEYPAD_getPressedKey() != '=');
	_delay_ms(4000);

}
