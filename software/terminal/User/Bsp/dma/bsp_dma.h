/*
 * bsp_dma.h
 *
 *  Created on: 2026年12月3日
 *      Author: blues
 */

#ifndef __BSP_DMA_H__
#define __BSP_DMA_H__

#include "main.h"

// DMA搬运ADC的原始数据类型
typedef struct
{
	volatile uint16_t * pLightSensor;
	volatile uint16_t * pSoil;
}
BSP_DMA_AdcRaw_t;

extern const BSP_DMA_AdcRaw_t BSP_DMA_AdcRaw;

void BSP_DMA_InitLightSensorSoil(void);


#endif /* __BSP_DMA_H__ */
