/**
 * @file      llcc68_hal.c
 *
 * @brief     适用于 LLCC68 的硬件抽象层（HAL）实现
 */

/*
 * -----------------------------------------------------------------------------
 * --- 依赖 --------------------------------------------------------------------
 */

#include "bsp_delay.h"

#include "llcc68_hal.h"

/*
 * -----------------------------------------------------------------------------
 * --- 私有宏 ------------------------------------------------------------------
 */

// BUSY等待上限(us)
#define BUSY_TIMEOUT_US 		(2 * 10000UL)
// BUSY轮询步进时间(us)
#define BUSY_POLL_STEP_US 	(1 * 10UL)
// 单次SPI事务超时(ms)
#define SPI_TIMEOUT_MS 			(1 * 10UL)
// 复位/唤醒脉冲宽度(ms)
#define PULSE_MS 						(1 * 1UL)
// 读操作占位缓冲长度
#define NOP_SIZE 						(0xFFUL)

/*
 * -----------------------------------------------------------------------------
 * --- 私有变量 ----------------------------------------------------------------
 */

// 读数据时MOSI上的占位字节源
static uint8_t nop[NOP_SIZE] = {LLCC68_NOP};

/*
 * -----------------------------------------------------------------------------
 * --- 私有函数定义 ------------------------------------------------------------
 */

// 等待BUSY引脚拉低
static llcc68_hal_status_t wait_on_busy(const llcc68_hal_context_t * hal_context)
{
	// 已等时间(us)
	uint32_t waited_in_us = 0;

	// 当BUSY引脚为高电平:BUSY中
	while(HAL_GPIO_ReadPin(hal_context->busy_port, hal_context->busy_pin) == GPIO_PIN_SET)
	{
		// 如果已等时间大于BUSY等待上限: 等待超时
		if(waited_in_us >= BUSY_TIMEOUT_US)
		{
			// 返回'错误'
			return LLCC68_HAL_STATUS_ERROR;
		}
		// 延迟BUSY轮询步进时间
		BSP_DELAY_Us(BUSY_POLL_STEP_US);
		// 已等时间递增BUSY轮询步进时间
		waited_in_us += BUSY_POLL_STEP_US;
	}
	// BUSY引脚为低电平:BUSY结束
	// 返回'OK'
	return LLCC68_HAL_STATUS_OK;
}

/*
 * -----------------------------------------------------------------------------
 * --- 公共函数定义 ------------------------------------------------------------
 */

// 无线电数据传输 - 写入
llcc68_hal_status_t llcc68_hal_write(const void* context,
																		 const uint8_t* command, const uint16_t command_length,
                                     const uint8_t* data, const uint16_t data_length )
{
	// 上下文:类型转换获取
	const llcc68_hal_context_t * hal_context = (llcc68_hal_context_t *)context;
	// 返回状态:等待BUSY结束获取
	llcc68_hal_status_t hal_status = wait_on_busy(hal_context);

	// 如果返回状态不是'OK'
	if(hal_status != LLCC68_HAL_STATUS_OK)
	{
		return hal_status;
	}
	// 拉低NSS引脚:片选
	HAL_GPIO_WritePin(hal_context->nss_port, hal_context->nss_pin, GPIO_PIN_RESET);
	// SPI传输指令,如果失败
	if(HAL_SPI_Transmit(hal_context->hspi, command, command_length, SPI_TIMEOUT_MS) != HAL_OK)
	{
		hal_status = LLCC68_HAL_STATUS_ERROR;
	}
	// 否则,如果数据大小大于0,SPI传输数据,如果传输失败
	else if((data_length > 0) && (HAL_SPI_Transmit(hal_context->hspi, data, data_length, SPI_TIMEOUT_MS) != HAL_OK))
	{
		hal_status = LLCC68_HAL_STATUS_ERROR;
	}
	// 否则
	else
	{
		hal_status = LLCC68_HAL_STATUS_OK;
	}
	// 拉高NSS引脚:取消片选
	HAL_GPIO_WritePin(hal_context->nss_port, hal_context->nss_pin, GPIO_PIN_SET);
	// 返回返回状态
	return hal_status;
}

llcc68_hal_status_t llcc68_hal_read(const void* context,
																		const uint8_t* command, const uint16_t command_length,
                                    uint8_t* data, const uint16_t data_length )
{

}

llcc68_hal_status_t llcc68_hal_reset(const void* context)
{

}

llcc68_hal_status_t llcc68_hal_wakeup(const void* context)
{

}
