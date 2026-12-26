/*
 * app_demo.c
 *
 *  Created on: 2026年12月21日
 *      Author: blues
 */

#include "app_protocol.h"

#include "components_oled.h"

#include "bsp_delay.h"
#include "bsp_debug.h"
#include "bsp_lora.h"

#include <string.h>
#include <stdio.h>

// DEBUG传输接收测试
void APP_DEMO_BSP_DEBUG_TxRxDemo(void)
{
	uint8_t TxMsg[64] = {0};
	uint16_t TxMsgSz = strlen((const char *)TxMsg);
	uint8_t RxBuf[64] = {0};
	uint16_t RxMsgSz = 0;

	while(1)
	{
		BSP_DEBUG_SM();
		RxMsgSz = BSP_DEBUG_TryRx(RxBuf);
		if(RxMsgSz != 0)
		{
			memcpy((void *)TxMsg, (const void *)RxBuf, RxMsgSz);
			TxMsgSz = RxMsgSz;
			BSP_DEBUG_ReadyTx(TxMsg, TxMsgSz);
		}
	}
}

// LORA网关接收测试
void APP_DEMO_BSP_LORA_GatewayDemo(void)
{
	uint8_t RxData[BSP_LORA_PACKET_SIZE_MAX + 1] = {0};
	uint8_t RxSize = 0;
	uint8_t RxCnt = 0;
	BSP_LORA_Stat_t Stat = BSP_LORA_STAT_NONE;

	while(1)
	{
		// 1.状态机节拍:接收窗口的开启/关闭都由它推进
		BSP_LORA_SM(&Stat);

		// 2.取数据:只有真的取到才返回OK,RxSize才会变
		if(BSP_LORA_TryRx(RxData, &RxSize) == BSP_LORA_RET_OK)
		{
			RxCnt ++;
		}

		// 4.串口显示
		printf("STAT:%02d\r\n", (int)Stat);
		printf("RXCT:%d\r\n", (int)RxCnt);
		printf("RXSZ:%d\r\n", (int)RxSize);
		printf("RXDA:");
		for(uint8_t i = 0; i < RxSize; i ++)
		{
			printf("0x%X ", RxData[i]);
		}
		printf("\r\n");

		BSP_DELAY_Ms(10);
	}
}

// LORA网关接收环境数据测试
void APP_DEMO_BSP_LORA_GatewayRxEnvironmentalDataDemo(void)
{
	APP_PROTOCOL_EnvironmentalData_t EnvironmentalData = {0};
	uint8_t RxSize = 0;
	uint8_t RxCnt = 0;
	BSP_LORA_Stat_t Stat = BSP_LORA_STAT_NONE;

	while(1)
	{
		// 1.状态机节拍:接收窗口的开启/关闭都由它推进
		BSP_LORA_SM(&Stat);

		// 2.取数据:只有真的取到才返回OK,RxSize才会变
		if(BSP_LORA_TryRx((uint8_t *)&EnvironmentalData, &RxSize) == BSP_LORA_RET_OK)
		{
			RxCnt ++;
			// 4.串口显示
			printf("RXCNT: %d\r\n", RxCnt);
			printf("RXSZ: %d byte\r\n", RxSize);
			printf("TEMP: %.2f ^C\r\n", EnvironmentalData.HumidityTemperature.Temperature);
			printf("HUMI: %.2f %\r\n", EnvironmentalData.HumidityTemperature.Humidity);
			printf("CO2: %d ppm\r\n", EnvironmentalData.CO2Concentration);
			printf("LIGHT: %d %\r\n", EnvironmentalData.LightIntensity);
			printf("SOIL:%.2f %\r\n", EnvironmentalData.SoilMoisture);
			printf("\r\n");
		}

		BSP_DELAY_Ms(10);
	}
}
