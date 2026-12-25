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

// LORA网关接收测试
void APP_DEMO_BSP_LORA_GatewayDemo(void)
{
	// 接收缓冲区与大小
	uint8_t RxData[BSP_LORA_PACKET_SIZE_MAX + 1] = {0};
	uint8_t RxSize = 0;
	// 最近一次错误码
	uint8_t Err = 0;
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
		// 尝试接收:成功时RxSize才更新,失败保持上次值
		BSP_LORA_TryRx(RxData, &RxSize);

		// 第1行:状态机状态
		COMPONENTS_OLED_FomatDrawSentence(0, 0, 16, COMPONENTS_OLED_PIXEL_STAT_ON, COMPONENTS_OLED_COVER_ON, "ST:%02d", (int)Stat);
		// 第2行:最近一次错误码
		COMPONENTS_OLED_FomatDrawSentence(0, 16, 16, COMPONENTS_OLED_PIXEL_STAT_ON, COMPONENTS_OLED_COVER_ON, "ERR:%d", (int)Err);
		// 第3行:最近一次接收长度
		COMPONENTS_OLED_FomatDrawSentence(0, 32, 16, COMPONENTS_OLED_PIXEL_STAT_ON, COMPONENTS_OLED_COVER_ON, "LEN:%d", (int)RxSize);
		// 第4行:载荷首字节
		COMPONENTS_OLED_FomatDrawSentence(0, 48, 16, COMPONENTS_OLED_PIXEL_STAT_ON, COMPONENTS_OLED_COVER_ON, "D:%02X", RxData[0]);

		COMPONENTS_OLED_Refresh();
		// 100mS刷新一次,兼顾观察和状态机响应
		BSP_DELAY_Ms(100);
	}
}
