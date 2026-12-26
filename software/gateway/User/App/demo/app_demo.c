/*
 * app_demo.c
 *
 *  Created on: 2026年12月21日
 *      Author: blues
 */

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
		printf("RXDA:%s\r\n", RxData);

		BSP_DELAY_Ms(10);
	}
}
