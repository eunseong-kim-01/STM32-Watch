/*
 * TimeWatch.c
 *
 *  Created on: Dec 18, 2025
 *      Author: kccistc
 *  Modified: 공용 버튼 사용, 버튼 연속 증가 문제 해결
 */

#include "TimeWatch.h"

enum {MODI_HOUR, MODI_MIN, MODI_SEC};

// 공용 버튼 핸들러 사용 (apMain.c에서 정의)
extern hBtn btnFunc1;  // MODI_MODE 버튼 (수정 항목 전환)
extern hBtn btnFunc2;  // MODI_UP 버튼 (값 증가)

int modifyState = 0;  // 0=HOUR, 1=MIN, 2=SEC

timeWatch_t timeWatchData = {12, 0, 0, 0};

void TimeWatch_Init()
{
    // 버튼 초기화는 apMain_Init()에서 수행
    // 여기서는 시계 데이터만 초기화
    modifyState = MODI_HOUR;
}

void TimeWatch_ISR()
{
	TimeWatch_IncMSec();
}

void TimeWatch_IncMSec()
{
	if (timeWatchData.msec == 999){
		timeWatchData.msec = 0;
	}else {
		timeWatchData.msec++;
		return;
	}

	if (timeWatchData.sec == 59){
		timeWatchData.sec = 0;
	}else {
		timeWatchData.sec++;
		return;
	}

	if (timeWatchData.min == 59){
		timeWatchData.min = 0;
	}else {
		timeWatchData.min++;
		return;
	}

	if (timeWatchData.hour == 23){
		timeWatchData.hour = 0;
	}else {
		timeWatchData.hour++;
	}

}

void TimeWatch_DispLCD()
{
	char str[80];
	char *modeStr[3] = {"hh", "mm", "ss"};
	static int prevMSec= 0, prevModifyMode = -1;  // -1로 초기화하여 첫 실행시 반드시 표시
	int curMSec = timeWatchData.msec/100;

	if(prevMSec != curMSec){
		prevMSec = curMSec;
		if (curMSec < 5){
			sprintf(str, "%02d:%02d:%02d", timeWatchData.hour, timeWatchData.min, timeWatchData.sec);
		}
		else {
			sprintf(str, "%02d %02d %02d", timeWatchData.hour, timeWatchData.min, timeWatchData.sec);
		}
		LCD_WriteStringXY(0, 6, str);
	}

	if(prevModifyMode != modifyState){
		prevModifyMode = modifyState;
		LCD_WriteStringXY(0, 4, modeStr[modifyState]);
	}
}

void TimeWatch_DispFND()
{
	static int prevMSec = 0;
	int curMSec = timeWatchData.msec/100;

	if(prevMSec != curMSec){
		prevMSec = curMSec;
		if (curMSec < 5){
			FND_SetDP(DIGIT_100, FND_DP_ON);
		}
		else {
			FND_SetDP(DIGIT_100, FND_DP_OFF);
		}
	}
	FND_SetNum(timeWatchData.hour*100 + timeWatchData.min);
}

void TimeWatch_Excute()
{
	TimeWatch_DispLCD();
	TimeWatch_DispFND();
}

void TimeWatch_Modify()
{
	// 공용 버튼 상태 확인
	button_state_t func1State = Button_GetState(&btnFunc1);
	button_state_t func2State = Button_GetState(&btnFunc2);

	switch(modifyState)
	{
	case MODI_HOUR:
		TimeWatch_ModifyHour(func2State);
		if(func1State == ACT_RELEASED){
			modifyState = MODI_MIN;
		}
		break;

	case MODI_MIN:
		TimeWatch_ModifyMin(func2State);
		if(func1State == ACT_RELEASED){
			modifyState = MODI_SEC;
		}
		break;

	case MODI_SEC:
		TimeWatch_ModifySec(func2State);
		if(func1State == ACT_RELEASED){
			modifyState = MODI_HOUR;
		}
		break;
	}
}

void TimeWatch_ModifyHour(button_state_t btnState)
{
	if (btnState == ACT_RELEASED){
		if (timeWatchData.hour == 23){
			timeWatchData.hour = 0;
		}
		else {
			timeWatchData.hour++;
		}
	}
}

void TimeWatch_ModifyMin(button_state_t btnState)
{
	if (btnState == ACT_RELEASED){
		if (timeWatchData.min == 59){
			timeWatchData.min = 0;
		}
		else {
			timeWatchData.min++;
		}
	}
}

void TimeWatch_ModifySec(button_state_t btnState)
{
	if (btnState == ACT_RELEASED){
		if (timeWatchData.sec == 59){
			timeWatchData.sec = 0;
		}
		else {
			timeWatchData.sec++;
		}
		timeWatchData.msec = 0;
	}
}
