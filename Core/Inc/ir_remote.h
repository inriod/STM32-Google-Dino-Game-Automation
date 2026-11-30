/*
 * ir_remote.h
 *
 *  Created on: Nov 30, 2026
 *      Author: Ashot Nahapetyan
 */
#define IR_KEY_START  0xBF40FF00
#define IR_KEY_MODE   0xB847FF00
#define IR_KEY_UP     0xF609FF00
#define IR_KEY_DOWN   0xF807FF00

#ifndef INC_IR_REMOTE_H_
#define INC_IR_REMOTE_H_

#include "main.h"

void IR_Init(void);
uint32_t IR_GetCode(void);

#endif /* INC_IR_REMOTE_H_ */
