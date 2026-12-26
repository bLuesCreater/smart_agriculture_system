/*
 * app_main.c
 *
 *  Created on: 2026年11月30日
 *      Author: blues
 */

#include "app_main.h"
#include "app_demo.h"
#include "app_protocol.h"

#include "components_oled.h"

#include "bsp_delay.h"
#include "bsp_debug.h"
#include "bsp_lora.h"

#include <stdio.h>

/* 变量 开始 */
// LORA返回值
BSP_LORA_Ret_t LoRaRet = BSP_LORA_RET_NONE;
// LORA状态
BSP_LORA_Stat_t LoRaStat = BSP_LORA_STAT_NONE;
// LORA接收数据大小
uint16_t LoRaRxSize = 0;
// LORA接收次数
uint16_t LoRaRxCnt = 0;
// 环境数据
static volatile APP_PROTOCOL_EnvironmentalData_t EnvironmentalData = {0};
static volatile APP_PROTOCOL_EnvironmentalData_t * pEnvironmentalData = &EnvironmentalData;
/* 变量 结束 */

void APP_MAIN_Init(void)
{
	/* 初始化 开始 */
	BSP_DELAY_Init();
	COMPONENTS_OLED_Init();
	/* 初始化 结束 */

	/* 启动 开始 */
	/* 启动 结束 */

	/* 示例 开始 */
//	APP_DEMO_BSP_LORA_GatewayRxEnvironmentalDataDemo();
//	APP_DEMO_BSP_LORA_GatewayDemo();
//	APP_DEMO_BSP_DEBUG_TxRxDemo();
	/* 示例 结束 */
}

void APP_MAIN_Task(void)
{
	/* 状态机 开始 */
	BSP_DEBUG_SM();
	LoRaRet = BSP_LORA_SM(&LoRaStat);
	/* 状态机 结束 */

	/* 更新器 开始 */
	/* 更新器 结束 */

	/* 未用变量 开始 */
	UNUSED(LoRaRet);
	/* 未用变量 结束 */

	/* 业务 开始 */
	// LORA尝试接收数据到环境数据
	BSP_LORA_TryRx((uint8_t *)pEnvironmentalData, (uint8_t *)&LoRaRxSize);
	// 如果LORA接收完成并且成功
	if(LoRaStat == BSP_LORA_STAT_RX_DONE && LoRaRet == BSP_LORA_RET_OK)
	{
		// 更新LORA接收次数
		LoRaRxCnt ++;
		// 串口显示接收状态
		printf("RX_CNT: %d\r\n", LoRaRxCnt);
		// 串口显示接收数据大小
		printf("RX_SIZE: %d byte\r\n", LoRaRxSize);
		// 清OLED显存
		COMPONENTS_OLED_Clear();
		// OLED显示环境数据
		COMPONENTS_OLED_FomatDrawSentence(0, 0, 12, COMPONENTS_OLED_PIXEL_STAT_ON, COMPONENTS_OLED_COVER_ON, "温度: %.2f 摄氏度", EnvironmentalData.HumidityTemperature.Temperature);
		COMPONENTS_OLED_FomatDrawSentence(0, 12, 12, COMPONENTS_OLED_PIXEL_STAT_ON, COMPONENTS_OLED_COVER_ON, "湿度: %.2f %%", EnvironmentalData.HumidityTemperature.Humidity);
		COMPONENTS_OLED_FomatDrawSentence(0, 24, 12, COMPONENTS_OLED_PIXEL_STAT_ON, COMPONENTS_OLED_COVER_ON, "CO2浓度: %d ppm", EnvironmentalData.CO2Concentration);
		COMPONENTS_OLED_FomatDrawSentence(0, 36, 12, COMPONENTS_OLED_PIXEL_STAT_ON, COMPONENTS_OLED_COVER_ON, "关照强度: %d lux", EnvironmentalData.LightIntensity);
		COMPONENTS_OLED_FomatDrawSentence(0, 48, 12, COMPONENTS_OLED_PIXEL_STAT_ON, COMPONENTS_OLED_COVER_ON, "土壤湿度: %.2f %%", EnvironmentalData.SoilMoisture);
		// 刷新OLED显存
		COMPONENTS_OLED_Refresh();
	}
	/* 业务 结束 */
}

