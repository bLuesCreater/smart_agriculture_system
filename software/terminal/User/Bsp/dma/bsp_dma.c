/*
 * bsp_dma.c
 *
 *  Created on: 2026年12月3日
 *      Author: blues
 */

#include <bsp_dma.h>
#include "adc.h"
#include "usart.h"


// ADC原始数据
static volatile uint16_t AdcRaw[2] = {0};

// DMA搬运ADC的原始数据
const BSP_DMA_AdcRaw_t BSP_DMA_AdcRaw = {
		.pLightSensor = AdcRaw + 0,
		.pSoil = AdcRaw + 1
};

// DMA初始化LIGHT_SENSOR和SOIL
void BSP_DMA_InitLightSensorSoil(void)
{
	HAL_ADCEx_Calibration_Start(&hadc1);
	HAL_ADC_Start_DMA(&hadc1, (uint32_t *)AdcRaw, 2);
}
