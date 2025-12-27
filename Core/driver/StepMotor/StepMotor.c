/*
 * StepMotor.c
 *
 *  Created on: Dec 21, 2025
 *      Author: dongyoon.kim
 *  Modified: 전력공급모듈 호환, 느린 속도로 안정적 구동
 */
#include "StepMotor.h"

extern TIM_HandleTypeDef htim4;

stepMotor_t motors[3] = {0}; // 0:Hour, 1:Min, 2:Sec

// Half-step 방식 (8단계) - 가장 부드럽고 안정적
uint16_t stepTable[8] = {
    0x01,  // 0001 - 1번만
    0x03,  // 0011 - 1,2번
    0x02,  // 0010 - 2번만
    0x06,  // 0110 - 2,3번
    0x04,  // 0100 - 3번만
    0x0C,  // 1100 - 3,4번
    0x08,  // 1000 - 4번만
    0x09   // 1001 - 4,1번
};

int stepIndex[3] = {0, 0, 0};  // 각 모터별 스텝 인덱스
int stepDelay[3] = {0, 0, 0};  // 속도 조절용 딜레이 카운터

#define STEP_DELAY 5  // 5번 호출마다 1스텝 (속도 늦춤)

void StepMotor_Init(void) {
    for(int i=0; i<3; i++) {
        motors[i].currentStep = 0;
        motors[i].targetStep = 0;
        stepIndex[i] = 0;
        stepDelay[i] = 0;
    }
    HAL_TIM_Base_Start_IT(&htim4);
}

// 시작 시 현재 시간 위치로 바로 설정 (돌아가지 않고)
void StepMotor_SetInitialPosition(timeWatch_t time) {
    motors[2].currentStep = (time.sec * 4096) / 60;
    motors[2].targetStep = motors[2].currentStep;

    motors[1].currentStep = (time.min * 4096) / 60;
    motors[1].targetStep = motors[1].currentStep;

    motors[0].currentStep = ((time.hour % 12) * 4096) / 12;
    motors[0].targetStep = motors[0].currentStep;
}

void StepMotor_SyncTime(timeWatch_t time) {
    // 4096 steps per revolution (28BYJ-48 half-step)
    motors[2].targetStep = (time.sec * 4096) / 60;
    motors[1].targetStep = (time.min * 4096) / 60;
    motors[0].targetStep = ((time.hour % 12) * 4096) / 12;
}

void Drive_Motor_Pins(int id, uint8_t phase) {
    GPIO_TypeDef* gpios[3][4] = {
        {M1_IN1_GPIO, M1_IN2_GPIO, M1_IN3_GPIO, M1_IN4_GPIO},
        {M2_IN1_GPIO, M2_IN2_GPIO, M2_IN3_GPIO, M2_IN4_GPIO},
        {M3_IN1_GPIO, M3_IN2_GPIO, M3_IN3_GPIO, M3_IN4_GPIO}
    };
    uint16_t pins[3][4] = {
        {M1_IN1_PIN, M1_IN2_PIN, M1_IN3_PIN, M1_IN4_PIN},
        {M2_IN1_PIN, M2_IN2_PIN, M2_IN3_PIN, M2_IN4_PIN},
        {M3_IN1_PIN, M3_IN2_PIN, M3_IN3_PIN, M3_IN4_PIN}
    };
    for(int i=0; i<4; i++) {
        HAL_GPIO_WritePin(gpios[id][i], pins[id][i], (phase & (1<<i)) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    }
}

void StepMotor_Handler(void) {
    for(int i=0; i<3; i++) {
        // 속도 조절: STEP_DELAY 번마다 1스텝
        stepDelay[i]++;
        if(stepDelay[i] < STEP_DELAY) continue;
        stepDelay[i] = 0;

        if(motors[i].currentStep < motors[i].targetStep) {
            // 정방향
            stepIndex[i] = (stepIndex[i] + 1) % 8;
            motors[i].currentStep++;
            Drive_Motor_Pins(i, stepTable[stepIndex[i]]);
        }
        else if(motors[i].currentStep > motors[i].targetStep) {
            // 역방향
            if(motors[i].targetStep == 0) {
                motors[i].currentStep = 0;
            }
            else {
                stepIndex[i] = (stepIndex[i] == 0) ? 7 : stepIndex[i] - 1;
                motors[i].currentStep--;
                Drive_Motor_Pins(i, stepTable[stepIndex[i]]);
            }
        }
    }
}
