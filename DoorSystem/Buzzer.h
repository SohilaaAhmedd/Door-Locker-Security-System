/*
 * Buzzer.h
 *
 *  Created on: Oct 30, 2023
 *      Author: Sohaila Ahmed
 */

#ifndef BUZZER_H_
#define BUZZER_H_

#define   BUZZER_PORT      PORTA_ID
#define   BUZZER_PIN       PIN0_ID


void BUZZER_init();
void bUZZER_on(void);
void BUZZER_off(void);



#endif /* BUZZER_H_ */
