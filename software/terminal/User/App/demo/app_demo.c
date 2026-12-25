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

// LORA传输接收测试
void APP_DEMO_BSP_LORA_Demo(void)
{
	// 传输数据和大小
	uint8_t TxData[64] = {0};
	uint8_t TxSize = 0;
	// 接收数据和大小
	uint8_t RxData[64] = {0};
	uint8_t RxSize = 0;
	// LORA返回值
	BSP_LORA_Ret_t Ret = BSP_LORA_RET_NONE;
	// LORA状态
	BSP_LORA_Stat_t Stat = BSP_LORA_STAT_NONE;
	// 上次心跳时间戳
	uint32_t LastHeartbeatUs = 0;
	// 心跳计数
	uint8_t HeartbeatCnt = 0;

	while(1)
	{
		// 执行LORA状态机
		Ret = BSP_LORA_SM(&Stat);
		// 初始化失败
		if(Stat == BSP_LORA_STAT_INIT && Ret != BSP_LORA_RET_OK)
		{
			// 延时暂停DEBUG
			BSP_DELAY_Ms(100);
		}
		// 尝试接收数据
		Ret = BSP_LORA_TryRx(RxData, &RxSize);
		// 如果尝试接收成功
		if(Ret == BSP_LORA_RET_OK)
		{
			// 拷贝接收数据到传输数据
			memcpy((void *)TxData, (const void *)RxData, RxSize);
			// 更新传输大小
			TxSize = RxSize;
			// 回发给对端
			Ret = BSP_LORA_ReadyTx(TxData, TxSize);
		}
		// 如果心跳完成周期一次
		if((BSP_DELAY_GetUsStamp() - LastHeartbeatUs) > (2 * 1000 * 1000UL))
		{
			// 更新上次心跳时间戳
			LastHeartbeatUs = BSP_DELAY_GetUsStamp();
			// 组一帧心跳数据
			TxData[0] = 'L';
			TxData[1] = 'o';
			TxData[2] = 'R';
			TxData[3] = 'a';
			TxData[4] = (HeartbeatCnt ++);
			// 更新传输大小
			TxSize = 5;
			// 发送心跳
			Ret = BSP_LORA_ReadyTx(TxData, TxSize);
		}
	}
}
