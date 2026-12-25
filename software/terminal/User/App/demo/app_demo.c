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
	// 发送缓冲区与大小
	uint8_t TxData[BSP_LORA_PACKET_SIZE_MAX + 1] = {0};
	uint8_t TxSize = 0;
	// 接收缓冲区与大小
	uint8_t RxData[BSP_LORA_PACKET_SIZE_MAX + 1] = {0};
	uint8_t RxSize = 0;
	// 最近一次错误码
	uint8_t Err = 0;
	// 发送计数
	uint8_t TxCnt = 0;
	// 上报节流计数(10mS一次,200次约2秒)
	uint16_t SendTick = 0;
	// 显示节流计数(10mS一次,10次约100mS)
	uint8_t DispTick = 0;
	// LORA返回值与状态
	BSP_LORA_Ret_t Ret = BSP_LORA_RET_NONE;
	BSP_LORA_Stat_t Stat = BSP_LORA_STAT_NONE;

	while(1)
	{
		// 执行LORA状态机
		Ret = BSP_LORA_SM(&Stat);
		// 记住最近一次错误码
		if((Ret != BSP_LORA_RET_OK) && (Ret != BSP_LORA_RET_NONE))
		{
			Err = (uint8_t)Ret;
		}
		// 尝试接收:网关下发的应答只做显示,不回复
		BSP_LORA_TryRx(RxData, &RxSize);

		// 每2秒主动上报一帧
		SendTick ++;
		if(SendTick >= 200)
		{
			// 清节流计数
			SendTick = 0;
			// 组帧:'T' + 个位计数
			TxData[0] = 'T';
			TxData[1] = (uint8_t)('0' + (TxCnt % 10));
			TxSize = 2;
			// 发送:上一帧未发完会返回DIRTY,下个周期再发
			if(BSP_LORA_ReadyTx(TxData, TxSize) == BSP_LORA_RET_OK)
			{
				TxCnt ++;
			}
		}

		// 每100mS刷新一次显示
		DispTick ++;
		if(DispTick >= 10)
		{
			// 清显示节流计数
			DispTick = 0;
			// 第1行:状态机状态
			COMPONENTS_OLED_FomatDrawSentence(0, 0, 16, COMPONENTS_OLED_PIXEL_STAT_ON, COMPONENTS_OLED_COVER_ON, "ST:%02d", (int)Stat);
			// 第2行:最近一次错误码
			COMPONENTS_OLED_FomatDrawSentence(0, 16, 16, COMPONENTS_OLED_PIXEL_STAT_ON, COMPONENTS_OLED_COVER_ON, "ERR:%d", (int)Err);
			// 第3行:已发送帧数
			COMPONENTS_OLED_FomatDrawSentence(0, 32, 16, COMPONENTS_OLED_PIXEL_STAT_ON, COMPONENTS_OLED_COVER_ON, "TX:%d", (int)TxCnt);
			// 第4行:最近收到的应答长度
			COMPONENTS_OLED_FomatDrawSentence(0, 48, 16, COMPONENTS_OLED_PIXEL_STAT_ON, COMPONENTS_OLED_COVER_ON, "RX:%d", (int)RxSize);
		}

		COMPONENTS_OLED_Refresh();
		// 10mS节流,保证状态机响应
		BSP_DELAY_Ms(10);
	}
}
