/*
 * bsp_delay.h
 *
 *  Created on: 2026Äê12ÔÂ1ÈÕ
 *      Author: blues
 */

#ifndef __BSP_DELAY_H__
#define __BSP_DELAY_H__

#include "main.h"

void BSP_DELAY_Init();

void BSP_DELAY_Us(uint32_t Us);
void BSP_DELAY_Ms(uint32_t Ms);
void BSP_DELAY_S(uint32_t S);

uint32_t BSP_DELAY_GetUsStamp(void);
uint32_t BSP_DELAY_GetSStamp(void);

#endif /* __BSP_DELAY_H__ */
