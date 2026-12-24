/*
 * components_jw01_co2.c
 *
 *  Created on: 2026年11月30日
 *      Author: blues
 */

#include <app_protocol.h>
#include <bsp_delay.h>
#include <bsp_dma.h>
#include <components_jw01_co2.h>
#include <string.h>
#include <stdio.h>

#include "usart.h"


#define RAW_SIZE 			((uint8_t)sizeof(APP_PROTOCOL_Jw01Co2Raw_t))
#define RX_BUF_SIZE  	(3 * RAW_SIZE)

// 状态类型
typedef enum
{
	STAT_IDLE,
	STAT_PREHEAT,
	STAT_BUSY,
}
STAT_t;

// 预热用时
static volatile uint32_t PreheatTakenT = 0;

// 状态
static volatile STAT_t COMPONENTS_JW01_CO2_Stat = STAT_IDLE;
// 接收缓冲区
static volatile uint8_t RxBuf[RX_BUF_SIZE] = {0};
// 上一个时间戳
static volatile uint32_t LastT = 0;

// JW01_CO2接收事件回调
void COMPONENTS_JW01_CO2_RxEventCallback(uint16_t Size)
{
	HAL_UARTEx_ReceiveToIdle_IT(&huart2, (uint8_t *)&RxBuf, RX_BUF_SIZE); 	// 重启空闲中断接收
}

// 启用
static void Start(void)
{
	LastT = BSP_DELAY_GetSStamp(); 																						// 获取本次时间戳
	HAL_UARTEx_ReceiveToIdle_IT(&huart2, (uint8_t *)&RxBuf, RX_BUF_SIZE); 	// 开始空闲中断接收

	COMPONENTS_JW01_CO2_Stat = STAT_PREHEAT; 	// 设置预热态
}

// 预热
static void Preheat(void)
{
	PreheatTakenT += (BSP_DELAY_GetSStamp() - LastT); 	// 更新预热用时
	LastT = BSP_DELAY_GetSStamp(); 																					// 记录本次时间戳
	// 预热未完成
	if(PreheatTakenT <= 60)
	{
		return;
	}
	// 预热完成
	COMPONENTS_JW01_CO2_Stat = STAT_BUSY; 				// 设置忙碌态
}

// 状态机
void COMPONENTS_JW01_CO2_SM(void)
{
	switch(COMPONENTS_JW01_CO2_Stat)
	{
	case STAT_IDLE: Start(); return;
	case STAT_PREHEAT: Preheat(); return;
	case STAT_BUSY: return;
	default: return;
	}
}

// 获取CO2浓度
COMPONENTS_JW01_CO2_RET_t COMPONENTS_JW01_CO2_GetCO2Concentration(COMPONENTS_JW01_CO2_CO2Concentration_t * pCO2Concentration)
{
	// 未完成预热
	if(COMPONENTS_JW01_CO2_Stat != STAT_BUSY)
	{
		return COMPONENTS_JW01_CO2_RET_UNREADY;
	}

	// 当前缓冲区内容
	uint8_t NowRxBuf[RX_BUF_SIZE] = {0};
	// 数据帧指针
	APP_PROTOCOL_Jw01Co2Raw_t * pRaw = NULL;

	// 找数据帧
	memcpy((void *)NowRxBuf, (const void *)RxBuf, RX_BUF_SIZE);
	// 找到数据帧
	for(uint8_t i = 0; (i + RAW_SIZE) < RX_BUF_SIZE; i ++) if(NowRxBuf[i] == 0x2C)
	{
		pRaw = (APP_PROTOCOL_Jw01Co2Raw_t *)(NowRxBuf + i);
		*pCO2Concentration = APP_PROTOCOL_Jw01Co2Raw2CO2Concentration(pRaw);

		return COMPONENTS_JW01_CO2_RET_OK;
	}

	// 找不到数据帧
	return COMPONENTS_JW01_CO2_RET_NO_RAW;
}
