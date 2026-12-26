/*
 * common_protocol.c
 *
 *  Created on: 2026年12月4日
 *      Author: blues
 */

#include <app_protocol.h>

// 原始数据转CO2浓度
uint16_t APP_PROTOCOL_Jw01Co2Raw2CO2Concentration(APP_PROTOCOL_Jw01Co2Raw_t * pRaw)
{
	// 校验和
	uint8_t CheckSum = (uint8_t)(pRaw->ModelAddress
									 + pRaw->CO2ConcentrationHighByte
									 + pRaw->CO2ConcentrationLowByte
									 + pRaw->FullScaleHighByte
									 + pRaw->FullScaleLowByte);

	// 模块地址错误或校验失败
	if(pRaw->ModelAddress != 0x2C || CheckSum != pRaw->CheckSum) return 0;

	// 返回CO2浓度
	return ((pRaw->CO2ConcentrationHighByte << 8) | pRaw->CO2ConcentrationLowByte);
}

// 原始数据转温湿度
void APP_PROTOCOL_Dht22Raw2HumidityTemperature(
	APP_PROTOCOL_Dht22Raw_t * pRaw,
	APP_PROTOCOL_DHT22_HumidityTemperature_t * HumidityTemperature
)
{
	// 校验和
	uint8_t Checksum = (uint8_t)(pRaw->HumidityHighByte
									 + pRaw->HumidityLowByte
									 + pRaw->TemperatureHighByte
									 + pRaw->TemperatureLowByte);

	// 校验不通过
	if(pRaw->Checksum != Checksum)
	{
		return;
	}

	// 温度符号位
	uint8_t TemperatureSignBit = pRaw->TemperatureHighByte >> 7;
	// 温度数据位
	uint16_t TemperatureSignBits = (((pRaw->TemperatureHighByte & (~(1 << 7))) << 8) | pRaw->TemperatureLowByte);
	// 获取温湿度
	HumidityTemperature->Temperature = (float)(TemperatureSignBits * (TemperatureSignBit == 0 ? +1 : -1) / 10.0);
	HumidityTemperature->Humidity = (float)(((pRaw->HumidityHighByte << 8) | pRaw->HumidityLowByte) / 10.0);
}

// GBK原始数据转字值
uint8_t APP_PROTOCOL_GbkRaw2Word(const uint8_t * pRaw, uint16_t * pWord)
{
	// 半角: En
	if(*pRaw < 0x80)
	{
		*pWord = *pRaw;
		return 1;
	}
	// 全角: Zn
	else
	{
		*pWord = (((uint16_t)pRaw[0] << 8) | pRaw[1]);
		return 2;
	}
}
