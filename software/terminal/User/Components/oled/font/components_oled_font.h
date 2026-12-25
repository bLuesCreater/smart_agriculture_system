/*
 * components_oled_font.h
 *
 *  Created on: 2026年12月3日
 *      Author: blues
 */

#ifndef __COMPONENTS_OLED_FONT_H__
#define __COMPONENTS_OLED_FONT_H__

#define FONT_SIZE_8		  0   // 0 / 8，字体高度8
#define FONT_SIZE_12		0   // 0 / 8，字体高度8
#define	FONT_SIZE_16    16   // 0 / 16，字体高度16
#define	FONT_SIZE_24    0   // 0 / 24，字体高度24
#define	FONT_SIZE_32    0   // 0 / 32，字体高度32
#define	FONT_SIZE_40    0   // 0 / 40，字体高度40
#define	FONT_SIZE_48    0   // 0 / 48，字体高度48
#define	FONT_SIZE_64    0   // 0 / 64，字体高度64

#include <components_oled_image.h>

 // 字类型
 typedef struct
 {
	 long int code; 					///< 值
	 const tImage *image;			///< 图
	 const int image_left;
	 const int image_top;
	 const int char_width;		///< 宽
	 const int char_height;		///< 高
 }
 tChar;

 // 字库类型
 typedef struct
 {
	 int length; 				 	///< 大小
	 const tChar *chars;	///< 起点地址
 }
 tFont;

/**************************************** 8点阵************************************/
#if FONT_SIZE_8
extern const tFont FontSize8En;
extern const tFont FontSize8Cn;
#endif

/****************************************16点阵************************************/
#if FONT_SIZE_12
extern const tFont FontSize12En;
extern const tFont FontSize12Cn;
#endif

/****************************************16点阵************************************/
#if FONT_SIZE_16
extern const tFont FontSize16En;
extern const tFont FontSize16Cn;
#endif

/***************************************24点阵************************************/
#if FONT_SIZE_24
extern const tFont FontSize24En;
extern const tFont FontSize24Cn;
#endif

/****************************************32点阵************************************/
#if FONT_SIZE_32
#endif

/****************************************40点阵************************************/
#if FONT_SIZE_40
#endif

/****************************************48点阵************************************/
#if FONT_SIZE_48
#endif

/****************************************64点阵************************************/
#if FONT_SIZE_64
#endif

#endif /* __COMPONENTS_OLED_FONT_H__ */
