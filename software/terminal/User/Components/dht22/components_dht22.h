/*
 * components_dht22.h
 *
 *  Created on: 2026年12月1日
 *      Author: blues
 */

#ifndef __COMPONENTS_DHT22_H__
#define __COMPONENTS_DHT22_H__

#include "main.h"

// DHT22返回值类型
typedef enum
{
	COMPONENTS_DHT22_RET_OK,
	COMPONENTS_DHT22_RET_TIMEOUT,
	COMPONENTS_DHT22_RET_BUSY
}
COMPONENTS_DHT22_RET_t;

// DHT22温湿度类型
typedef struct
{
	float Humidity;
	float Temperature;
}
COMPONENTS_DHT22_HumidityTemperature_t;

void COMPONENTS_DHT22_SM(void);

COMPONENTS_DHT22_RET_t COMPONENTS_DHT22_GetHumidityTemperature(COMPONENTS_DHT22_HumidityTemperature_t * pHumidityTemperature);

#endif /* __COMPONENTS_DHT22_H__ */
