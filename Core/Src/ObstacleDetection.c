/*
 * ObstacleDetection.c
 *
 *  Created on: Nov 28, 2026
 *      Author: Ashot Nahapetyan
 */
#include "ObstacleDetection.h"

extern uint16_t adcValues[2]; // LDR1 and LDR2 readings

// Obstacle detection for LDR1
static uint16_t threshold_A = 1950;
static uint8_t cactusDetected = 0;
static uint16_t background_A = 0;

// Bird detection for LDR2
static uint16_t threshold_B = 0;
static uint8_t birdDetected = 0;
static uint16_t background_B = 0;

// Idle state detection
static uint32_t lastDarkTime = 0;
static uint16_t gameOverTime = 5000;

void Detect_Calibrate(void)
{
	background_A = adcValues[0];
	if (background_A > 300)
	{
		threshold_A = background_A - 250;
	}
	else
	{
		threshold_A = 50;
	}
	cactusDetected = 0;

	background_B = adcValues[1];
	if (background_B > 300)
	{
		threshold_B = background_B - 250;
	}
	else
	{
		threshold_B = 50;
	}
	birdDetected = 0;

	lastDarkTime = HAL_GetTick();
}

uint8_t Detect_Update(void)
{
	uint8_t status = DETECT_NOTHING;

	// something dark on any of the LDRs means the game is still running
	if (adcValues[0] < threshold_A || adcValues[1] < threshold_B)
	{
		lastDarkTime = HAL_GetTick();
	}

	// both LDRs bright for too long means the game is idle
	if (HAL_GetTick() - lastDarkTime > gameOverTime)
	{
		return DETECT_IDLE;
	}

	// cactus arrives
	if (adcValues[0] < threshold_A && cactusDetected == 0)
	{
		cactusDetected = 1;
		status = DETECT_CACTUS;
	}

	// cactus has passed
	if (adcValues[0] > threshold_A + 100)
	{
		cactusDetected = 0;
	}

	// bird at head height, LDR 2 dark, but LDR1 still bright
	if (adcValues[1] < threshold_B && birdDetected == 0)
	{
		birdDetected = 1;

		if (adcValues[0] > threshold_A) // LDR1 bright means not a cactus
		{
			status = DETECT_BIRD;
		}
	}

	// bird has passed LDR 2
	if (adcValues[1] > threshold_B + 100)
	{
		birdDetected = 0;
	}

	return status;
}





