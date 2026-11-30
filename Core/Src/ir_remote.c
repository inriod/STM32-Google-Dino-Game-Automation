/*
 * ir_remote.c
 *
 *  Created on: Nov 30, 2026
 *      Author: Ashot Nahapetyan
 */
#include "ir_remote.h"

extern TIM_HandleTypeDef htim3;

static volatile uint16_t lastEdge = 0;
static volatile uint16_t pulses[32];
static volatile uint8_t pulseCount = 0;
static volatile uint8_t started = 0;
static volatile uint8_t frameReady = 0;

void IR_Init(void)
{
	HAL_TIM_IC_Start_IT(&htim3, TIM_CHANNEL_1);
}

void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim)
{
	uint16_t now;
	uint16_t width;

	if (htim->Instance == TIM3)
	{
		now = HAL_TIM_ReadCapturedValue(htim, TIM_CHANNEL_1);
		width = now - lastEdge;
		lastEdge = now;

		if (width > 13000 && width < 14000)
		{
			started = 1;
			pulseCount = 0;
		}
		else if (started == 1 && frameReady == 0)
		{
			pulses[pulseCount] = width;
			pulseCount++;

			if (pulseCount >= 32)
			{
				frameReady = 1;
				started = 0;
			}
		}
	}
}

uint32_t IR_GetCode(void)
{
	uint32_t code = 0;
	uint8_t i;

	if (frameReady == 0)
	{
		return 0;
	}

	for (i = 0; i < 32; i++)
	{
		if (pulses[i] > 1700)
		{
			code = code | ((uint32_t)1 << i);
		}
	}

	frameReady = 0;
	return code;
}

