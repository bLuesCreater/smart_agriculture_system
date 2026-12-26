/*
 * bsp_light_sensor.h
 *
 *  Created on: 2026Äê12ÔÂ2ÈÕ
 *      Author: blues
 */

#ifndef __BSP_LIGHT_SENSOR_H__
#define __BSP_LIGHT_SENSOR_H__

#include "main.h"

#include "app_protocol.h"

void BSP_LIGHT_SENSOR_GetLightIntensity(APP_PROTOCOL_LIGHT_SENSOR_LightIntensity_t * pLightIntensity);

#endif /* __BSP_LIGHT_SENSOR_H__ */
