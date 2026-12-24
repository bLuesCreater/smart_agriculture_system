/*
 * components_oled.c
 *
 *  Created on: 2026年12月3日
 *      Author: blues
 */

#include <app_protocol.h>
#include <components_oled.h>
#include <components_oled_font.h>
#include <components_oled_image.h>
#include <string.h>
#include <stdarg.h>
#include <stdio.h>

#include "i2c.h"


#define TIMEOUT_MS 					100 														///< 超时时间
#define PAGE_CNT						8 															///< 页数
#define PAGE_SIZE						8 															///< 页大小
#define RESOLUTION_WIDTH 	 	128 														///< 分辨率宽
#define RESOLUTION_HEIGHT 	(PAGE_CNT * PAGE_SIZE) 					///< 分辨率高
#define ADDRESS 						(0x3C << 1)											///< (OLED从机)地址
#define CTRL_BYTE_CMD 			0x00 														///< 命令流
#define CTRL_BYTE_GRAM 			0x40 														///< 显存流
#define CMD_MAX_SIZE				2																///< 命令最大大小
#define CMD_FRAME_MAX_SIZE	(1 + CMD_MAX_SIZE)							///< 命令帧最大大小
#define GRAM_SIZE 					(PAGE_CNT * RESOLUTION_WIDTH) 	///< 显存大小
#define GRAM_FRAME_SIZE 		(1 + GRAM_SIZE)									///< 显存帧大小
#define GRAM_PIXEL_MIN_X 		0 															///< 显存像素最小X坐标
#define GRAM_PIXEL_MID_X		(RESOLUTION_WIDTH / 2)					///< 显存像素中间X坐标
#define GRAM_PIXEL_MAX_X		(RESOLUTION_WIDTH - 1)					///< 显存像素最大X坐标
#define GRAM_PIXEL_MIN_Y 		0 															///< 显存像素最小Y坐标
#define GRAM_PIXEL_MID_Y		(RESOLUTION_HEIGHT / 2)					///< 显存像素中间Y坐标
#define GRAM_PIXEL_MAX_Y		(RESOLUTION_HEIGHT - 1)					///< 显存像素最大Y坐标

// 取大值
#define MAX(a, b)  (((a) > (b)) ? (a) : (b))
// 取小值
#define MIN(a, b)  (((a) < (b)) ? (a) : (b))

// 状态类型
typedef enum
{
	STAT_IDLE,
	STAT_TX_CMD,
	STAT_TX_GRAM
}
Stat_t;

// 命令类型
typedef struct
{
	uint8_t Cmd[CMD_MAX_SIZE];
	uint8_t CmdSize;
}
Cmd_t;

// 显存
static uint8_t Gram[GRAM_SIZE] = {0};
// 命令帧
static volatile uint8_t CmdFrame[CMD_FRAME_MAX_SIZE] = {0};
// 显存帧
static volatile uint8_t GramFrame[GRAM_FRAME_SIZE] = {0};
// 状态
static volatile Stat_t Stat = STAT_IDLE;
// 初始化命令表
static const Cmd_t InitCmds[] = {
		[0] = {.Cmd = {0xAE}, .CmdSize = 1},
		[1] = {.Cmd = {0xD5, 0x80}, .CmdSize = 2},
		[2] = {.Cmd = {0xA8, 0x3F}, .CmdSize = 2},
		[3] = {.Cmd = {0xD3, 0x00}, .CmdSize = 2},
		[4] = {.Cmd = {0x40}, .CmdSize = 1},
		[5] = {.Cmd = {0x8D, 0x14}, .CmdSize = 2},
		[6] = {.Cmd = {0x20, 0x00}, .CmdSize = 2},
		[7] = {.Cmd = {0xA1}, .CmdSize = 1},
		[8] = {.Cmd = {0xC8}, .CmdSize = 1},
		[9] = {.Cmd = {0xDA, 0x12}, .CmdSize = 2},
		[10] = {.Cmd = {0x81, 0xCF}, .CmdSize = 2},
		[11] = {.Cmd = {0xD9, 0xF1}, .CmdSize = 2},
		[12] = {.Cmd = {0xDB, 0x40}, .CmdSize = 2},
		[13] = {.Cmd = {0xA4}, .CmdSize = 1},
		[14] = {.Cmd = {0xA6}, .CmdSize = 1},
		[15] = {.Cmd = {0x2E}, .CmdSize = 1}
};

// 发送完成回调
void COMPONENTS_OLED_MasterTxCpltCallback(I2C_HandleTypeDef * hi2c)
{
	UNUSED(hi2c);
 	Stat = STAT_IDLE;
}

// 发送出错回调
void COMPONENTS_OLED_MasterErrorCallback(I2C_HandleTypeDef * hi2c)
{
	UNUSED(hi2c);
	Stat = STAT_IDLE;
}

// 发送命令
static COMPONENTS_OLED_Ret_t TxCmd(const uint8_t * pCmd, uint8_t CmdSize)
{
	if(CmdSize > CMD_MAX_SIZE) return COMPONENTS_OLED_RET_ERROR;
	if(Stat != STAT_IDLE) return COMPONENTS_OLED_RET_BUSY;

	// 准备命令帧
	memcpy((void *)(CmdFrame + 1), (const void *)pCmd, CmdSize);

	// 更新状态
	Stat = STAT_TX_CMD;
	// 发送命令帧
	if(HAL_I2C_Master_Transmit_IT(&hi2c1, ADDRESS, (uint8_t *)CmdFrame, (CmdSize + 1)) != HAL_OK)
	{
		// 恢复状态
		Stat = STAT_IDLE;
		// 返回错误
		return COMPONENTS_OLED_RET_ERROR;
	}
	// 返回成功
	return COMPONENTS_OLED_RET_OK;
}

// 发送显存
static COMPONENTS_OLED_Ret_t TxGram(uint8_t * pGram)
{
	if(Stat != STAT_IDLE) return COMPONENTS_OLED_RET_BUSY;

	// 准备显存帧
	memcpy((void *)(GramFrame + 1), (const void *)pGram, GRAM_SIZE);

	// 更新状态
	Stat = STAT_TX_GRAM;
	// 发送数据
	if(HAL_I2C_Master_Transmit_DMA(&hi2c1, ADDRESS, (uint8_t *)GramFrame, GRAM_FRAME_SIZE) != HAL_OK)
	{
		// 恢复状态
		Stat = STAT_IDLE;
		return COMPONENTS_OLED_RET_ERROR;
	}

	return COMPONENTS_OLED_RET_OK;
}

// 超时等待发送完成
static COMPONENTS_OLED_Ret_t WaitTxCplt(void)
{
	uint32_t StartT = HAL_GetTick();

	while(Stat != STAT_IDLE) if(HAL_GetTick() - StartT > TIMEOUT_MS)
	{
		Stat = STAT_IDLE;
		return COMPONENTS_OLED_RET_TIMEOUT;
	}

	return COMPONENTS_OLED_RET_OK;
}

//清显存
static void ClearGram(void)
{
	memset((void *)&Gram, 0, GRAM_SIZE);
}

// 设置显存像素
static COMPONENTS_OLED_Ret_t SetGramPixel(int16_t X, int16_t Y, COMPONENTS_OLED_PixelStat_t PixelStat)
{
	if(X < GRAM_PIXEL_MIN_X || X > GRAM_PIXEL_MAX_X ||
		 Y < GRAM_PIXEL_MIN_Y || Y > GRAM_PIXEL_MAX_Y) return COMPONENTS_OLED_RET_OVERFLOW;
	if(PixelStat >= COMPONENTS_OLED_PIXEL_STAT_EDGE)return COMPONENTS_OLED_RET_ERROR;

	// 列索引
	uint16_t ColumnIndex = X;
	// 页索引
	uint8_t PageIndex = Y / PAGE_SIZE;
	// 位索引
	uint8_t BitIndex = Y % PAGE_SIZE;
	// 页地址
	uint8_t * pPage = (Gram + (PageIndex * RESOLUTION_WIDTH + ColumnIndex));

	if(PixelStat == COMPONENTS_OLED_PIXEL_STAT_ON) *pPage |= (uint8_t)(1 << BitIndex);
	else *pPage &= (uint8_t)(~(1 << BitIndex));

	return COMPONENTS_OLED_RET_OK;
}

// 获取字形
static const tImage * GetWordImage(long int Word, uint16_t Size)
{
	// 字库
	const tFont * pFont;

	// 匹配大小
	switch(Size)
	{
#if FONT_SIZE_8
	case 8: pFont = (Word < 0x80 ? &FontSize8En : &FontSize8Cn); break;
#endif
#if FONT_SIZE_12
	case 12: pFont = (Word < 0x80 ? &FontSize12En : &FontSize12Cn); break;
#endif
#if FONT_SIZE_16
	case 16: pFont = (Word < 0x80 ? &FontSize16En : &FontSize16Cn); break;
#endif
#if FONT_SIZE_24
	case 24: pFont = (Word < 0x80 ? &FontSize24En : &FontSize24Cn); break;
#endif
#if FONT_SIZE_32
	case 32: pFont = (Word < 0x80 ? &FontSize32En : &FontSize32Cn); break;
#endif
#if FONT_SIZE_40
	case 40: pFont = (Word < 0x80 ? &FontSize40En : &FontSize40Cn); break;
#endif
#if FONT_SIZE_48
	case 48: pFont = (Word < 0x80 ? &FontSize48En : &FontSize48Cn); break;
#endif
#if FONT_SIZE_64
	case 64: pFont = (Word < 0x80 ? &FontSize64En : &FontSize64Cn); break;
#endif
	default: return NULL;
	}

	// 遍历字库, 如果字码配对, 返回字
	for(int i = 0; i < pFont->length; i ++) if(pFont->chars[i].code == Word) return pFont->chars[i].image;

	// 无配对返回空
	return NULL;
}

/****************************************** 底层 开始 ******************************************/

// OLED刷新屏幕
COMPONENTS_OLED_Ret_t COMPONENTS_OLED_Refresh(void)
{
	if(memcmp((const void *)Gram, (const void *)(GramFrame + 1), GRAM_SIZE) == 0) return COMPONENTS_OLED_RET_OK;

	// 返回值
	COMPONENTS_OLED_Ret_t Ret = COMPONENTS_OLED_RET_OK;

	Ret = TxGram((uint8_t *)Gram);
	if(Ret != COMPONENTS_OLED_RET_OK) return Ret;

	Ret = WaitTxCplt();
	if(Ret != COMPONENTS_OLED_RET_OK) return Ret;

	return COMPONENTS_OLED_RET_OK;
}

// OLED清屏
COMPONENTS_OLED_Ret_t COMPONENTS_OLED_Clear(void)
{
	ClearGram();
	return COMPONENTS_OLED_Refresh();
}

// OLED初始化
COMPONENTS_OLED_Ret_t COMPONENTS_OLED_Init(void)
{
	// 返回值
	COMPONENTS_OLED_Ret_t Ret = COMPONENTS_OLED_RET_OK;

	// 初始化帧
	GramFrame[0] = CTRL_BYTE_GRAM;
	CmdFrame[0]  = CTRL_BYTE_CMD;

	// 命令个数
	uint8_t CmdCnt = sizeof(InitCmds) / sizeof(InitCmds[0]);
	// 显示命令
	Cmd_t DisplayCmd = {.Cmd = {0xAF}, .CmdSize = 1};

	// 发送初始化命令
	for(uint8_t i = 0; i < CmdCnt; i ++)
	{
		Ret = TxCmd(InitCmds[i].Cmd, InitCmds[i].CmdSize);
		if(Ret != COMPONENTS_OLED_RET_OK) return Ret;

		Ret = WaitTxCplt();
		if(Ret != COMPONENTS_OLED_RET_OK) return Ret;
	}

	// 上电时控制器 GDDRAM 是随机值, 而影子缓冲是 0; 直接 Clear 会被 memcmp 短路
	memset((void *)(GramFrame + 1), 0xFF, GRAM_SIZE);
	// 清屏
	COMPONENTS_OLED_Clear();
	// 发送显示命令
	Ret = TxCmd(DisplayCmd.Cmd, DisplayCmd.CmdSize);
	if(Ret != COMPONENTS_OLED_RET_OK) return Ret;
	// 等待命令成功发送
	Ret = WaitTxCplt();
	if(Ret != COMPONENTS_OLED_RET_OK) return Ret;

	return COMPONENTS_OLED_RET_OK;
}

/****************************************** 底层 结束 ******************************************/
/****************************************** 画形 开始 ******************************************/

// OLED填充矩形
COMPONENTS_OLED_Ret_t COMPONENTS_OLED_FillRect(int16_t StartX, int16_t StartY, int16_t Width, int16_t Height, COMPONENTS_OLED_PixelStat_t PixelStat)
{
	if(Width <= 0 || Height <= 0) return COMPONENTS_OLED_RET_OK;
	if(PixelStat >= COMPONENTS_OLED_PIXEL_STAT_EDGE)return COMPONENTS_OLED_RET_ERROR;

	// 左上点
	int16_t X0 = StartX;
	int16_t Y0 = StartY;
	// 右下点
	int16_t X1 = StartX + Width  - 1;
	int16_t Y1 = StartY + Height - 1;

	// 完全出界
	if(X1 < GRAM_PIXEL_MIN_X || X0 > GRAM_PIXEL_MAX_X ||
		 Y1 < GRAM_PIXEL_MIN_Y || Y0 > GRAM_PIXEL_MAX_Y) return COMPONENTS_OLED_RET_OK;

	// 部分出界, 裁剪
	if(X0 < GRAM_PIXEL_MIN_X) X0 = GRAM_PIXEL_MIN_X;
	if(Y0 < GRAM_PIXEL_MIN_Y) Y0 = GRAM_PIXEL_MIN_Y;
	if(X1 > GRAM_PIXEL_MAX_X) X1 = GRAM_PIXEL_MAX_X;
	if(Y1 > GRAM_PIXEL_MAX_Y) Y1 = GRAM_PIXEL_MAX_Y;

	// 更新为裁剪后的结果
	StartX = X0;
	StartY = Y0;
	Width  = X1 - X0 + 1;
	Height = Y1 - Y0 + 1;

	// 终点Y坐标
	int16_t EndY = StartY + Height - 1;

	// 开始页坐标
	int8_t StartP = StartY / PAGE_SIZE;
	// 结束页坐标
	int8_t EndP = EndY / PAGE_SIZE;

	// 页行遍历
	for(int8_t P = StartP; P <= EndP; P ++)
	{
		// 本级页首行
		int8_t PageFirstY = P * PAGE_SIZE;
		// 本级页末行
		int8_t PageLastY = PageFirstY + PAGE_SIZE - 1;

		// 开始Y坐标：页首行与矩形首行取大
		int8_t PStartY = MAX(PageFirstY, StartY);
		// 结束Y坐标：页末行与矩形末行取小
		int8_t PEndY = MIN(PageLastY, EndY);

		// 页掩码
		uint8_t Mask = (uint8_t)((0xFF << (PStartY % PAGE_SIZE)) & (0xFF >> ((PAGE_SIZE - 1) - (PEndY % PAGE_SIZE))));
		// 页行
		uint8_t * pPageLine = Gram + (P * RESOLUTION_WIDTH + StartX);

		// 当前页被矩形整页覆盖
		if(Mask == 0xFF)
		{
			// 填充页
			uint8_t FillPage = (PixelStat == COMPONENTS_OLED_PIXEL_STAT_ON ? 0xFF : 0x00);
			// 填充页行
			memset((void *)pPageLine, FillPage, Width);
		}
		// 当前页只被矩形覆盖一部分
		else for(int16_t Offset = 0; Offset < Width; Offset ++)
		{
			// 当前页
			uint8_t * pPage = pPageLine + Offset;

			// 亮
			if(PixelStat == COMPONENTS_OLED_PIXEL_STAT_ON) *pPage |= Mask;
			// 灭
			else *pPage &= (uint8_t)(~Mask);
		}
	}

	return COMPONENTS_OLED_RET_OK;
}

// OLED填充水平线
COMPONENTS_OLED_Ret_t COMPONENTS_OLED_FillHorizontalLine(int16_t StartX, int16_t StartY, int16_t Length, COMPONENTS_OLED_PixelStat_t PixelStat)
{
	if(PixelStat >= COMPONENTS_OLED_PIXEL_STAT_EDGE)return COMPONENTS_OLED_RET_ERROR;

	return COMPONENTS_OLED_FillRect(StartX, StartY, Length, 1, PixelStat);
}

// OLED填充垂直线
COMPONENTS_OLED_Ret_t COMPONENTS_OLED_FillVerticalLine (int16_t StartX, int16_t StartY, int16_t Length, COMPONENTS_OLED_PixelStat_t PixelStat)
{
	if(PixelStat >= COMPONENTS_OLED_PIXEL_STAT_EDGE)return COMPONENTS_OLED_RET_ERROR;

	return COMPONENTS_OLED_FillRect(StartX, StartY, 1, Length, PixelStat);
}

// OLED绘制空心矩形
COMPONENTS_OLED_Ret_t COMPONENTS_OLED_DrawEmptyRect(int16_t StartX, int16_t StartY, int16_t Width, int16_t Height, COMPONENTS_OLED_PixelStat_t PixelStat)
{
	if(PixelStat >= COMPONENTS_OLED_PIXEL_STAT_EDGE)return COMPONENTS_OLED_RET_ERROR;

	// 终点X坐标
	int16_t EndX = StartX + Width - 1;
	// 终点Y坐标
	int16_t EndY = StartY + Height - 1;

	COMPONENTS_OLED_FillHorizontalLine(StartX, StartY, Width, PixelStat);
	COMPONENTS_OLED_FillVerticalLine(EndX, StartY, Height, PixelStat);
	COMPONENTS_OLED_FillHorizontalLine(StartX, EndY, Width, PixelStat);
	COMPONENTS_OLED_FillVerticalLine(StartX, StartY, Height, PixelStat);

	return COMPONENTS_OLED_RET_OK;
}

/****************************************** 画图 结束 ******************************************/
/****************************************** 画图 开始 ******************************************/

COMPONENTS_OLED_Ret_t COMPONENTS_OLED_DrawImage(
	int16_t StartX, int16_t StartY,
	const tImage * pImage,
	COMPONENTS_OLED_PixelStat_t PixelStat,
	COMPONENTS_OLED_Cover_t Cover)
{
	// 查无此图
	if(pImage == NULL) return COMPONENTS_OLED_RET_UNKNOW;

	// 宽
	uint16_t Width = pImage->width;
	// 高
	uint16_t Height = pImage->height;
	// 结束X坐标
	int16_t EndX = StartX + Width - 1;
	// 结束y坐标
	int16_t EndY = StartY + Height - 1;

	// 数据地址
	const uint8_t * pData = pImage->data;
	// 返回值
	COMPONENTS_OLED_Ret_t Ret = COMPONENTS_OLED_RET_OK;

	// 覆盖
	if(Cover == COMPONENTS_OLED_COVER_ON)
	{
		COMPONENTS_OLED_FillRect(StartX, StartY, Width, Height, (PixelStat == COMPONENTS_OLED_PIXEL_STAT_ON ? COMPONENTS_OLED_PIXEL_STAT_OFF : COMPONENTS_OLED_PIXEL_STAT_ON));
	}
	// 遍历像素
	for(int16_t X = StartX; X <= EndX; X ++) for(int16_t Y = StartY; Y <= EndY; Y ++)
	{
		uint16_t ColumnIndex = X - StartX;
		uint16_t RowIndex    = Y - StartY;

		// 位流位置: 列优先, 每列 Height 位
		uint32_t BitPos = (uint32_t)ColumnIndex * Height + RowIndex;
		// 所在字节
		uint8_t Data = pData[BitPos >> 3];
		// 字节内位号: 高位在前
		uint8_t Bit  = (Data >> (7 - (BitPos & 0x07))) & 0x01;

		if(Bit == 1)
		{
			Ret = COMPONENTS_OLED_FillRect(X, Y, 1, 1, PixelStat);
			if(Ret != COMPONENTS_OLED_RET_OK) return Ret;
		}
	}

	return COMPONENTS_OLED_RET_OK;
}

/****************************************** 画形 结束 ******************************************/
/****************************************** 画字 开始 ******************************************/

// 绘制字
COMPONENTS_OLED_Ret_t COMPONENTS_OLED_DrawWord(
	int16_t StartX, int16_t StartY,
	uint16_t Word,
	uint16_t Size,
	COMPONENTS_OLED_PixelStat_t PixelStat,
	COMPONENTS_OLED_Cover_t Cover)
{
	// 字形
	const tImage * pImage = GetWordImage(Word, Size);

	// 查无此字
	if(pImage == NULL) return COMPONENTS_OLED_RET_UNKNOW;

	return COMPONENTS_OLED_DrawImage(StartX, StartY, pImage, PixelStat, Cover);
}

// 绘制句
COMPONENTS_OLED_Ret_t COMPONENTS_OLED_DrawSentence(
	int16_t StartX, int16_t StartY,
	const uint8_t * pSentence,
	uint16_t Size,
	COMPONENTS_OLED_PixelStat_t PixelStat,
	COMPONENTS_OLED_Cover_t Cover)
{
	if(pSentence == NULL) return COMPONENTS_OLED_RET_ERROR;

	// 字值
	uint16_t Word = 0x00;
	// 字大小
	uint8_t WordSize = 0;
	// 字宽
	uint8_t WordWidth = 0;
	// 字高
	uint8_t WordHeight = Size;
	// X坐标
	int16_t X = StartX;
	// Y坐标
	int16_t Y = StartY;
	// 返回值
	COMPONENTS_OLED_Ret_t Ret = COMPONENTS_OLED_RET_OK;

	for(const uint8_t * pRaw = pSentence; pRaw != NULL && *pRaw != '\0'; pRaw += WordSize)
	{
		WordSize = APP_PROTOCOL_GbkRaw2Word(pRaw, &Word);

		// 换行/回车保持原逻辑
		if(Word == '\n') { X = StartX; Y += WordHeight; continue; }
		if(Word == '\r') { X = StartX; continue; }

		// 取字形, 用字模真实宽度作为步进(而不是 Size/2)
		const tImage * pImage = GetWordImage(Word, Size);
		if(pImage == NULL) { X += (WordSize == 1 ? Size / 2 : Size); continue; }

		WordWidth = (uint16_t)pImage->width;
		Ret = COMPONENTS_OLED_DrawImage(X, Y, pImage, PixelStat, Cover);
		if(Ret != COMPONENTS_OLED_RET_OK) return Ret;

		X += WordWidth;
	}

	return COMPONENTS_OLED_RET_OK;
}

// 格式化绘制句
COMPONENTS_OLED_Ret_t COMPONENTS_OLED_FomatDrawSentence(
	int16_t StartX, int16_t StartY,
	uint16_t Size,
	COMPONENTS_OLED_PixelStat_t PixelStat,
	COMPONENTS_OLED_Cover_t Cover,
	const char * pFormat, ...)
{
	if(pFormat == NULL) return COMPONENTS_OLED_RET_ERROR;

	// 格式化缓冲区
	char Buf[64];
	// 变参列表
	va_list Args;

	va_start(Args, pFormat);
	int Len = vsnprintf(Buf, sizeof(Buf), pFormat, Args);
	va_end(Args);

	// 格式化失败
	if(Len < 0) return COMPONENTS_OLED_RET_ERROR;

	return COMPONENTS_OLED_DrawSentence(StartX, StartY, (const uint8_t *)Buf, Size, PixelStat, Cover);
}

/****************************************** 画字 结束 ******************************************/
/****************************************** 测试 开始 ******************************************/

// OLED全黑测试
COMPONENTS_OLED_Ret_t COMPONENTS_OLED_AllBlackDemo(void)
{
	ClearGram();
	return COMPONENTS_OLED_Refresh();
}

// OLED全亮测试
COMPONENTS_OLED_Ret_t COMPONENTS_OLED_AllLightDemo(void)
{
	memset((void *)Gram, 0xFF, GRAM_SIZE);
	return COMPONENTS_OLED_Refresh();
}

// OLED五点测试
COMPONENTS_OLED_Ret_t COMPONENTS_OLED_5PointsDemo(void)
{
	ClearGram();
	SetGramPixel(GRAM_PIXEL_MIN_X, GRAM_PIXEL_MIN_Y, COMPONENTS_OLED_PIXEL_STAT_ON);
	SetGramPixel(GRAM_PIXEL_MAX_X, GRAM_PIXEL_MIN_Y, COMPONENTS_OLED_PIXEL_STAT_ON);
	SetGramPixel(GRAM_PIXEL_MIN_X, GRAM_PIXEL_MAX_Y, COMPONENTS_OLED_PIXEL_STAT_ON);
	SetGramPixel(GRAM_PIXEL_MAX_X, GRAM_PIXEL_MAX_Y, COMPONENTS_OLED_PIXEL_STAT_ON);
	SetGramPixel(GRAM_PIXEL_MID_X, GRAM_PIXEL_MID_Y, COMPONENTS_OLED_PIXEL_STAT_ON);
	return COMPONENTS_OLED_Refresh();
}

// OLED空心矩形测试
COMPONENTS_OLED_Ret_t COMPONENTS_OLED_EmptyRectDemo(void)
{
	COMPONENTS_OLED_Ret_t Ret = COMPONENTS_OLED_RET_OK;

	ClearGram();
	Ret = COMPONENTS_OLED_DrawEmptyRect(0, 0, 20, 20, COMPONENTS_OLED_PIXEL_STAT_ON);
	if(Ret != COMPONENTS_OLED_RET_OK) return Ret;
	COMPONENTS_OLED_Refresh();

	return COMPONENTS_OLED_RET_OK;
}

// OLED句测试
COMPONENTS_OLED_Ret_t COMPONENTS_OLED_SentenceDemo(void)
{
	COMPONENTS_OLED_Ret_t Ret = COMPONENTS_OLED_DrawSentence(4, 4, (const uint8_t *)"你好,世界", 8, COMPONENTS_OLED_PIXEL_STAT_ON, COMPONENTS_OLED_COVER_ON);
	COMPONENTS_OLED_Refresh();
	if(Ret != COMPONENTS_OLED_RET_OK) return Ret;

	return COMPONENTS_OLED_RET_OK;
}

// OLED图测试
COMPONENTS_OLED_Ret_t COMPONENTS_OLED_ImageDemo(void)
{
	COMPONENTS_OLED_Ret_t Ret = COMPONENTS_OLED_DrawImage(4, 4, COMPONENTS_OLED_IMAGE_pImageSignature, COMPONENTS_OLED_PIXEL_STAT_ON, COMPONENTS_OLED_COVER_ON);
	if(Ret != COMPONENTS_OLED_RET_OK) return Ret;

	return COMPONENTS_OLED_Refresh();
}

/****************************************** 测试 结束******************************************/
