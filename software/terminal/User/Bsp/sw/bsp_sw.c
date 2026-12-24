/*
 * bsp_sw.c
 *
 *  Created on: 2026年11月30日
 *      Author: blues
 */

#include <bsp_sw.h>

volatile BSP_SW_STAT_t BSP_SW_STATs[BSP_SW_ID_MAX] = {
	[BSP_SW_ID_1] = BSP_SW_STAT_RELEASE,
	[BSP_SW_ID_2] = BSP_SW_STAT_RELEASE,
};

// SW按下回调
BSP_SW_RETURN_t BSP_SW_Press_Callback(BSP_SW_ID_t BSP_SW_ID)
{
	if(BSP_SW_ID <= BSP_SW_ID_MIN || BSP_SW_ID >= BSP_SW_ID_MAX) 	// 未知ID
	{
		return (BSP_SW_RETURN_t){.result = BSP_SW_RESULT_UNKNOW_ID};
	}

	BSP_SW_STATs[BSP_SW_ID] = BSP_SW_STAT_PRESS;

	return (BSP_SW_RETURN_t){.result = BSP_SW_RESULT_SUCCESS};
}

// SW释放回调
BSP_SW_RETURN_t BSP_SW_Release_Callback(BSP_SW_ID_t BSP_SW_ID)
{
	if(BSP_SW_ID <= BSP_SW_ID_MIN || BSP_SW_ID >= BSP_SW_ID_MAX) 	// 未知ID
	{
		return (BSP_SW_RETURN_t){.result = BSP_SW_RESULT_UNKNOW_ID};
	}

	BSP_SW_STATs[BSP_SW_ID] = BSP_SW_STAT_RELEASE;

	return (BSP_SW_RETURN_t){.result = BSP_SW_RESULT_SUCCESS};
}

