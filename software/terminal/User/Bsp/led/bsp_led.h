/*
 * bsp_led.h
 *
 *  Created on: 2026年11月30日
 *      Author: blues
 */

#ifndef __BSP_LED_H__
#define __BSP_LED_H__

#include "main.h"

// LED亮度类型
typedef int16_t BSP_LED_Brt_t;

// LED编号类型
typedef enum
{
	BSP_LED_ID_MIN = 0,
	BSP_LED_ID_2,
	BSP_LED_ID_3,
	BSP_LED_ID_MAX
}
BSP_LED_ID_t;

// LED函数返回结果类型
typedef enum
{
	BSP_LED_RESULT_MIN = 0,
	BSP_LED_RESULT_UNKNOW_ID,
	BSP_LED_RESULT_UNKNOW_BRT,
	BSP_LED_RESULT_SUCCESS,
	BSP_LED_RESULT_MAX
}
BSP_LED_RESULT_t;

// LED函数返回类型
typedef struct
{
	BSP_LED_RESULT_t 	result;
	BSP_LED_Brt_t 		brt;
}
BSP_LED_RETURN_t;

BSP_LED_RETURN_t BSP_LED_Start(void);

BSP_LED_RETURN_t BSP_LED_SetBrt(BSP_LED_ID_t BSP_LED_ID, BSP_LED_Brt_t present);
BSP_LED_RETURN_t BSP_LED_GetBrt(BSP_LED_ID_t BSP_LED_ID);

BSP_LED_RETURN_t BSP_LED_TurnOn(BSP_LED_ID_t BSP_LED_ID);
BSP_LED_RETURN_t BSP_LED_TurnOff(BSP_LED_ID_t BSP_LED_ID);
BSP_LED_RETURN_t BSP_LED_Toggle(BSP_LED_ID_t BSP_LED_ID);

#endif /* __BSP_LED_H__ */
