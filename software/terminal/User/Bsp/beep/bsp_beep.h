/*
 * bsp_beep.h
 *
 *  Created on: 2026年11月30日
 *      Author: blues
 */

#ifndef __BSP_BEEP_H__
#define __BSP_BEEP_H__

#include "main.h"

typedef int16_t BSP_BEEP_Vol_t;

// BEEP函数返回结果类型
typedef enum
{
	BSP_BEEP_RESULT_MIN = 0,
	BSP_BEEP_RESULT_UNKNOW_VOL,
	BSP_BEEP_RESULT_SUCCESS,
	BSP_BEEP_RESULT_MAX
}
BSP_BEEP_RESULT_t;

// BEEP函数返回类型
typedef struct
{
	BSP_BEEP_RESULT_t 	BSP_BEEP_RESULT;
	BSP_BEEP_Vol_t 	  	vol;
}
BSP_BEEP_RETURN_t;

BSP_BEEP_RETURN_t BSP_BEEP_Start(void);

BSP_BEEP_RETURN_t BSP_BEEP_SetVol(BSP_BEEP_Vol_t vol);
BSP_BEEP_RETURN_t BSP_BEEP_GetVol(void);
BSP_BEEP_RETURN_t BSP_BEEP_ToggleVol(void);

BSP_BEEP_RETURN_t BSP_BEEP_Ring(void);
BSP_BEEP_RETURN_t BSP_BEEP_Mute(void);

#endif /* __BSP_BEEP_H__ */
