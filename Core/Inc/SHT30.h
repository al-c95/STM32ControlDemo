/*
 * SHT30.h
 *
 *  Created on: Sep 28, 2025
 *      Author: alexc
 */

#ifndef INC_SHT30_H_
#define INC_SHT30_H_

#include "main.h"

typedef struct
{
	float temperature;
	int humidity;
} SHT30SensorReading;

SHT30SensorReading SHT30_Read(void);

#endif /* INC_SHT30_H_ */
