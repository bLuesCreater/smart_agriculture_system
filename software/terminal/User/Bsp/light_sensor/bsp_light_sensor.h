/*
 * bsp_light_sensor.h
 *
 *  Created on: 2026年12月2日
 *      Author: blues
 */

#ifndef __BSP_LIGHT_SENSOR_H__
#define __BSP_LIGHT_SENSOR_H__

#include "main.h"

// 光照强度类型
typedef
uint16_t
BSP_LIGHT_SENSOR_LightIntensity_t;

void BSP_LIGHT_SENSOR_GetLightIntensity(BSP_LIGHT_SENSOR_LightIntensity_t * pLightIntensity);

#endif /* __BSP_LIGHT_SENSOR_H__ */
