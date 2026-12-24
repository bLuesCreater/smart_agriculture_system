/*
 * common_protocol.c
 *
 *  Created on: 2026年12月4日
 *      Author: blues
 */

#include "app_protocol.h"

// GBK原始数据转字值
uint8_t APP_PROTOCOL_GbkRaw2Word(const uint8_t * pRaw, uint16_t * pWord)
{
	// 半角: En
	if(*pRaw < 0x80)
	{
		*pWord = *pRaw;
		return 1;
	}
	// 全角: Zn
	else
	{
		*pWord = (((uint16_t)pRaw[0] << 8) | pRaw[1]);
		return 2;
	}
}
