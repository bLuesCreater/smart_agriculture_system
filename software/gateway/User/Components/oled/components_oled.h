/*
 * components_oled.h
 *
 *  Created on: 2026年12月3日
 *      Author: blues
 */

#ifndef __COMPONENTS_OLED_H__
#define __COMPONENTS_OLED_H__

#include <components_oled_image.h>
#include "main.h"


// OLED返回值类型
typedef enum
{
	COMPONENTS_OLED_RET_OK,
	COMPONENTS_OLED_RET_BUSY,
	COMPONENTS_OLED_RET_TIMEOUT,
	COMPONENTS_OLED_RET_ERROR,
	COMPONENTS_OLED_RET_OVERFLOW,
	COMPONENTS_OLED_RET_UNKNOW
}
COMPONENTS_OLED_Ret_t;

// 像素状态类型
typedef enum
{
	COMPONENTS_OLED_PIXEL_STAT_ON,
	COMPONENTS_OLED_PIXEL_STAT_OFF,
	COMPONENTS_OLED_PIXEL_STAT_EDGE,
}
COMPONENTS_OLED_PixelStat_t;

// 字覆盖类型
typedef enum
{
	COMPONENTS_OLED_COVER_ON,
	COMPONENTS_OLED_COVER_OFF,
	COMPONENTS_OLED_COVER_EDGE,
}
COMPONENTS_OLED_Cover_t;

/* 函数声明 开始 */
// 中断回调
void COMPONENTS_OLED_MasterTxCpltCallback(I2C_HandleTypeDef * hi2c);
void COMPONENTS_OLED_MasterErrorCallback(I2C_HandleTypeDef * hi2c);
// 功能
COMPONENTS_OLED_Ret_t COMPONENTS_OLED_Refresh(void);
COMPONENTS_OLED_Ret_t COMPONENTS_OLED_Clear(void);
COMPONENTS_OLED_Ret_t COMPONENTS_OLED_Init(void);

COMPONENTS_OLED_Ret_t COMPONENTS_OLED_FillRect(int16_t StartX, int16_t StartY, int16_t Width, int16_t Height, COMPONENTS_OLED_PixelStat_t PixelStat);
COMPONENTS_OLED_Ret_t COMPONENTS_OLED_FillHorizontalLine(int16_t StartX, int16_t StartY, int16_t Length, COMPONENTS_OLED_PixelStat_t PixelStat);
COMPONENTS_OLED_Ret_t COMPONENTS_OLED_FillVerticalLine (int16_t StartX, int16_t StartY, int16_t Length, COMPONENTS_OLED_PixelStat_t PixelStat);

COMPONENTS_OLED_Ret_t COMPONENTS_OLED_DrawEmptyRect(int16_t StartX, int16_t StartY, int16_t Width, int16_t Height, COMPONENTS_OLED_PixelStat_t PixelStat);

COMPONENTS_OLED_Ret_t COMPONENTS_OLED_DrawImage(int16_t StartX, int16_t StartY, const tImage * pImage, COMPONENTS_OLED_PixelStat_t PixelStat, COMPONENTS_OLED_Cover_t Cover);

COMPONENTS_OLED_Ret_t COMPONENTS_OLED_DrawWord(int16_t StartX, int16_t StartY, uint16_t Word, uint16_t Size, COMPONENTS_OLED_PixelStat_t PixelStat, COMPONENTS_OLED_Cover_t Cover);
COMPONENTS_OLED_Ret_t COMPONENTS_OLED_DrawSentence(int16_t StartX, int16_t StartY, const uint8_t * pSentence, uint16_t Size, COMPONENTS_OLED_PixelStat_t PixelStat, COMPONENTS_OLED_Cover_t Cover);
COMPONENTS_OLED_Ret_t COMPONENTS_OLED_FomatDrawSentence(	int16_t StartX, int16_t StartY, uint16_t Size, COMPONENTS_OLED_PixelStat_t PixelStat, COMPONENTS_OLED_Cover_t WordCover, const char * pFormat, ...);
// 测试
COMPONENTS_OLED_Ret_t COMPONENTS_OLED_AllBlackDemo(void);
COMPONENTS_OLED_Ret_t COMPONENTS_OLED_AllLightDemo(void);
COMPONENTS_OLED_Ret_t COMPONENTS_OLED_5PointsDemo(void);
COMPONENTS_OLED_Ret_t COMPONENTS_OLED_EmptyRectDemo(void);
COMPONENTS_OLED_Ret_t COMPONENTS_OLED_SentenceDemo(void);
COMPONENTS_OLED_Ret_t COMPONENTS_OLED_ImageDemo(void);
/* 函数声明 结束 */



#endif /* __COMPONENTS_OLED_H__ */
