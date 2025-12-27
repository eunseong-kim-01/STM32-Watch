/*
 * TimeWatch.h
 *
 *  Created on: Dec 18, 2025
 *      Author: kccistc
 *  Modified: 버튼 초기화 제거, 공용 버튼 사용
 */

#ifndef AP_TIMEWATCH_TIMEWATCH_H_
#define AP_TIMEWATCH_TIMEWATCH_H_

#include <stdio.h>
#include "stm32f4xx_hal.h"
#include "../driver/lcd/lcd.h"
#include "../driver/button/button.h"
#include "../driver/fnd/fnd.h"

typedef struct{
	int hour;
	int min;
	int sec;
	int msec;
} timeWatch_t;

void TimeWatch_Init();
void TimeWatch_ISR();
void TimeWatch_IncMSec();
void TimeWatch_DispLCD();
void TimeWatch_DispFND();
void TimeWatch_Excute();
void TimeWatch_Modify();
void TimeWatch_ModifyHour(button_state_t btnState);
void TimeWatch_ModifyMin(button_state_t btnState);
void TimeWatch_ModifySec(button_state_t btnState);

#endif /* AP_TIMEWATCH_TIMEWATCH_H_ */
