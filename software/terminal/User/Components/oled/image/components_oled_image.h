/*
 * components_oled_Image.h
 *
 *  Created on: 2026年12月3日
 *      Author: blues
 */

#ifndef __COMPONENTS_OLED_IMAGE_H__
#define __COMPONENTS_OLED_IMAGE_H__

#include <stdint.h>

// 图类型
 typedef struct
 {
	 const uint8_t *data; 	///< 点阵数据
	 uint16_t width;				///< 宽
	 uint16_t height;				///< 高
	 uint16_t dataSize;			///< 点阵数据大小
 }
 tImage;

 extern const tImage * COMPONENTS_OLED_IMAGE_pImageDemo;
 extern const tImage * COMPONENTS_OLED_IMAGE_pImageSignature;

#endif /* __COMPONENTS_OLED_IMAGE_H__ */
