/*
 * bluetooth.c
 *
 *  Created on: Nov 29, 2026
 *      Author: Ashot Nahapetyan
 */

#include "bluetooth.h"

extern UART_HandleTypeDef huart1;

static uint8_t rxByte = 0;
static volatile uint8_t command = 0;
static volatile uint8_t command_flag = 0;

void Bluetooth_Init(void)
{
	HAL_UART_Receive_IT(&huart1, &rxByte, 1);
}

uint8_t Bluetooth_GetCommand(void)
{
	uint8_t newCommand = 0;

	if (command_flag == 1)
	{
		newCommand = command;
		command_flag = 0;
	}

	return newCommand;
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef * huart)
{
	if (huart->Instance == USART1)
	{
		command = rxByte;
		command_flag = 1;
		HAL_UART_Receive_IT(&huart1, &rxByte, 1);
	}
}

void HAL_UART_ErrorCallback(UART_HandleTypeDef * huart)
{
	if (huart->Instance == USART1)
	{
		HAL_UART_Receive_IT(&huart1, &rxByte, 1);
	}
}
