/*
 * app_it.c
 *
 *  Created on: 2026年11月30日
 *      Author: blues
 */

#include "app_it.h"

#include "components_oled.h"

#include "bsp_debug.h"
#include "bsp_lora.h"

/**
  * @brief  EXTI 线检测回调函数
  * @param  GPIO_Pin: 指定连接到 EXTI 线的引脚
  * @retval 无
  */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
	if(GPIO_Pin == LORA_DIO1_Pin)
	{
		BSP_LORA_EXTI_Callback(GPIO_Pin);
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
	if(hi2c->Instance == I2C1)
	{
		COMPONENTS_OLED_MasterTxCpltCallback(hi2c);
	}
}

void HAL_I2C_ErrorCallback(I2C_HandleTypeDef *hi2c)
{
	// 如果I2C1发送出错
	if(hi2c->Instance == I2C1)
	{
		COMPONENTS_OLED_MasterErrorCallback(hi2c);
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

