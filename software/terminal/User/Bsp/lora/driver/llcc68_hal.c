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
// 读操作占位缓冲长度:255字节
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
static llcc68_hal_status_t wait_on_busy(const llcc68_hal_context_t * llcc68_hal_context)
{
	// 已等时间(us)
	uint32_t waited_in_us = 0;

	// 当BUSY引脚为高电平:BUSY中
	while(HAL_GPIO_ReadPin(llcc68_hal_context->busy_port, llcc68_hal_context->busy_pin) == GPIO_PIN_SET)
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
	// 上下文
	const llcc68_hal_context_t * llcc68_hal_context = NULL;
	// hal返回状态
	HAL_StatusTypeDef hal_status = (HAL_OK - 1);
	// llcc68_hal返回状态
	llcc68_hal_status_t llcc68_hal_status = LLCC68_HAL_STATUS_NONE;


	// 转换上下文类型
	llcc68_hal_context = (llcc68_hal_context_t *)context;
	// 等待BUSY结束获取llcc68_hal返回状态
	llcc68_hal_status = wait_on_busy(llcc68_hal_context);
	// 如果llcc68_hal返回状态不是'OK':等待BUSY结束超时
	if(llcc68_hal_status != LLCC68_HAL_STATUS_OK)
	{
		// 返回llcc68_hal状态
		return llcc68_hal_status;
	}
	// 拉低NSS引脚:片选
	HAL_GPIO_WritePin(llcc68_hal_context->nss_port, llcc68_hal_context->nss_pin, GPIO_PIN_RESET);
	// SPI传输指令获取hal状态
	hal_status = HAL_SPI_Transmit(llcc68_hal_context->hspi, command, command_length, SPI_TIMEOUT_MS);
	// 如果传输指令失败
	if(hal_status != HAL_OK)
	{
		// 更新llcc68_hal返回状态为'错误'
		llcc68_hal_status = LLCC68_HAL_STATUS_ERROR;
	}
	// 否则,如果数据大小非0:需要传输数据
	else if(data_length > 0)
	{
		// SPI传输数据获取hal状态
		hal_status = HAL_SPI_Transmit(llcc68_hal_context->hspi, data, data_length, SPI_TIMEOUT_MS);
		// 如果传输数据失败
		if(hal_status != HAL_OK)
		{
			// 更新llcc68_hal返回状态为'错误'
			llcc68_hal_status = LLCC68_HAL_STATUS_ERROR;
		}
	}
	// 否则:指令(数据)传输成功
	else
	{
		// 更新llcc68_hal返回状态为'OK'
		llcc68_hal_status = LLCC68_HAL_STATUS_OK;
	}
	// 拉高NSS引脚:取消片选
	HAL_GPIO_WritePin(llcc68_hal_context->nss_port, llcc68_hal_context->nss_pin, GPIO_PIN_SET);
	// 返回llcc68_hal状态
	return llcc68_hal_status;
}

llcc68_hal_status_t llcc68_hal_read(const void* context,
																		const uint8_t* command, const uint16_t command_length,
                                    uint8_t* data, const uint16_t data_length )
{
	// 上下文
	const llcc68_hal_context_t * llcc68_hal_context = NULL;
	// hal返回状态
	HAL_StatusTypeDef hal_status = (HAL_OK - 1);
	// llcc68_hal返回状态
	llcc68_hal_status_t llcc68_hal_status = LLCC68_HAL_STATUS_NONE;


	// 转换上下文类型
	llcc68_hal_context = (llcc68_hal_context_t *)context;
	// 等待BUSY结束获取llcc68_hal返回状态
	llcc68_hal_status = wait_on_busy(llcc68_hal_context);
	// 如果llcc68_hal返回状态不是'OK':等待BUSY结束超时
	if(llcc68_hal_status != LLCC68_HAL_STATUS_OK)
	{
		// 返回llcc68_hal状态
		return llcc68_hal_status;
	}
	// 拉低NSS引脚:片选
	HAL_GPIO_WritePin(llcc68_hal_context->nss_port, llcc68_hal_context->nss_pin, GPIO_PIN_RESET);
	// 更新llcc68_hal状态为'OK'
	llcc68_hal_status = LLCC68_HAL_STATUS_OK;
	// 传输指令
	hal_status = HAL_SPI_Transmit(llcc68_hal_context->hspi, command, command_length, SPI_TIMEOUT_MS);
	// 如果传输指令失败
	if(hal_status != HAL_OK)
	{
		// 更新llcc68_hal状态为'错误'
		llcc68_hal_status = LLCC68_HAL_STATUS_ERROR;
	}
	// 否则:传输指令成功
	else
	{
		// 初始化数据偏移,单次收发数据大小和待接收数据大小为0, 当数据偏移小于接收数据缓冲大小循环, 且数据偏移自增单次收发数据大小
		for(uint16_t data_offset = 0, rx_tx_data_size = 0, pending_rx_data_size = 0;
				data_offset < data_length;
				data_offset += rx_tx_data_size)
		{
			// 更新待接收数据大小
			pending_rx_data_size = data_length - data_offset;
			// 如果待接收数据大小比读操作占位缓冲长度大
			if(pending_rx_data_size > NOP_SIZE)
			{
				// 更新单次收发数据大小为读操作占位缓冲大小
				rx_tx_data_size = NOP_SIZE;
			}
			// 否则
			else
			{
				// 更新单次收发数据大小为待接收数据大小
				rx_tx_data_size = pending_rx_data_size;
			}
			// 收发(交换)数据:接收数据,发送读操作占位缓冲
			hal_status = HAL_SPI_TransmitReceive(llcc68_hal_context->hspi, nop, (data + data_offset), rx_tx_data_size, SPI_TIMEOUT_MS);
			// 如果收发(交换)数据超时
			if(hal_status != HAL_OK)
			{
				// 更新llcc68_hal状态为'错误'
				llcc68_hal_status = LLCC68_HAL_STATUS_ERROR;
				// 跳出循环
				break;
			}
		}
	}
	// 拉高NSS引脚:取消片选
	HAL_GPIO_WritePin(llcc68_hal_context->nss_port, llcc68_hal_context->nss_pin, GPIO_PIN_SET);
	// 返回llcc68_hal状态
	return llcc68_hal_status;
}

llcc68_hal_status_t llcc68_hal_reset(const void* context)
{
	// 上下文
	const llcc68_hal_context_t * llcc68_hal_context = NULL;
	// llcc68_hal返回状态
	llcc68_hal_status_t llcc68_hal_status = LLCC68_HAL_STATUS_NONE;

	// 转换上下文类型
	llcc68_hal_context = (llcc68_hal_context_t *)context;
	// 拉高NSS引脚:保证取消片选
	HAL_GPIO_WritePin(llcc68_hal_context->nss_port, llcc68_hal_context->nss_pin, GPIO_PIN_SET);
	// 拉低RST引脚一段时间再拉高:开始复位
	HAL_GPIO_WritePin(llcc68_hal_context->rst_port, llcc68_hal_context->rst_pin, GPIO_PIN_RESET);
	BSP_DELAY_Ms(PULSE_MS);
	HAL_GPIO_WritePin(llcc68_hal_context->rst_port, llcc68_hal_context->rst_pin, GPIO_PIN_SET);
	// 等待BUSY结束获取llcc68_hal返回状态:开始复位后NSS会被拉高BUSY, 复位完成后再被拉低BUSY结束
	llcc68_hal_status = wait_on_busy(llcc68_hal_context);
	// 返回llcc68_hal状态
	return llcc68_hal_status;
}

llcc68_hal_status_t llcc68_hal_wakeup(const void* context)
{
	// 上下文
	const llcc68_hal_context_t * llcc68_hal_context = NULL;
	// llcc68_hal返回状态
	llcc68_hal_status_t llcc68_hal_status = LLCC68_HAL_STATUS_NONE;

	// 转换上下文类型
	llcc68_hal_context = (llcc68_hal_context_t *)context;
	// 拉低NSS引脚一段时间再拉高:开始唤醒
	HAL_GPIO_WritePin(llcc68_hal_context->nss_port, llcc68_hal_context->nss_pin, GPIO_PIN_RESET);
	BSP_DELAY_Ms(PULSE_MS);
	HAL_GPIO_WritePin(llcc68_hal_context->nss_port, llcc68_hal_context->nss_pin, GPIO_PIN_SET);
	// 等待BUSY结束获取llcc68_hal返回状态:开始唤醒后NSS高电平BUSY, 唤醒后再被拉低BUSY结束
	llcc68_hal_status = wait_on_busy(llcc68_hal_context);
	// 返回llcc68_hal状态
	return llcc68_hal_status;
}
