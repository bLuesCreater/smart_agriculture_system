/*
 * bsp_light_sensor.c
 *
 *  Created on: 2026年12月2日
 *      Author: blues
 */

#include <bsp_dma.h>
#include <bsp_light_sensor.h>
#include "math.h"

#include "adc.h"


// 阻值转光照强度项类型
typedef struct
{
	float R;
	uint16_t LightIntensity;
}
R2LItem_t;

// LIGHT_SENSOR光照强度
volatile uint16_t BSP_LIGHT_SENSOR_LightIntensity = 0;

// 更新LIGHT_SENSOR光照
void BSP_LIGHT_SENSOR_GetLightIntensity(APP_PROTOCOL_LIGHT_SENSOR_LightIntensity_t * pLightIntensity)
{
	// R9电阻阻值
	float R9 = 10 * 1000;
	// 引脚电压
	float PinV = *BSP_DMA_AdcRaw.pLightSensor * 3.3 / (0xFFF);
	// 光敏电阻阻值
	float LS1 = R9 * PinV / (3.3 - PinV);

	*pLightIntensity = (uint16_t)(1.5e7 / powf(LS1, 1.54) + 0.5);
}
