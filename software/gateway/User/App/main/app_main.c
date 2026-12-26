/*
 * app_main.c
 *
 *  Created on: 2026年11月30日
 *      Author: blues
 */

#include "app_main.h"
#include "app_demo.h"

#include "components_oled.h"

#include "bsp_delay.h"
#include "bsp_debug.h"
#include "bsp_lora.h"

void APP_MAIN_Init(void)
{
	/* 初始化 开始 */
	BSP_DELAY_Init();
	COMPONENTS_OLED_Init();
	/* 初始化 结束 */

	/* 启动 开始 */
	/* 启动 结束 */

	/* 示例 开始 */
	APP_DEMO_BSP_LORA_GatewayRxEnvironmentalDataDemo();
//	APP_DEMO_BSP_LORA_GatewayDemo();
//	APP_DEMO_BSP_DEBUG_TxRxDemo();
	/* 示例 结束 */
}

void APP_MAIN_Task(void)
{
	/* 变量 开始 */
	// LORA返回值
	BSP_LORA_Ret_t LoRaRet = BSP_LORA_RET_NONE;
	// LORA状态
	BSP_LORA_Stat_t LoRaStat = BSP_LORA_STAT_NONE;
	/* 变量 结束 */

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
	/* 业务 结束 */
}

