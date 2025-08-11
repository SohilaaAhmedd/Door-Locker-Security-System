/*
 * app2.h
 *
 *  Created on: Nov 4, 2023
 *      Author: Sohaila Ahmed
 */

#ifndef APP2_H_
#define APP2_H_

#include "std_types.h"

/*******************************************************************************
 *                                 Definitions                                      *
 *******************************************************************************/

#define PASSWORD_SIZE         5
#define CORRECTPASS           1
#define INCORRECTPASS         0

#define PASSWORD_SIZE         5
#define TRUEPASS              1
#define WRONGPASS             0

#define STORE_PASS           'a'
#define CHECK_PASS           'b'
#define CHECK_OLD_PASS       'c'
#define ROTATE_MOTOR_CW      'd'
#define ROTATE_MOTOR_ACW     'e'
#define ALARM                'g'
#define DELAY_3_SEC          's'

#define CORRECT_PASSWORD     't'
#define FALSE_PASSWORD       'i'
#define FINISHED_ROTATING_CW 'x'
#define FINISHED_TOTAL_CYCLE 'f'
#define FINISHED_ALARM       'm'
#define FINISHED_DELAY       'j'


/*******************************************************************************
 *                           Functions Prototypes                              *
 *******************************************************************************/
void recievePassword();
void savePassword();
uint8 checkPassword();
uint8 checkOldPassword();
void g_tickCounterMotor_CW();
void g_tickCounterMotor_ACW();
void g_tickCounter_Alarm();
void g_tickHoldMotor();

#endif /* APP2_H_ */
