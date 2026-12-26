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

// LORA终端发送测试
void APP_DEMO_BSP_LORA_TerminalDemo(void)
{
	uint8_t TxData[BSP_LORA_PACKET_SIZE_MAX + 1] = {0};
	uint8_t TxSize = 0;
	uint8_t TxCnt = 0;
	uint8_t RxData[BSP_LORA_PACKET_SIZE_MAX + 1] = {0};
	uint8_t RxSize = 0;
	uint16_t Tick = 0;
	BSP_LORA_Stat_t Stat = BSP_LORA_STAT_NONE;

	while(1)
	{
		// 1.状态机节拍:必须每轮都调,漏调就永远停在当前状态
		BSP_LORA_SM(&Stat);

		// 2.取走对端应答:不取走会被下一帧覆盖
		BSP_LORA_TryRx(RxData, &RxSize);

		// 3.每200轮(10mS*200)提交一帧
		Tick ++;
		if(Tick >= 200)
		{
			Tick = 0;
			sprintf((char *)TxData, (const char *)"Terminal LoRa %d", TxCnt);
			TxSize = strlen((const char *)TxData) + 1;
			// 返回OK才说明真的排上了,上一帧没发完会返回BUF_TX_DIRTY
			if(BSP_LORA_ReadyTx(TxData, TxSize) == BSP_LORA_RET_OK)
			{
				TxCnt ++;
			}
		}

		// 4.串口显示
		printf("STAT:%02d\r\n", (int)Stat);
		printf("TXCT:%d\r\n", (int)TxCnt);
		printf("TXSZ:%d\r\n", (int)TxSize);
		printf("TXDA:%s\r\n", TxData);

		BSP_DELAY_Ms(10);
	}
}
