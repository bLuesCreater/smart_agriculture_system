/*
 * bsp_debug.c
 *
 *  Created on: 2026年11月30日
 *      Author: blues
 */

#include <string.h>

#include "bsp_debug.h"

#include "usart.h"

// 缓冲区字节段大小
#define BUF_BYTES_SIZE 	1024

// 缓冲区状态类型
typedef enum
{
	BUF_STAT_IDLE,
	BUF_STAT_READY,
	BUF_STAT_BUSY,
	BUF_STAT_PEND
}
BUF_STAT_t;

// 标志类型
typedef struct
{
	BUF_STAT_t TxBufStat;
	BUF_STAT_t RxBufStat;
}
Flag_t;

// 缓冲区类型
typedef struct
{
	uint8_t 	Bytes[BUF_BYTES_SIZE];
	uint16_t 	Size;
}
BUF_t;

// 缓冲区ID类型
typedef enum
{
	BUF_ID_TX = 0,
	BUF_ID_RX,
	BUF_ID_MAX
}
BUF_ID_t;

// 标志
static Flag_t Flag = {
	.TxBufStat = BUF_STAT_IDLE,
	.RxBufStat = BUF_STAT_IDLE
};

// 传输缓冲区
static BUF_t Bufs[BUF_ID_MAX] = {
	[BUF_ID_TX] = {
		.Bytes = {0},
		.Size = 0
	},
	[BUF_ID_RX] = {
		.Bytes = {0},
		.Size = 0
	}
};

// 清空缓冲区
static void ClearBuf(BUF_ID_t id)
{
	memset((void *)Bufs[id].Bytes, 0, BUF_BYTES_SIZE);
	Bufs[id].Size = 0;
}

// DEBUG传输状态机
static void TxSM(void)
{
	switch(Flag.TxBufStat)
	{
	case BUF_STAT_IDLE:
	{
		if(Bufs[BUF_ID_TX].Size > 0)
		{
			Flag.TxBufStat = BUF_STAT_READY;
		}
		return;
	}
	case BUF_STAT_READY:
	{
		HAL_UART_Transmit_IT(&huart1, Bufs[BUF_ID_TX].Bytes, Bufs[BUF_ID_TX].Size);
		Flag.TxBufStat = BUF_STAT_BUSY;
		return;
	}
	case BUF_STAT_BUSY: return;
	case BUF_STAT_PEND:
	{
		ClearBuf(BUF_ID_TX);
		Flag.TxBufStat = BUF_STAT_IDLE;
		return;
	}
	default: return;
	}
}

// DEBUG接收状态机
static void RxSM(void)
{
	switch(Flag.RxBufStat)
	{
	case BUF_STAT_IDLE:
	{
		ClearBuf(BUF_ID_RX);
		HAL_UARTEx_ReceiveToIdle_IT(&huart1, Bufs[BUF_ID_RX].Bytes, BUF_BYTES_SIZE);
		Flag.RxBufStat = BUF_STAT_BUSY;
		return;
	}
	case BUF_STAT_BUSY: return;
	case BUF_STAT_PEND: return;
	default: return;
	}
}

// DEBUG传输完成回调
void BSP_DEBUG_TxCpltCallback(void)
{
	Flag.TxBufStat = BUF_STAT_PEND; 	// 设置待处理态
}

// DEBUG接收到空闲回调
void BSP_DEBUG_RxEventCallback(uint16_t Size)
{
	Bufs[BUF_ID_RX].Size = Size; 			// 获取接收大小
	Flag.RxBufStat = BUF_STAT_PEND; 	// 设置待处理态
}

// DEBUG状态机
void BSP_DEBUG_SM(void)
{
	TxSM();
	RxSM();
}

// DEBUG准备传输
void BSP_DEBUG_ReadyTx(uint8_t * Bytes, uint16_t Size)
{
	memcpy((void *)Bufs[BUF_ID_TX].Bytes, (const void *)Bytes, Size);
	Bufs[BUF_ID_TX].Size = Size;
}

// DEBUG尝试接收
uint16_t BSP_DEBUG_TryRx(uint8_t * Bytes)
{
	if(Flag.RxBufStat != BUF_STAT_PEND)
	{
		return 0;
	}

	uint16_t Size = Bufs[BUF_ID_RX].Size;

	memcpy((void *)Bytes, (const void *)Bufs[BUF_ID_RX].Bytes, Size);
	Flag.RxBufStat = BUF_STAT_IDLE;
	return Size;
}



// printf重定向
int __io_putchar(int ch)
{
	HAL_UART_Transmit(&huart1, (const uint8_t *)&ch, 1, HAL_MAX_DELAY);
	return ch;
}


