/*
 * Buzzer.c
 *
 *  Created on: Oct 30, 2023
 *      Author: Sohaila Ahmed
 */


#include "Buzzer.h"
#include "gpio.h"
#include "std_types.h"

void BUZZER_init()
{
	/*
	 * set the buzzer pin to output
	 * turn the buzzer off
	 */
	GPIO_setupPinDirection(BUZZER_PORT,BUZZER_PIN,PIN_OUTPUT);
	GPIO_writePin(BUZZER_PORT,BUZZER_PIN,LOGIC_LOW);
}

/*
 * turn the buzzer on
 */
void bUZZER_on(void)
{
	GPIO_writePin(BUZZER_PORT,BUZZER_PIN,LOGIC_HIGH);
}

/*
 * turn the buzzer off
 */
void BUZZER_off(void)
{
	GPIO_writePin(BUZZER_PORT,BUZZER_PIN,LOGIC_LOW);
}
