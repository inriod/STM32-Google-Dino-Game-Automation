/*
 * servo.c
 *
 *  Created on: Nov 28, 2026
 *      Author: Ashot Nahapetyan
 */
#include "servo.h"
#include "max7219.h"

extern TIM_HandleTypeDef htim4;

// Jump Servo PB8
static uint16_t jumpRest = 1500;
static uint16_t jumpPress = 1800;
static uint8_t  jumpPressed = 0;
static uint32_t  jumpTime = 0;

// Duck Servo PB9
static uint16_t duckRest = 1500;
static uint16_t duckPress = 1800;
static uint8_t  duckPressed = 0;
static uint32_t duckTime = 0;
static uint16_t duckHold = 300;

// LED matrix patterns (SPI)
static uint8_t arrowUp[8] = {0x08, 0x0C, 0x0E, 0xFF, 0xFF, 0x0E, 0x0C, 0x08};
static uint8_t arrowDown[8] = {0x10, 0x30, 0x70, 0xFF, 0xFF, 0x70, 0x30, 0x10};

void Servo_Init(void)
{
	HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_3); // Start PWM on CCR3 for jump servo
	HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_4); // Start PWM on CCR4 for duck servo
	TIM4->CCR3 = jumpRest;
	TIM4->CCR4 = duckRest;
}

void Servo_Jump(void)
{
	TIM4->CCR3 = jumpPress;
	jumpPressed = 1;
	jumpTime = HAL_GetTick();
	MAX7219_Show(arrowUp);
}

void Servo_Duck(uint16_t holdTime)
{
	TIM4->CCR4 = duckPress;
	duckPressed = 1;
	duckTime = HAL_GetTick();
	duckHold = holdTime;
	MAX7219_Show(arrowDown);
}

void Servo_Update(void)
{
	// Release jump after 200 ms
	if (jumpPressed == 1 && HAL_GetTick() - jumpTime > 200)
	{
		TIM4->CCR3 = jumpRest;
		jumpPressed = 0;
		MAX7219_Clear();
	}

	// Releases jump after duckHold ms
	if (duckPressed == 1 && HAL_GetTick() - duckTime > duckHold)
	{
		TIM4->CCR4 = duckRest;
		duckPressed = 0;
		MAX7219_Clear();
	}
}

uint8_t Servo_IsPressed(void)
{
	if (jumpPressed == 1 || duckPressed == 1)
	{
		return 1;
	}
	return 0;
}
