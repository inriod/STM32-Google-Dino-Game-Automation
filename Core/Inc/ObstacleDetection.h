/*
 * ObstacleDetection.h
 *
 *  Created on: Nov 28, 2026
 *      Author: Ashot Nahapetyan
 */

#ifndef INC_OBSTACLEDETECTION_H_
#define INC_OBSTACLEDETECTION_H_

#include "main.h"

// Detecct_Update() statuses
#define DETECT_NOTHING 0
#define DETECT_CACTUS  1
#define DETECT_BIRD    2
#define DETECT_IDLE    3

void Detect_Calibrate(void);
uint8_t Detect_Update(void);

#endif /* INC_OBSTACLEDETECTION_H_ */
