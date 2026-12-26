/*
 * app_main.c
 *
 *  Created on: 2026年11月30日
 *      Author: blues
 */

#include "app_main.h"
#include "app_demo.h"
#include "app_protocol.h"

#include "components_dht22.h"
#include "components_jw01_co2.h"
#include "components_oled.h"
#include "components_soil.h"

#include "bsp_beep.h"
#include "bsp_debug.h"
#include "bsp_delay.h"
#include "bsp_dma.h"
#include "bsp_led.h"
#include "bsp_light_sensor.h"
#include "bsp_sw.h"
#include "bsp_lora.h"

#include "tim.h"

#include <stdio.h>
#include <string.h>



void APP_MAIN_Init(void)
{
	/* 初始化 开始 */
	BSP_DELAY_Init();
	BSP_DMA_InitLightSensorSoil();
	COMPONENTS_OLED_Init();
	/* 初始化 结束 */

	/* 启动 开始 */
	BSP_LED_Start();
	BSP_BEEP_Start();
	/* 启动 结束 */

	/* 示例 开始 */
//	APP_DEMO_BSP_LORA_TerminalDemo();
	/* 示例 结束 */
}

void APP_MAIN_Task(void)
{
	/* 变量 开始 */
	// 获取CO2浓度返回值
	COMPONENTS_JW01_CO2_RET_t Jw01Co2Ret = COMPONENTS_JW01_CO2_RET_OK;
	// 获取DHT22温湿度返回值
	COMPONENTS_DHT22_RET_t Dht22Ret = COMPONENTS_DHT22_RET_OK;
	// LORA返回值
	BSP_LORA_Ret_t LoRaRet = BSP_LORA_RET_NONE;
	// LORA状态
	BSP_LORA_Stat_t LoRaStat = BSP_LORA_STAT_NONE;
	// 环境数据
	APP_PROTOCOL_EnvironmentalData_t EnvironmentalData = {0};
	/* 变量 结束 */

	/* 状态机 开始 */
	BSP_DEBUG_SM();	 										// 轮询DEBUG状态机
	COMPONENTS_JW01_CO2_SM(); 					// 轮询JW01_CO2状态机
	COMPONENTS_DHT22_SM(); 							// 轮询DHT22状态机
	LoRaRet = BSP_LORA_SM(&LoRaStat); 	// 轮询LoRa状态机
	/* 状态机 结束 */

	/* 更新器 开始 */
	/* 更新器 结束 */

	/* 未用变量 开始 */
	UNUSED(LoRaRet);
	/* 未用变量 结束 */

	// 获取CO2浓度
	Jw01Co2Ret = COMPONENTS_JW01_CO2_GetCO2Concentration(&EnvironmentalData.CO2Concentration);
	// 如果CO2浓度获取失败
	if(Jw01Co2Ret != COMPONENTS_JW01_CO2_RET_OK)
	{
	}
	// 获取DHT22温湿度
	Dht22Ret = COMPONENTS_DHT22_GetHumidityTemperature(&EnvironmentalData.HumidityTemperature);
	// 如果温湿度获取失败
	if(Dht22Ret != COMPONENTS_DHT22_RET_OK)
	{
	}
	// 获取LIGHT_SENSOR光照强度
	BSP_LIGHT_SENSOR_GetLightIntensity(&EnvironmentalData.LightIntensity);
	// 获取土壤湿度
	COMPONENTS_SOIL_GetSoilMoisture(&EnvironmentalData.SoilMoisture);

	// LoRa准备发送环境数据
	BSP_LORA_ReadyTx((uint8_t*)&EnvironmentalData, sizeof(APP_PROTOCOL_EnvironmentalData_t));
}

