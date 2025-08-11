/*
 * Timer1.h
 *
 *  Created on: Oct 30, 2023
 *      Author: Sohaila Ahmed
 */

#ifndef TIMER1_H_
#define TIMER1_H_

#include "std_types.h"

typedef enum
{
	NORMAL,CTC_OCR = 4,CTC_ICR = 12
}Timer1_Mode;


typedef enum
{
	NO_CLK_SRC,CLK_1,CLK_8,CLK_64,CLK_256,CLK_1024
}Timer1_Prescaler;



typedef struct {
 uint16 initial_value;
 uint16 compare_value; // it will be used in compare mode only.
 Timer1_Prescaler prescaler;
 Timer1_Mode mode;
} Timer1_ConfigType;




void Timer1_init(const Timer1_ConfigType * Config_Ptr);
void Timer1_deInit(void);
void Timer1_setCallBack(void(*a_ptr)(void));




#endif /* TIMER1_H_ */
