/*
 * bsp_beep.c
 *
 *  Created on: 2026年11月30日
 *      Author: blues
 */

#include <bsp_beep.h>
#include "tim.h"

// BEEP属性类型
typedef struct
{
	TIM_HandleTypeDef * htim;
	uint32_t channel;
}
BSP_BEEP_t;

// BEEP属性
static const BSP_BEEP_t BSP_BEEP = {
	.htim = &htim4,
	.channel = TIM_CHANNEL_4
};

// 启用BEEP
BSP_BEEP_RETURN_t BSP_BEEP_Start(void)
{
	HAL_TIM_PWM_Start(BSP_BEEP.htim, BSP_BEEP.channel);

	return (BSP_BEEP_RETURN_t){.BSP_BEEP_RESULT = BSP_BEEP_RESULT_SUCCESS};
}

// 设置BEEP音量
BSP_BEEP_RETURN_t BSP_BEEP_SetVol(BSP_BEEP_Vol_t vol)
{
	if(vol < 0 || vol > 100) 	// 未知音量
	{
		return (BSP_BEEP_RETURN_t){.BSP_BEEP_RESULT = BSP_BEEP_RESULT_UNKNOW_VOL};
	}

	// 自动重装载寄存器值-最大计数值
	uint16_t ARR = __HAL_TIM_GET_AUTORELOAD(BSP_BEEP.htim);
	// 捕获比较寄存器值-比较值
	uint16_t CCR = vol * ARR / 100;

	__HAL_TIM_SET_COMPARE(BSP_BEEP.htim, BSP_BEEP.channel, CCR); 	// 设置新比较值

	return (BSP_BEEP_RETURN_t){.BSP_BEEP_RESULT = BSP_BEEP_RESULT_SUCCESS};
}

// 获取BEEP音量
BSP_BEEP_RETURN_t BSP_BEEP_GetVol(void)
{
	// 自动重装载寄存器值-最大计数值
	uint16_t ARR = __HAL_TIM_GET_AUTORELOAD(BSP_BEEP.htim);
	// 捕获比较寄存器值-比较值
	uint16_t CCR = __HAL_TIM_GET_COMPARE(BSP_BEEP.htim, BSP_BEEP.channel);

	return (BSP_BEEP_RETURN_t){.BSP_BEEP_RESULT = BSP_BEEP_RESULT_SUCCESS,
														 .vol = CCR * 100 / ARR};
}

// BEEP翻转音量
BSP_BEEP_RETURN_t BSP_BEEP_ToggleVol(void)
{
	BSP_BEEP_SetVol(100 - BSP_BEEP_GetVol().vol);

	return (BSP_BEEP_RETURN_t){.BSP_BEEP_RESULT = BSP_BEEP_RESULT_SUCCESS};
}

// BEEP响
BSP_BEEP_RETURN_t BSP_BEEP_Ring(void)
{
	BSP_BEEP_SetVol(100);

	return (BSP_BEEP_RETURN_t){.BSP_BEEP_RESULT = BSP_BEEP_RESULT_SUCCESS};
}

// BEEP静
BSP_BEEP_RETURN_t BSP_BEEP_Mute(void)
{
	BSP_BEEP_SetVol(0);

	return (BSP_BEEP_RETURN_t){.BSP_BEEP_RESULT = BSP_BEEP_RESULT_SUCCESS};
}


