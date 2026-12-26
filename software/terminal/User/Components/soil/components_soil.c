/*
 * components_soil.c
 *
 *  Created on: 2026年12月3日
 *      Author: blues
 */

#include <bsp_dma.h>
#include <components_soil.h>
#include <math.h>

#include "adc.h"


// 拟合截距
#define Y 	392.5
// 拟合斜率
#define K 	-31.85

// 获取OIL土壤湿度
void COMPONENTS_SOIL_GetSoilMoisture(APP_PROTOCOL_SOIL_SoilMoisture_t * pSoilMoisture)
{
	// R16阻值
	float R16 = 10 * 1000;
	// 引脚电压
	float PinV = *BSP_DMA_AdcRaw.pSoil * 3.3 / 0xFFF;
	// 传感器等效电阻
	float SoilR = R16 * PinV / (3.3 - PinV);
	// 土壤湿度
	float SoilMoisture = K * logf(SoilR) + Y;

	// 限制土壤湿度范围
	if(SoilMoisture < 0)
	{
		SoilMoisture = 0;
	}
	if(SoilMoisture > 100)
	{
		SoilMoisture = 100;
	}

	*pSoilMoisture =  SoilMoisture; 	// 更新SOIL土壤湿度
}
