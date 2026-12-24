/*
 * bsp_delay.c
 *
 *  Created on: 2026年12月1日
 *      Author: blues
 */

#include "bsp_delay.h"

// CYCCNT 的 64 位扩展计数，避免 32 位计数器 59.65 s 回绕
static uint64_t CyccntTotal = 0;
static uint32_t CyccntLast  = 0;

// 把 CYCCNT 增量累加到 64 位总拍数（短差值，天然兼容 32 位回绕）
static void BSP_DELAY_RefreshCyccnt(void)
{
	uint32_t Now = DWT->CYCCNT;
	CyccntTotal += (uint32_t)(Now - CyccntLast);
	CyccntLast = Now;
}

void BSP_DELAY_Init(void)
{
	CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;		// 打开跟踪单元 TRCENA
	DWT->CYCCNT = 0;																	// 周期计数器清零
	DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;							// 使能 CYCCNT
}

void BSP_DELAY_Us(uint32_t Us)
{
	uint32_t start = DWT->CYCCNT;
	uint32_t ticks = Us * (HAL_RCC_GetHCLKFreq() / 1000000UL);	// 72MHz → 每 μs 72 拍

	while ((DWT->CYCCNT - start) < ticks)
	{
	}
}

void BSP_DELAY_Ms(uint32_t Ms)
{
	for(uint32_t i = 0; i < Ms; i ++)
	{
		BSP_DELAY_Us(1000);
	}
}

void BSP_DELAY_S(uint32_t S)
{
	for(uint32_t i = 0; i < S; i ++)
	{
		BSP_DELAY_Ms(1000);
	}
}

uint32_t BSP_DELAY_GetUsStamp(void)
{
	BSP_DELAY_RefreshCyccnt();
	return (uint32_t)(CyccntTotal / (HAL_RCC_GetHCLKFreq() / 1000000UL));
}

uint32_t BSP_DELAY_GetSStamp(void)
{
	BSP_DELAY_RefreshCyccnt();
	return (uint32_t)(CyccntTotal / HAL_RCC_GetHCLKFreq());
}

