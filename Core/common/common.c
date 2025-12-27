/*
 * common.c
 *
 *  Created on: Dec 18, 2025
 *      Author: kccistc
 */
#include "common.h"

extern TIM_HandleTypeDef htim3;

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	if (htim->Instance == TIM2){ // 1ms call
		// TIM2에 대한 코드
		TimeWatch_ISR();
		StopWatch_ISR();
		FND_ISR();
	}
	else if (htim->Instance == TIM3){ // 0.1s call
		// TIM3에 대한 코드
	}
	else if (htim->Instance == TIM4) { // 모터 제어용 타이머
        StepMotor_Handler();
    }
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
	if(GPIO_Pin == GPIO_PIN_6){
		if(HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_6) == 1){
			__HAL_TIM_SET_COUNTER(&htim3, 0);
			HAL_TIM_Base_Start(&htim3);
		}
		else {
			HAL_TIM_Base_Stop(&htim3);
			uint16_t counter = __HAL_TIM_GET_COUNTER(&htim3);
			SR04_ConvertDistance(counter);
		}
	}
}
