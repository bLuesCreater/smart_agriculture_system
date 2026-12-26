/*
 * common_protocol.h
 *
 *  Created on: 2026年12月4日
 *      Author: blues
 */

#ifndef __APP_PROTOCOL_H__
#define __APP_PROTOCOL_H__

#include <main.h>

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

// DHT22温湿度类型
typedef struct
{
	float Humidity;
	float Temperature;
}
APP_PROTOCOL_DHT22_HumidityTemperature_t;

// CO2浓度类型
typedef
uint16_t
APP_PROTOCOL_JW01_CO2_CO2Concentration_t;

// 光照强度类型
typedef
uint16_t
APP_PROTOCOL_LIGHT_SENSOR_LightIntensity_t;

// SOIL土壤湿度类型
typedef
float
APP_PROTOCOL_SOIL_SoilMoisture_t;

// 环境数据包类型
typedef struct
{
	APP_PROTOCOL_DHT22_HumidityTemperature_t 		HumidityTemperature; 	///< 温湿度
	APP_PROTOCOL_JW01_CO2_CO2Concentration_t 		CO2Concentration; 		///< CO2浓度
	APP_PROTOCOL_LIGHT_SENSOR_LightIntensity_t 	LightIntensity; 			///< 光照强度
	APP_PROTOCOL_SOIL_SoilMoisture_t 						SoilMoisture; 				///< 土壤湿度
}
APP_PROTOCOL_EnvironmentalData_t;

uint16_t APP_PROTOCOL_Jw01Co2Raw2CO2Concentration(APP_PROTOCOL_Jw01Co2Raw_t * pRaw);
void APP_PROTOCOL_Dht22Raw2HumidityTemperature(APP_PROTOCOL_Dht22Raw_t * pRaw, APP_PROTOCOL_DHT22_HumidityTemperature_t * HumidityTemperature);
uint8_t APP_PROTOCOL_GbkRaw2Word(const uint8_t * pRaw, uint16_t * pWord);

#endif /* __APP_PROTOCOL_H__ */
