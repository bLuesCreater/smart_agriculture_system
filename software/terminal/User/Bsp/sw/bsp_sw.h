/*
 * bsp_sw.h
 *
 *  Created on: 2026年11月30日
 *      Author: blues
 */

#ifndef __BSP_SW_H__
#define __BSP_SW_H__

#include "main.h"

// SW编号类型
typedef enum
{
	BSP_SW_ID_MIN = 0,
	BSP_SW_ID_1,
	BSP_SW_ID_2,
	BSP_SW_ID_MAX
}
BSP_SW_ID_t;

// SW状态类型
typedef enum
{
	BSP_SW_STAT_MIN = 0,
	BSP_SW_STAT_PRESS,
	BSP_SW_STAT_RELEASE,
	BSP_SW_STAT_MAX,
}
BSP_SW_STAT_t;

// SW函数返回结果类型
typedef enum
{
	BSP_SW_RESULT_MIN = 0,
	BSP_SW_RESULT_UNKNOW_ID,
	BSP_SW_RESULT_SUCCESS,
	BSP_SW_RESULT_MAX
}
BSP_SW_RESULT_t;

// SW函数返回类型
typedef struct
{
	BSP_SW_RESULT_t result;
}
BSP_SW_RETURN_t;

// SW状态表
extern volatile BSP_SW_STAT_t BSP_SW_STATs[BSP_SW_ID_MAX];

BSP_SW_RETURN_t BSP_SW_Press_Callback(BSP_SW_ID_t BSP_SW_ID);
BSP_SW_RETURN_t BSP_SW_Release_Callback(BSP_SW_ID_t BSP_SW_ID);

#endif /* __BSP_SW_H__ */
