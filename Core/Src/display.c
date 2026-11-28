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

	if (mode == 0)
	{
		if (gameRunning == 1)
		{
			sprintf(text, "AUTO MODE");
		}
		else
		{
			sprintf(text, "PRESS START");
		}
	}
	else
	{
		sprintf(text, " BLUETOOTH");
	}
	ssd1306_SetCursor(0,0);
	ssd1306_WriteString(text, Font_11x18, White);

	sprintf(text, "Jumps: %d", jumps);
	ssd1306_SetCursor(0, 22);
	ssd1306_WriteString(text, Font_11x18, White);

	sprintf(text, "Ducks: %d", ducks);
	ssd1306_SetCursor(0, 44);
	ssd1306_WriteString(text, Font_11x18, White);

	ssd1306_UpdateScreen();
}


