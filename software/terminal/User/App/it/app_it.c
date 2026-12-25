/*
 * app_it.c
 *
 *  Created on: 2026年11月30日
 *      Author: blues
 */

#include "app_it.h"

#include "components_jw01_co2.h"
#include "components_oled.h"

#include "bsp_debug.h"
#include "bsp_sw.h"
#include "bsp_lora.h"

#include "i2c.h"

#include <string.h>

/**
  * @brief  EXTI 线路检测回调函数。
  * @param  GPIO_Pin：指定连接到 EXTI 线路的引脚
  * @retval 无
  */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
	// SW1触发
	if(GPIO_Pin == SW1_Pin)
	{
		// 下降沿触发
		if(HAL_GPIO_ReadPin(SW1_GPIO_Port, SW1_Pin) == GPIO_PIN_RESET)
		{
			BSP_SW_Press_Callback(BSP_SW_ID_1);
		}
		// 上升沿触发
		else
		{
			BSP_SW_Release_Callback(BSP_SW_ID_1);
		}
	}
	// SW2触发
	else if(GPIO_Pin == SW2_Pin)
	{
		// 下降沿触发
		if(HAL_GPIO_ReadPin(SW2_GPIO_Port, SW2_Pin) == GPIO_PIN_RESET)
		{
			BSP_SW_Press_Callback(BSP_SW_ID_2);
		}
		// 上升沿触发
		else
		{
			BSP_SW_Release_Callback(BSP_SW_ID_2);
		}
	}
	// LORA_DIO1触发
	else if(GPIO_Pin == LORA_DIO1_Pin)
	{
		BSP_LORA_EXTI_Callback(GPIO_Pin);
	}
	else
	{

	}
}

/**
  * @brief  发送传输完成回调函数。
  * @param  huart  指向 UART_HandleTypeDef 结构的指针，该结构包含
  *                指定 UART 模块的配置信息。
  * @retval 无
  */
void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart)
{
	// USART1传输完成
	if(huart->Instance == USART1)
	{
		BSP_DEBUG_TxCpltCallback();
	}
	else
	{

	}
}

/**
  * @brief  接收事件回调函数（使用高级接收服务后调用的 Rx 事件通知）。
  * @param  huart UART 句柄
  * @param  Size  应用接收缓冲区中可用数据的数量（指示接收缓冲区中
  *               数据可用的位置）
  * @retval 无
  */
void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
{
	// USART1传输空闲
	if(huart->Instance == USART1)
	{
		BSP_DEBUG_RxEventCallback(Size);
	}
	// USART2传输空闲
	else if(huart->Instance == USART2)
	{
		COMPONENTS_JW01_CO2_RxEventCallback(Size);
	}
	else
	{

	}
}

/**
  * @brief  接收传输完成回调函数。
  * @param  huart  指向 UART_HandleTypeDef 结构的指针，该结构包含
  *                指定 UART 模块的配置信息。
  * @retval 无
  */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{

}

/**
  * @brief  UART 错误回调函数。
  * @param  huart  指向 UART_HandleTypeDef 结构的指针，该结构包含
  *                指定 UART 模块的配置信息。
  * @retval 无
  */
void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart)
{
	// USART1出现错误
	if(huart->Instance == USART1)
	{

	}
	// USART2出现错误
	else if(huart->Instance == USART2)
	{

	}
	else
	{

	}
}

/**
  * @brief  主机发送传输完成回调函数。
  * @param  hi2c 指向 I2C_HandleTypeDef 结构的指针，该结构包含
  *             指定 I2C 的配置信息。
  * @retval 无
  */
void HAL_I2C_MasterTxCpltCallback(I2C_HandleTypeDef *hi2c)
{
	// 如果I2C1发送完数据
	if(hi2c == &hi2c1)
	{
		COMPONENTS_OLED_MasterTxCpltCallback(hi2c);
	}
}

void HAL_I2C_ErrorCallback(I2C_HandleTypeDef *hi2c)
{
	// 如果I2C1发送出错
	if(hi2c == &hi2c1)
	{
		COMPONENTS_OLED_MasterErrorCallback(hi2c);
	}
}


