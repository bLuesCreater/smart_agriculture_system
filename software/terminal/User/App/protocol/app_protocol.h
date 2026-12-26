/*
 * common_protocol.h
 *
 *  Created on: 2026年12月4日
 *      Author: blues
 */

#ifndef __APP_PROTOCOL_H__
#define __APP_PROTOCOL_H__

#include <main.h>

#include "components_dht22.h"
#include "components_jw01_co2.h"
#include "components_soil.h"

#include "bsp_light_sensor.h"

// JW01-CO2数据帧类型
typedef struct
{
	uint8_t 	ModelAddress; 							///< 模块地址
	uint8_t 	CO2ConcentrationHighByte; 	///< CO2浓度高字节
	uint8_t 	CO2ConcentrationLowByte;		///< CO2浓度低字节
	uint8_t 	FullScaleHighByte; 					///< 满量程高字节
	uint8_t 	FullScaleLowByte;						///< 满量程低字节
	uint8_t 	CheckSum; 									///< 校验和
}
APP_PROTOCOL_Jw01Co2Raw_t;

// DHT22数据帧类型
typedef struct
{
	uint8_t HumidityHighByte;
	uint8_t HumidityLowByte;
	uint8_t TemperatureHighByte;
	uint8_t TemperatureLowByte;
	uint8_t Checksum;
}
APP_PROTOCOL_Dht22Raw_t;

// 环境数据包类型
typedef struct
{
	COMPONENTS_DHT22_HumidityTemperature_t 	HumidityTemperature; 	///< 温湿度
	COMPONENTS_JW01_CO2_CO2Concentration_t 	CO2Concentration; 		///< CO2浓度
	BSP_LIGHT_SENSOR_LightIntensity_t				LightIntensity; 			///< 光照强度
	COMPONENTS_SOIL_SoilMoisture_t 					SoilMoisture; 				///< 土壤湿度
}
APP_PROTOCOL_EnvironmentalData_t;

uint16_t APP_PROTOCOL_Jw01Co2Raw2CO2Concentration(APP_PROTOCOL_Jw01Co2Raw_t * pRaw);
void APP_PROTOCOL_Dht22Raw2HumidityTemperature(APP_PROTOCOL_Dht22Raw_t * pRaw, COMPONENTS_DHT22_HumidityTemperature_t * HumidityTemperature);
uint8_t APP_PROTOCOL_GbkRaw2Word(const uint8_t * pRaw, uint16_t * pWord);

#endif /* __APP_PROTOCOL_H__ */
