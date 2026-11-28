/*
 * max7219.c
 *
 *  Created on: Nov 23, 2026
 *      Author: Ashot
 */
#include "max7219.h"

extern SPI_HandleTypeDef hspi1;

void MAX7219_Write(uint8_t reg, uint8_t data)
{
	uint8_t bytes[2];
	bytes[0] = reg;
	bytes[1] = data;

	HAL_GPIO_WritePin(CS_GPIO_Port, CS_Pin, GPIO_PIN_RESET);
	HAL_SPI_Transmit(&hspi1, bytes, 2, 10);
	HAL_GPIO_WritePin(CS_GPIO_Port, CS_Pin, GPIO_PIN_SET);
}

void MAX7219_Init(void)
{
	MAX7219_Write(0x09, 0x00); // no digit decoding (we use a matrix)
	MAX7219_Write(0x0A, 0x03); // brightness 0..15
	MAX7219_Write(0x0B, 0x07); // use all 8 rows
	MAX7219_Write(0x0C, 0x01); // wake up
	MAX7219_Write(0x0F, 0x00); // display test off
	MAX7219_Clear();
}

void MAX7219_Clear(void)
{
	uint8_t row;
	for (row = 1; row <= 8; row++)
	{
		MAX7219_Write(row, 0x00);
	}
}

void MAX7219_Show(uint8_t picture[8])
{
	uint8_t row;
	for (row = 0; row < 8; row++)
	{
		MAX7219_Write(row + 1, picture[row]);
	}
}

// Bar heights: 0 = no LEDs ... 8 = all 8 LEDs
static uint8_t barPattern[9] = {0x00, 0x80, 0xC0, 0xE0, 0xF0, 0xF8, 0xFC, 0xFE, 0xFF};

// Two bars: left = LDR 1, right = LDR 2 (level 0..8)
void MAX7219_Meter(uint8_t level1, uint8_t level2)
{
	uint8_t row;

	if (level1 > 8)
	{
		level1 = 8;
	}
	if (level2 > 8)
	{
		level2 = 8;
	}

	for (row = 0; row < 8; row++)
	{
		if (row <= 2)
		{
			MAX7219_Write(row + 1, barPattern[level1]);  // 3 columns for LDR 1
		}
		else if (row >= 5)
		{
			MAX7219_Write(row + 1, barPattern[level2]);  // 3 columns for LDR 2
		}
		else
		{
			MAX7219_Write(row + 1, 0x00);                // gap in the middle
		}
	}
}

// Ripple: squares growing out from the center, then a short pause
static uint8_t rippleFrames[5][8] = {
	{0x00, 0x00, 0x00, 0x18, 0x18, 0x00, 0x00, 0x00},  // small dot
	{0x00, 0x00, 0x3C, 0x24, 0x24, 0x3C, 0x00, 0x00},  // 4x4 square
	{0x00, 0x7E, 0x42, 0x42, 0x42, 0x42, 0x7E, 0x00},  // 6x6 square
	{0xFF, 0x81, 0x81, 0x81, 0x81, 0x81, 0x81, 0xFF},  // 8x8 square (edge)
	{0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}   // empty (pause)
};

// Show one ripple frame (step can be any number, it repeats every 5)
void MAX7219_Ripple(uint8_t step)
{
	MAX7219_Show(rippleFrames[step % 5]);
}
