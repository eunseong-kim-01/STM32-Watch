

/*
 * apMain.c
 *
 *  Created on: Dec 18, 2025
 *      Author: kccistc
 *  Modified: 공용 버튼 핸들러로 통합, 버튼 충돌 문제 해결
*/


#include "apMain.h"

extern I2C_HandleTypeDef hi2c1;
extern TIM_HandleTypeDef htim2; // 1ms timer interrupt
extern TIM_HandleTypeDef htim3;
extern UART_HandleTypeDef huart2;

enum {TIME_WATCH, STOP_WATCH, TIME_MODIFY};
extern timeWatch_t timeWatchData;

// 공용 버튼 핸들러 정의 (모든 모듈에서 공유)
hBtn btnMode;   // PC10 - 모드 전환
hBtn btnFunc1;  // PC11 - RUN/STOP 또는 MODI_MODE
hBtn btnFunc2;  // PC12 - CLEAR 또는 MODI_UP

void apMain_Init() {
    LCD_Init(&hi2c1);

    // 공용 버튼 초기화 (한 번만 수행)
    Button_Init(&btnMode, GPIOC, GPIO_PIN_10);
    Button_Init(&btnFunc1, GPIOC, GPIO_PIN_11);
    Button_Init(&btnFunc2, GPIOC, GPIO_PIN_12);

    StopWatch_Init();
    TimeWatch_Init();
    StepMotor_Init();
    StepMotor_SetInitialPosition(timeWatchData);  // 현재 시간 위치로 초기화
    HAL_TIM_Base_Start_IT(&htim2);
}

void SeoulWatch_DispMode(int state)
{
	if (state == TIME_WATCH){
		LCD_WriteStringXY(0, 0, "TIME  ");
	}
	else if (state == STOP_WATCH){
		LCD_WriteStringXY(0, 0, "SWTC  ");
	}
	else {
		LCD_WriteStringXY(0, 0, "MODI");  // "MODI" 뒤에 hh/mm/ss가 붙음
	}
}


void apMain() {
    int watchState = TIME_WATCH;
    int prevWatchState = -1;  // 이전 상태 추적

    while(1) {
        // 배경에서 항상 모터 위치 계산
        StepMotor_SyncTime(timeWatchData);

        SeoulWatch_DispMode(watchState);

        // 모드 전환 버튼 상태 확인
        button_state_t modeBtn = Button_GetState(&btnMode);

        // 모드가 바뀌면 LCD 초기화
        if(prevWatchState != watchState){
            prevWatchState = watchState;
            if(watchState == TIME_MODIFY){
                LCD_WriteStringXY(0, 4, "hh");  // MODIFY 진입 시 바로 hh 표시
            }
            else {
                LCD_WriteStringXY(0, 4, "  ");  // 다른 모드에선 지우기
            }
        }

        switch (watchState) {
            case TIME_WATCH:
                TimeWatch_Excute();
                if (modeBtn == ACT_RELEASED){
                    watchState = STOP_WATCH;
                }
                break;
            case STOP_WATCH:
                StopWatch_Excute();
                if (modeBtn == ACT_RELEASED){
                    watchState = TIME_MODIFY;
                }
                break;
            case TIME_MODIFY:
                TimeWatch_Excute();  // 시간 표시는 계속
                TimeWatch_Modify();
                if (modeBtn == ACT_RELEASED){
                    watchState = TIME_WATCH;
                }
                break;
        }
    }
}

/*

 apMain.c
 *
 *  테스트용: 60초에 모터 1바퀴 도는지 확인


#include "apMain.h"

extern I2C_HandleTypeDef hi2c1;
extern TIM_HandleTypeDef htim2;
extern TIM_HandleTypeDef htim3;
extern UART_HandleTypeDef huart2;

extern timeWatch_t timeWatchData;

hBtn btnMode;
hBtn btnFunc1;
hBtn btnFunc2;

// 테스트용 변수
int testSec = 0;

void apMain_Init() {
    LCD_Init(&hi2c1);

    Button_Init(&btnMode, GPIOC, GPIO_PIN_10);
    Button_Init(&btnFunc1, GPIOC, GPIO_PIN_11);
    Button_Init(&btnFunc2, GPIOC, GPIO_PIN_12);

    StopWatch_Init();
    TimeWatch_Init();
    StepMotor_Init();
    HAL_TIM_Base_Start_IT(&htim2);
}

void SeoulWatch_DispMode(int state)
{
    // 사용 안 함
}

void apMain() {
    char str[32];

    // 시작 메시지
    LCD_WriteStringXY(0, 0, "MOTOR TEST START");
    HAL_Delay(1000);

    // 초 모터만 테스트 (0~59초 반복)
    while(1) {
        // 버튼 누르면 테스트 시작/리셋
        if(Button_GetState(&btnFunc1) == ACT_RELEASED) {
            testSec = 0;
        }

        // 초 모터 목표 위치 설정
        timeWatchData.sec = testSec;
        timeWatchData.min = 0;
        timeWatchData.hour = 12;

        StepMotor_SyncTime(timeWatchData);

        // LCD에 현재 테스트 초 표시
        sprintf(str, "SEC: %02d         ", testSec);
        LCD_WriteStringXY(0, 0, str);

        // 1초 대기
        HAL_Delay(1000);

        // 다음 초
        testSec++;
        if(testSec >= 60) {
            testSec = 0;
            LCD_WriteStringXY(1, 0, "1 ROUND DONE!   ");
            HAL_Delay(2000);
            LCD_WriteStringXY(1, 0, "                ");
        }
    }
}
*/
