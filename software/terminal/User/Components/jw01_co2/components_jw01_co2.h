/*
 * components_jw01_co2.h
 *
 *  Created on: 2026年11月30日
 *      Author: blues
 */

#ifndef __COMPONENTS_JW01_CO2_H__
#define __COMPONENTS_JW01_CO2_H__

#include "main.h"

// 返回类型
typedef enum
{
	COMPONENTS_JW01_CO2_RET_OK,
	COMPONENTS_JW01_CO2_RET_UNREADY,
	COMPONENTS_JW01_CO2_RET_NO_RAW,
}
COMPONENTS_JW01_CO2_RET_t;

// CO2浓度类型
typedef
uint16_t
COMPONENTS_JW01_CO2_CO2Concentration_t;

void COMPONENTS_JW01_CO2_RxEventCallback(uint16_t Size);

void COMPONENTS_JW01_CO2_SM(void);

COMPONENTS_JW01_CO2_RET_t COMPONENTS_JW01_CO2_GetCO2Concentration(COMPONENTS_JW01_CO2_CO2Concentration_t * pCO2Concentration);

#endif /* __COMPONENTS_JW01_CO2_H__ */
