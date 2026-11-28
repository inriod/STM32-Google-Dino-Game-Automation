/*
 * display.c
 *
 *  Created on: Nov 29, 2026
 *      Author: Ashot Nahapetyan
 */

#include <stdio.h>
#include "display.h"
#include "ssd1306.h"
#include "ssd1306_fonts.h"

void Display_Update(uint8_t mode, uint8_t gameRunning, uint16_t jumps, uint16_t ducks)
{
	char text[20];

	ssd1306_Fill(Black);

	// idle screen
	if (mode == 0 && gameRunning == 0)
	{
		ssd1306_SetCursor(20, 10);
		ssd1306_WriteString("AUTO-REX", Font_11x18, White);
		ssd1306_SetCursor(25, 36);
		ssd1306_WriteString("Press START", Font_7x10, White);
		ssd1306_SetCursor(29, 50);
		ssd1306_WriteString("KEY = mode", Font_7x10, White);
		ssd1306_UpdateScreen();
		return;
	}

	// mode status bar
	ssd1306_FillRectangle(0, 0, 127, 13, White);
	ssd1306_SetCursor(3,2);
	if (mode == 0)
	{
		ssd1306_WriteString("AUTO", Font_7x10, Black);
	}
	else
	{
		ssd1306_WriteString("BLUETOOTH", Font_7x10, Black);
	}

	// Labels
	ssd1306_SetCursor(4,18);
	ssd1306_WriteString("JUMP", Font_7x10, White);
	ssd1306_SetCursor(68,18);
	ssd1306_WriteString("DUCK", Font_7x10, White);

	// Line between the columns
	ssd1306_Line(63, 18, 63, 63, White);

	// Big counters
	sprintf(text, "%d", jumps);
	ssd1306_SetCursor(4, 34);
	ssd1306_WriteString(text, Font_16x26, White);

	sprintf(text, "%d", ducks);
	ssd1306_SetCursor(68, 34);
	ssd1306_WriteString(text, Font_16x26, White);

	ssd1306_UpdateScreen();
}


