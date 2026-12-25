/*
 * app_main.c
 *
 *  Created on: 2026年11月30日
 *      Author: blues
 */

#include "app_main.h"
#include "app_demo.h"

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
	APP_DEMO_BSP_LORA_TerminalDemo();
	/* 示例 结束 */
}

void APP_MAIN_Task(void)
{
	/* 状态机 开始 */
	BSP_DEBUG_SM();	 						// 轮询DEBUG状态机
	COMPONENTS_JW01_CO2_SM(); 	// 轮询JW01_CO2状态机
	COMPONENTS_DHT22_SM(); 			// 轮询DHT22状态机
	/* 状态机 结束 */

	/* 更新器 开始 */
	/* 更新器 结束 */

	/* 变量 开始 */
	// 获取CO2浓度返回值
	COMPONENTS_JW01_CO2_RET_t Jw01Co2Ret = COMPONENTS_JW01_CO2_RET_OK;
	// 获取DHT22温湿度返回值
	COMPONENTS_DHT22_RET_t Dht22Ret = COMPONENTS_DHT22_RET_OK;
	// 温湿度
	COMPONENTS_DHT22_HumidityTemperature_t HumidityTemperature = {0};
	// CO2浓度
	COMPONENTS_JW01_CO2_CO2Concentration_t CO2Concentration = 0;
	// 光照强度
	BSP_LIGHT_SENSOR_LightIntensity_t LightIntensity = 0;
	// 土壤湿度
	COMPONENTS_SOIL_SoilMoisture_t SoilMoisture = 0;
	/* 变量 结束 */

	// 获取CO2浓度
	Jw01Co2Ret = COMPONENTS_JW01_CO2_GetCO2Concentration(&CO2Concentration);		// 获取CO2浓度
	// 获取DHT22温湿度
	Dht22Ret = COMPONENTS_DHT22_GetHumidityTemperature(&HumidityTemperature); 	// 获取温湿度
	// 获取LIGHT_SENSOR光照强度
	BSP_LIGHT_SENSOR_GetLightIntensity(&LightIntensity);
	// 获取土壤湿度
	COMPONENTS_SOIL_GetSoilMoisture(&SoilMoisture);

	if(Dht22Ret == COMPONENTS_DHT22_RET_OK)
	{
		COMPONENTS_OLED_FomatDrawSentence(0, 2, 12, COMPONENTS_OLED_PIXEL_STAT_ON, COMPONENTS_OLED_COVER_ON, "湿度: %05.2f %%RH", HumidityTemperature.Humidity);
		COMPONENTS_OLED_FomatDrawSentence(0, 14, 12, COMPONENTS_OLED_PIXEL_STAT_ON, COMPONENTS_OLED_COVER_ON, "温度: %03.2f C", HumidityTemperature.Temperature);
	}

	if(Jw01Co2Ret == COMPONENTS_JW01_CO2_RET_OK)
	{
		COMPONENTS_OLED_FomatDrawSentence(0, 26, 12, COMPONENTS_OLED_PIXEL_STAT_ON, COMPONENTS_OLED_COVER_ON, "CO2浓度: %04u ppm", CO2Concentration);
	}
	COMPONENTS_OLED_FomatDrawSentence(0, 38, 12, COMPONENTS_OLED_PIXEL_STAT_ON, COMPONENTS_OLED_COVER_ON, "光照: %04u Lux", LightIntensity);
	COMPONENTS_OLED_FomatDrawSentence(0, 50, 12, COMPONENTS_OLED_PIXEL_STAT_ON, COMPONENTS_OLED_COVER_ON, "土壤湿度: %03.0f %%", SoilMoisture);

	// 刷新显示
	COMPONENTS_OLED_Refresh();
}

