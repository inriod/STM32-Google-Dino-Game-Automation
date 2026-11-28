/*
 * servo.h
 *
 *  Created on: Nov 28, 2026
 *      Author: Ashot Nahapetyan
 */

#ifndef INC_SERVO_H_
#define INC_SERVO_H_

#include "main.h"

void Servo_Init(void);
void Servo_Jump(void);
void Servo_Duck(uint16_t holdTime);
void Servo_Update(void);
uint8_t Servo_IsPressed(void);

#endif /* INC_SERVO_H_ */
