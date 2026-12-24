/*
 * components_dht22.c
 *
 *  Created on: 2026年12月1日
 *      Author: blues
 */

#include <app_protocol.h>
#include <bsp_delay.h>
#include <components_dht22.h>
#include <string.h>


// 状态类型
typedef enum
{
	STAT_READABLE,
	STAT_FRAME_GAP,
}
STAT_t;

// 超时值
#define TIMEOUT_US 	1000

// 上一帧时间戳
static volatile uint32_t LastT = 0;
// 状态
static volatile STAT_t Stat = STAT_READABLE;

// 超时等待电平
static COMPONENTS_DHT22_RET_t WaitLevel2Timeout(GPIO_PinState PinState)
{
	uint32_t BeginT = 0;
	uint32_t EndT = 0;
	uint32_t TakenT = 0;

	BeginT = BSP_DELAY_GetUsStamp();
	while(HAL_GPIO_ReadPin(DHT22_GPIO_Port, DHT22_Pin) != PinState)
	{
		EndT = BSP_DELAY_GetUsStamp();
		TakenT = EndT - BeginT;
		if(TakenT > TIMEOUT_US)
		{
			return COMPONENTS_DHT22_RET_TIMEOUT;
		}
	}
	return COMPONENTS_DHT22_RET_OK;
}

// 发生起始信号给DHT22模块
static COMPONENTS_DHT22_RET_t SendStartSigal2Dht22(void)
{
	HAL_GPIO_WritePin(DHT22_GPIO_Port, DHT22_Pin, GPIO_PIN_RESET);
	BSP_DELAY_Ms(1);
	HAL_GPIO_WritePin(DHT22_GPIO_Port, DHT22_Pin, GPIO_PIN_SET);

	return COMPONENTS_DHT22_RET_OK;
}

// 等待DHT22确认开始
static COMPONENTS_DHT22_RET_t WaitDht22Reply(void)
{
	return WaitLevel2Timeout(GPIO_PIN_RESET);
}

// 等待DHT22准备发送
static COMPONENTS_DHT22_RET_t WaitDht22ReadySend(void)
{
	return WaitLevel2Timeout(GPIO_PIN_SET);
}

// 等待DHT22准备位
static COMPONENTS_DHT22_RET_t WaitDht22ReadyBit(void)
{
	return WaitLevel2Timeout(GPIO_PIN_RESET);
}

// 等待DHT22发送位
static COMPONENTS_DHT22_RET_t WaitDht22SendBit(void)
{
	return WaitLevel2Timeout(GPIO_PIN_SET);
}

// 读取位
static uint8_t ReadBit(void)
{
	BSP_DELAY_Us(40);
	return HAL_GPIO_ReadPin(DHT22_GPIO_Port, DHT22_Pin) == GPIO_PIN_SET ? 1 : 0;
}

// 读取字节
static COMPONENTS_DHT22_RET_t ReadByte(uint8_t * pByte)
{
	for(int8_t i = (8 - 1); i >= 0; i --)
	{
		if(WaitDht22ReadyBit() == COMPONENTS_DHT22_RET_TIMEOUT)
		{
			return COMPONENTS_DHT22_RET_TIMEOUT;
		}
		if(WaitDht22SendBit() == COMPONENTS_DHT22_RET_TIMEOUT)
		{
			return COMPONENTS_DHT22_RET_TIMEOUT;
		}
		if(ReadBit() == 1)
		{
			*pByte |= (1 << i);
		}
		else
		{
			*pByte &= (~(1 << i));
		}
	}

	return COMPONENTS_DHT22_RET_OK;
}

// 读取帧
static COMPONENTS_DHT22_RET_t ReadFrame(APP_PROTOCOL_Dht22Raw_t * pRaw)
{
	uint8_t RawSize = sizeof(APP_PROTOCOL_Dht22Raw_t);

	for(uint8_t i = 0; i < RawSize; i ++) if(ReadByte((uint8_t *)pRaw + i) == COMPONENTS_DHT22_RET_TIMEOUT)
	{
		return COMPONENTS_DHT22_RET_TIMEOUT;
	}

	return COMPONENTS_DHT22_RET_OK;
}

// 等待DHT22准备结束发送
static COMPONENTS_DHT22_RET_t WaitDht22ReadyEnd(void)
{
	return WaitLevel2Timeout(GPIO_PIN_RESET);
}

// 等待DHT22结束发送
static COMPONENTS_DHT22_RET_t WaitDht22End(void)
{
	return WaitLevel2Timeout(GPIO_PIN_SET);
}

// 准备下一次开始
static void ReadyNextStart(void)
{
	LastT = BSP_DELAY_GetSStamp();
}

static void WaitNextStart(void)
{
	if(BSP_DELAY_GetSStamp() - LastT > 2)
	{
		// 设置可读态
		Stat = STAT_READABLE;
	}
}

// 处理错误
static void DealError(void)
{
	ReadyNextStart();
	// 设置帧间隔态
	Stat = STAT_FRAME_GAP;
}

// DHT22状态机
void COMPONENTS_DHT22_SM(void)
{
	switch(Stat)
	{
	case STAT_READABLE: return;
	case STAT_FRAME_GAP: WaitNextStart(); return;
	}
}

// 获取DHT22温湿度
COMPONENTS_DHT22_RET_t COMPONENTS_DHT22_GetHumidityTemperature(COMPONENTS_DHT22_HumidityTemperature_t * pHumidityTemperature)
{
	// 不可读
	if(Stat != STAT_READABLE) return COMPONENTS_DHT22_RET_BUSY;

	// 数据帧
	APP_PROTOCOL_Dht22Raw_t Raw = {0};
	// 返回值
	COMPONENTS_DHT22_RET_t Ret;

	// 发生起始信号给DHT22模块
	Ret = SendStartSigal2Dht22();
	if(Ret != COMPONENTS_DHT22_RET_OK)
	{
		DealError();
		return Ret;
	}
	// 等待DHT22确认开始
	Ret = WaitDht22Reply();
	if(Ret != COMPONENTS_DHT22_RET_OK)
	{
		DealError();
		return Ret;
	}
	// 等待DHT22准备发送
	Ret = WaitDht22ReadySend();
	if(Ret != COMPONENTS_DHT22_RET_OK)
	{
		DealError();
		return Ret;
	}
	// 读取帧
	Ret = ReadFrame(&Raw);
	if(Ret != COMPONENTS_DHT22_RET_OK)
	{
		DealError();
		return Ret;
	}
	// 等待DHT22准备结束发送
	Ret = WaitDht22ReadyEnd();
	if(Ret != COMPONENTS_DHT22_RET_OK)
	{
		DealError();
		return Ret;
	}
	// 等待DHT22结束发送
	Ret = WaitDht22End();
	if(Ret != COMPONENTS_DHT22_RET_OK)
	{
		DealError();
		return Ret;
	}
	// 准备下一次开始
	ReadyNextStart();

	// 解析数据帧
	APP_PROTOCOL_Dht22Raw2HumidityTemperature(&Raw, pHumidityTemperature);

	// 设置帧间隔态
	Stat = STAT_FRAME_GAP;

	return COMPONENTS_DHT22_RET_OK;
}

