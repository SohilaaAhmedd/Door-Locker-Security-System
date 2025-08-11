/*
 * app1.h
 *
 *  Created on: Nov 4, 2023
 *      Author: Sohaila Ahmed
 */

#ifndef APP1_H_
#define APP1_H_

#define PASSWORD_SIZE     5
#define CORRECT_PASS          1
#define INCORRECT_PASS      0

#define STORE_PASS            'a'
#define CHECK_PASS            'b'
#define CHECK_OLD_PASS        'c'
#define ROTATE_MOTOR_CW       'd'
#define ROTATE_MOTOR_ACW      'e'
#define ALARM                 'g'
#define DELAY_3_SEC           's'

#define CORRECT_PASSWORD      't'
#define FALSE_PASSWORD        'i'
#define FINISHED_ROTATING_CW  'x'
#define FINISHED_TOTAL_CYCLE  'f'
#define FINISHED_ALARM        'm'
#define FINISHED_DELAY        'j'

/*******************************************************************************
 *                           Functions Prototypes                              *
 *******************************************************************************/

void passwordSystem(void);
void sendPassword(void);
void displayMainOptions(void);
void openDoor(void);
void enterPassword(void);
void enterOldPassword(void);

#endif /* APP1_H_ */
