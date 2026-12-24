/*
 * bsp_led.c
 *
 *  Created on: 2026年11月30日
 *      Author: blues
 */

#include <bsp_led.h>
#include "tim.h"

// LED属性类型
typedef struct
{
	TIM_HandleTypeDef * 	htim;
	uint32_t 							channel;
}
LED_t;

// LED属性表
static const LED_t LEDs[BSP_LED_ID_MAX] = {
	[BSP_LED_ID_2] = {
		.htim = &htim1,
		.channel = TIM_CHANNEL_1
	},
	[BSP_LED_ID_3] = {
		.htim = &htim1,
		.channel = TIM_CHANNEL_3
	}
};

// 启用LED
BSP_LED_RETURN_t BSP_LED_Start(void)
{
	HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_1);
	HAL_TIMEx_PWMN_Start(&htim1, TIM_CHANNEL_3);

	return (BSP_LED_RETURN_t){.result = BSP_LED_RESULT_SUCCESS};
}

// 设置LED亮度
BSP_LED_RETURN_t BSP_LED_SetBrt(BSP_LED_ID_t BSP_LED_ID, BSP_LED_Brt_t brt)
{
	if(BSP_LED_ID <= BSP_LED_ID_MIN || BSP_LED_ID >= BSP_LED_ID_MAX) 	// 未知ID
	{
		return (BSP_LED_RETURN_t){.result = BSP_LED_RESULT_UNKNOW_ID};
	}
	if(brt < 0 || brt > 100) 	// 未知亮度
	{
		return (BSP_LED_RETURN_t){.result = BSP_LED_RESULT_UNKNOW_BRT};
	}

	// 定时器句柄
	TIM_HandleTypeDef * htim = LEDs[BSP_LED_ID].htim;
	// 定时器通道
	uint32_t channel = LEDs[BSP_LED_ID].channel;
	// 自动重装载寄存器值-最大计数值
	uint16_t ARR = __HAL_TIM_GET_AUTORELOAD(htim);
	// 捕获比较寄存器值-比较值(小于有效, 大于无效, N相反)
	uint16_t CCR = brt * ARR / 100;

	__HAL_TIM_SET_COMPARE(htim, channel, CCR); 	// 设置新比较值

	return (BSP_LED_RETURN_t){.result = BSP_LED_RESULT_SUCCESS};
}

// 获取LED亮度
BSP_LED_RETURN_t BSP_LED_GetBrt(BSP_LED_ID_t BSP_LED_ID)
{
	if(BSP_LED_ID <= BSP_LED_ID_MIN || BSP_LED_ID >= BSP_LED_ID_MAX) 	// 未知ID
	{
		return (BSP_LED_RETURN_t){.result = BSP_LED_RESULT_UNKNOW_ID};
	}

	// 定时器句柄
	TIM_HandleTypeDef * htim = LEDs[BSP_LED_ID].htim;
	// 定时器通道
	uint32_t channel = LEDs[BSP_LED_ID].channel;
	// 自动重装载寄存器值-最大计数值
	uint16_t ARR = __HAL_TIM_GET_AUTORELOAD(htim);
	// 捕获比较寄存器值-比较值
	uint16_t CCR = __HAL_TIM_GET_COMPARE(htim, channel);

	return (BSP_LED_RETURN_t){.result = BSP_LED_RESULT_SUCCESS,
														.brt = CCR * 100 / ARR};
}

// 点亮LED
BSP_LED_RETURN_t BSP_LED_TurnOn(BSP_LED_ID_t BSP_LED_ID)
{
	if(BSP_LED_ID <= BSP_LED_ID_MIN || BSP_LED_ID >= BSP_LED_ID_MAX) 	// 未知ID
	{
		return (BSP_LED_RETURN_t){.result = BSP_LED_RESULT_UNKNOW_ID};
	}

	BSP_LED_SetBrt(BSP_LED_ID, 100); 	// 设置LED亮度为100%

	return (BSP_LED_RETURN_t){.result = BSP_LED_RESULT_SUCCESS};
}

// 熄灭LED
BSP_LED_RETURN_t BSP_LED_TurnOff(BSP_LED_ID_t BSP_LED_ID)
{
	if(BSP_LED_ID <= BSP_LED_ID_MIN || BSP_LED_ID >= BSP_LED_ID_MAX) 	// 未知ID
	{
		return (BSP_LED_RETURN_t){.result = BSP_LED_RESULT_UNKNOW_ID};
	}

	BSP_LED_SetBrt(BSP_LED_ID, 0); 	// 设置LED亮度为0%

	return (BSP_LED_RETURN_t){.result = BSP_LED_RESULT_SUCCESS};
}

// 翻转LED
BSP_LED_RETURN_t BSP_LED_Toggle(BSP_LED_ID_t BSP_LED_ID)
{
	if(BSP_LED_ID <= BSP_LED_ID_MIN || BSP_LED_ID >= BSP_LED_ID_MAX) 	// 未知ID
	{
		return (BSP_LED_RETURN_t){.result = BSP_LED_RESULT_UNKNOW_ID};
	}

	BSP_LED_SetBrt(BSP_LED_ID, 100 - BSP_LED_GetBrt(BSP_LED_ID).brt);

	return (BSP_LED_RETURN_t){.result = BSP_LED_RESULT_SUCCESS};
}

