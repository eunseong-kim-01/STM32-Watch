/*
 * StepMotor.h
 *
 *  Created on: Dec 21, 2025
 *      Author: dongyoon.kim
 *  Modified: 초기 위치 설정 함수 추가
 */
#ifndef DRIVER_STEPMOTOR_STEPMOTOR_H_
#define DRIVER_STEPMOTOR_STEPMOTOR_H_

#include "main.h"
#include "../ap/TimeWatch/TimeWatch.h"

// Motor 1 (Hour): IN1:PB4, IN2:PB5, IN3:PB3, IN4:PA10
#define M1_IN1_GPIO GPIOB
#define M1_IN1_PIN  GPIO_PIN_4
#define M1_IN2_GPIO GPIOB
#define M1_IN2_PIN  GPIO_PIN_5
#define M1_IN3_GPIO GPIOB
#define M1_IN3_PIN  GPIO_PIN_3
#define M1_IN4_GPIO GPIOA
#define M1_IN4_PIN  GPIO_PIN_10

// Motor 2 (Min): IN1:PC7, IN2:PA9, IN3:PA8, IN4:PB10
#define M2_IN1_GPIO GPIOC
#define M2_IN1_PIN  GPIO_PIN_7
#define M2_IN2_GPIO GPIOA
#define M2_IN2_PIN  GPIO_PIN_9
#define M2_IN3_GPIO GPIOA
#define M2_IN3_PIN  GPIO_PIN_8
#define M2_IN4_GPIO GPIOB
#define M2_IN4_PIN  GPIO_PIN_10

// Motor 3 (Sec): IN1:PB2, IN2:PB1, IN3:PB15, IN4:PB14
#define M3_IN1_GPIO GPIOB
#define M3_IN1_PIN  GPIO_PIN_2
#define M3_IN2_GPIO GPIOB
#define M3_IN2_PIN  GPIO_PIN_1
#define M3_IN3_GPIO GPIOB
#define M3_IN3_PIN  GPIO_PIN_15
#define M3_IN4_GPIO GPIOB
#define M3_IN4_PIN  GPIO_PIN_14

typedef struct {
    int currentStep;
    int targetStep;
    int stepIndex;
} stepMotor_t;

void StepMotor_Init(void);
void StepMotor_Handler(void);
void StepMotor_SyncTime(timeWatch_t time);
void StepMotor_SetInitialPosition(timeWatch_t time);  // 초기 위치 설정

#endif
