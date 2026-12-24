/*
 * bsp_debug.h
 *
 *  Created on: 2026Äê11ÔÂ30ÈÕ
 *      Author: blues
 */

#ifndef __BSP_DEBUG_H__
#define __BSP_DEBUG_H__

#include "main.h"

void BSP_DEBUG_TxCpltCallback(void);
void BSP_DEBUG_RxEventCallback(uint16_t Size);

void BSP_DEBUG_SM(void);

void BSP_DEBUG_ReadyTx(uint8_t * Bytes, uint16_t Size);
uint16_t BSP_DEBUG_TryRx(uint8_t * Bytes);

#endif /* __BSP_DEBUG_H__ */
