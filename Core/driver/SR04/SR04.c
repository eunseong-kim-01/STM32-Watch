/*
 * SR04.c
 *
 *  Created on: Dec 19, 2025
 *      Author: kccistc
 */
#include "SR04.h"

SR04_t sr04Data;

uint32_t SR04_GetDistance()
{
	return sr04Data.distance;
}

uint32_t SR04_GetState()
{
	uint32_t flag = sr04Data.cmpltFlag;
	sr04Data.cmpltFlag = SR04_CLEAR;

	return flag;
}

void SR04_ConvertDistance(uint16_t microSec)
{
	sr04Data.distance = (uint32_t)(microSec * 0.017);
	sr04Data.cmpltFlag = SR04_SET;
}

void SR04_Trigger()
{
	HAL_GPIO_WritePin(SR04_GPIO, SR04_PIN, GPIO_PIN_SET);
	HAL_Delay(1);
	HAL_GPIO_WritePin(SR04_GPIO, SR04_PIN, GPIO_PIN_RESET);
}




