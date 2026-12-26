/*
 * bsp_lora.c
 *
 *  Created on: 2026年12月17日
 *      Author: blues
 */

#include "bsp_lora.h"
#include "bsp_delay.h"

#include "llcc68.h"

#include "llcc68_hal.h"

#include "spi.h"

#include <string.h>
#include <stdarg.h>
#include <stdio.h>


// 射频参数
#define FREQ_HZ 									(470 * 100 * 10000UL) 	///< 中心频点:470MHz
#define TX_PWR_DBM 								22 											///< 发射功率
#define TX_TIMEOUT_MS 						1000										///< 发送超时值
#define PREAMBLE_SYMB 						8 											///< 前导码长度(符号)
#define TX_BASE_ADDR 							(0x00)									///< 发送缓冲基址
#define RX_BASE_ADDR 							(0x00)									///< 接收缓冲基址
#define TRY_EXTI_HANDLE_CNT_MAX 	3												///< 尝试处理外部中断次数上限


// HAL上下文
static llcc68_hal_context_t HalContext = {
	.hspi = &hspi1,
	.nss_port = LORA_NSS_GPIO_Port, .nss_pin = LORA_NSS_Pin,
	.rst_port = LORA_RESET_GPIO_Port, .rst_pin = LORA_RESET_Pin,
	.busy_port = LORA_BUSY_GPIO_Port, .busy_pin = LORA_BUSY_Pin,
	.dio1_port = LORA_DIO1_GPIO_Port, .dio1_pin = LORA_DIO1_Pin
};
// 上下文
static const void * pContext = &HalContext;
// 状态
static volatile BSP_LORA_Stat_t Stat = BSP_LORA_STAT_NONE;
// 外部中断标志
static volatile uint8_t ExtiFlag = 0;
// 外部中断尝试处理次数
static volatile uint8_t TryExtiHandleCnt = 0;
// 收发缓冲区
static uint8_t TxBuf[BSP_LORA_PACKET_SIZE_MAX] = {0};
static uint8_t TxSize = 0;
static uint8_t RxBuf[BSP_LORA_PACKET_SIZE_MAX] = {0};
static uint8_t RxSize = 0;
// 功率放大器配置参数
static const llcc68_pa_cfg_params_t PaCfgParams = {
	.pa_duty_cycle = 0x04,
	.hp_max = 0x07,
	.device_sel = 0x00,
	.pa_lut = 0x01,
};
// LORA调制参数
static llcc68_mod_params_lora_t ModParamsLora = {
	.sf = LLCC68_LORA_SF9,
	.bw = LLCC68_LORA_BW_125,
	.cr = LLCC68_LORA_CR_4_5,
	.ldro = 0,
};


// 空闲处理
static BSP_LORA_Ret_t IdleHandle(void)
{
	// 更新状态:接收
	Stat = BSP_LORA_STAT_RX_START;
	// 返回'OK'
	return BSP_LORA_RET_OK;
}

// 开始传输
static BSP_LORA_Ret_t StartTx(void)
{
	// 返回状态
	llcc68_status_t llcc68_status = LLCC68_STATUS_UNKNOWN_VALUE;
	// LORA包参数
	llcc68_pkt_params_lora_t PktParamsLora = {0};

	// 设置待机模式
	llcc68_status = llcc68_set_standby(pContext, LLCC68_STANDBY_CFG_RC);
	// 如果设置待机模式失败
	if(llcc68_status != LLCC68_STATUS_OK)
	{
		// 重置传输大小
		TxSize = 0;
		// 更新状态:空闲
		Stat = BSP_LORA_STAT_IDLE;
		// 返回
		return BSP_LORA_RET_ERROR_PROCESS_FUNC_SET_STANDBY;
	}
	// 初始化LORA包参数
	PktParamsLora.preamble_len_in_symb = PREAMBLE_SYMB;
	PktParamsLora.header_type = LLCC68_LORA_PKT_EXPLICIT;
	PktParamsLora.pld_len_in_bytes = TxSize;
	PktParamsLora.crc_is_on = true;
	PktParamsLora.invert_iq_is_on = false;
	// 设置LORA包参数
	llcc68_status = llcc68_set_lora_pkt_params(pContext, &PktParamsLora);
	// 如果设置LORA包参数失败
	if(llcc68_status != LLCC68_STATUS_OK)
	{
		// 重置传输大小
		TxSize = 0;
		// 更新状态:空闲
		Stat = BSP_LORA_STAT_IDLE;
		// 返回
		return BSP_LORA_RET_ERROR_PROCESS_FUNC_SET_LORA_PKT_PARAMS;
	}
	// 向射频发送缓冲区存储空间写入数据
	llcc68_status = llcc68_write_buffer(pContext, TX_BASE_ADDR, TxBuf, TxSize);
	// 如果写入失败
	if(llcc68_status != LLCC68_STATUS_OK)
	{
		// 重置传输大小
		TxSize = 0;
		// 更新状态:空闲
		Stat = BSP_LORA_STAT_IDLE;
		// 返回
		return BSP_LORA_RET_ERROR_PROCESS_FUNC_WRITE_BUFFER;
	}
	// 设置传输
	llcc68_status = llcc68_set_tx(pContext, TX_TIMEOUT_MS);
	// 如果设置失败
	if(llcc68_status != LLCC68_STATUS_OK)
	{
		// 重置传输大小
		TxSize = 0;
		// 更新状态:空闲
		Stat = BSP_LORA_STAT_IDLE;
		// 返回
		return BSP_LORA_RET_ERROR_PROCESS_FUNC_SET_TX;
	}
	// 更新状态:正在传输
	Stat = BSP_LORA_STAT_TX_ING;
	// 返回'OK'
	return BSP_LORA_RET_OK;
}

// 传输中处理
static BSP_LORA_Ret_t TxingHandle(void)
{
	return BSP_LORA_RET_OK;
}

// 传输完成处理
static BSP_LORA_Ret_t TxDoneHandle(void)
{
	// 重置传输大小
	TxSize = 0;
	// 更新状态:空闲
	Stat = BSP_LORA_STAT_IDLE;
	// 返回OK
	return BSP_LORA_RET_OK;
}

// 传输超时处理
static BSP_LORA_Ret_t TxTimeoutHandle(void)
{
	// 重置传输大小
	TxSize = 0;
	// 更新状态:空闲
	Stat = BSP_LORA_STAT_IDLE;
	// 返回OK
	return BSP_LORA_RET_OK;
}

// 开始接收
 static BSP_LORA_Ret_t StartRx(void)
{
	// 返回状态
	llcc68_status_t llcc68_status = LLCC68_STATUS_UNKNOWN_VALUE;

	// 配置使接收超时停止的事件
	llcc68_status = llcc68_set_rx_with_timeout_in_rtc_step(pContext, LLCC68_MAX_TIMEOUT_IN_RTC_STEP);
	if(llcc68_status != LLCC68_STATUS_OK)
	{
		// 更新状态
		Stat = BSP_LORA_STAT_IDLE;
		// 返回'错误'
		return BSP_LORA_RET_ERROR_PROCESS_FUNC_SET_RX_WITH_TIMEOUT_IN_RTC_STEP;
	}
	// 更新状态:正在接收
	Stat = BSP_LORA_STAT_RX_ING;
	// 返回'OK'
	return BSP_LORA_RET_OK;
}

// 接收中处理
static BSP_LORA_Ret_t RxingHandle(void)
{
	return BSP_LORA_RET_OK;
}

// 接收完成处理
static BSP_LORA_Ret_t RxDoneHandle(void)
{
	// llcc68返回状态
	llcc68_status_t llcc68_status = LLCC68_STATUS_UNKNOWN_VALUE;
	// 接收缓冲区状态
	llcc68_rx_buffer_status_t RxBufferStatus = {0};
	// 返回值
	BSP_LORA_Ret_t Ret = BSP_LORA_RET_NONE;

	// 获取接收缓冲区状态
	llcc68_status = llcc68_get_rx_buffer_status(pContext, &RxBufferStatus);
	// 如果获取接收缓冲区状态失败
	if(llcc68_status != LLCC68_STATUS_OK)
	{
		// 更新返回值
		Ret =  BSP_LORA_RET_ERROR_PROCESS_FUNC_GET_RX_BUFFER_STATUS;
	}
	// 否则
	else
	{
		// 从射频接收缓冲区存储空间读取数据
		llcc68_status = llcc68_read_buffer(pContext, RxBufferStatus.buffer_start_pointer, RxBuf, RxBufferStatus.pld_len_in_bytes);
		// 如果读取失败
		if(llcc68_status != LLCC68_STATUS_OK)
		{
			Ret = BSP_LORA_RET_ERROR_PROCESS_FUNC_READ_BUFFER;
		}
		// 否则
		else
		{
			// 更新接收大小
			RxSize = RxBufferStatus.pld_len_in_bytes;
			// 更新返回值
			Ret =  BSP_LORA_RET_OK;
		}
	}
	// 更新状态:空闲
	Stat = BSP_LORA_STAT_IDLE;
	// 返回返回值
	return Ret;
}

// 中断处理
static BSP_LORA_Ret_t ExtiHandle()
{
	// 中断请求掩码
	llcc68_irq_mask_t IrqMask = LLCC68_IRQ_NONE;
	// 返回状态
	llcc68_status_t llcc68_status = LLCC68_STATUS_UNKNOWN_VALUE;

	// 获取中断请求掩码
	llcc68_status = llcc68_get_and_clear_irq_status(pContext, &IrqMask);
	// 如果获取中断请求掩码失败
	if(llcc68_status != LLCC68_STATUS_OK)
	{
		// 外部中断尝试处理次数增加
		TryExtiHandleCnt ++;
		// 如果外部中断尝试处理次数超过上限
		if(TryExtiHandleCnt >= TRY_EXTI_HANDLE_CNT_MAX)
		{
			// 更新状态:初始化
			Stat = BSP_LORA_STAT_INIT;
			// 消费外部中断标志
			ExtiFlag = 0;
			// 外部中断尝试处理次数清零
			TryExtiHandleCnt = 0;
		}
		// 返回错误值
		return BSP_LORA_RET_ERROR_PROCESS_FUNC_GET_AND_CLEAR_IRQ_STATUS;
	}
	// 如果传输完成
	if(((IrqMask & LLCC68_IRQ_TX_DONE) != 0) && (Stat == BSP_LORA_STAT_TX_ING))
	{
		// 更新状态:传输完成
		Stat = BSP_LORA_STAT_TX_DONE;
	}
	// 否则,如果传输超时
	else if(((IrqMask & LLCC68_IRQ_TIMEOUT) != 0) && (Stat == BSP_LORA_STAT_TX_ING))
	{
		// 更新状态:传输超时
		Stat = BSP_LORA_STAT_TX_TIMEOUT;
	}
	// 否则,如果接收完成
	else if(((IrqMask & LLCC68_IRQ_RX_DONE) != 0) && (Stat == BSP_LORA_STAT_RX_ING))
	{
		// 更新状态:接收完成
		Stat = BSP_LORA_STAT_RX_DONE;
	}
	// 外部中断尝试处理次数清零
	TryExtiHandleCnt = 0;
	// 消费外部中断标志
	ExtiFlag = 0;
	// 返回'返回值'
	return BSP_LORA_RET_OK;
}

// LORA初始化
static BSP_LORA_Ret_t Init(void)
{
	// 返回状态
	llcc68_status_t llcc68_status = LLCC68_STATUS_UNKNOWN_VALUE;
	// LORA包参数
	llcc68_pkt_params_lora_t PktParamsLora = {0};

	// 初始化LORA包参数
	PktParamsLora.preamble_len_in_symb = PREAMBLE_SYMB;
	PktParamsLora.header_type = LLCC68_LORA_PKT_EXPLICIT;
	PktParamsLora.pld_len_in_bytes = BSP_LORA_PACKET_SIZE_MAX;
	PktParamsLora.crc_is_on = true;
	PktParamsLora.invert_iq_is_on = false;
	// 初始化步骤
	llcc68_status = llcc68_reset(pContext); 																																								//  1. 硬件复位
	if(llcc68_status != LLCC68_STATUS_OK) return BSP_LORA_RET_ERROR_PROCESS_FUNC_RESET;
	llcc68_status = llcc68_wakeup(pContext); 																																							 	//  2. 唤醒
	if(llcc68_status != LLCC68_STATUS_OK) return BSP_LORA_RET_ERROR_PROCESS_FUNC_WAKEUP;
	llcc68_status = llcc68_set_standby(pContext, LLCC68_STANDBY_CFG_RC); 																									 	//  3. 待机
	if(llcc68_status != LLCC68_STATUS_OK) return BSP_LORA_RET_ERROR_PROCESS_FUNC_SET_STANDBY;
	llcc68_status = llcc68_set_reg_mode(pContext, LLCC68_REG_MODE_DCDC); 																									 	//  4. 配置稳压器模式
	if(llcc68_status != LLCC68_STATUS_OK) return BSP_LORA_RET_ERROR_PROCESS_FUNC_SET_REG_MODE;
	llcc68_status = llcc68_set_pkt_type(pContext, LLCC68_PKT_TYPE_LORA); 																									 	//  5. 先配置包类型
	if(llcc68_status != LLCC68_STATUS_OK) return BSP_LORA_RET_ERROR_PROCESS_FUNC_SET_PKT_TYPE;
	llcc68_status = llcc68_set_rf_freq(pContext, FREQ_HZ); 																																 	//  6. 设置频点
	if(llcc68_status != LLCC68_STATUS_OK) return BSP_LORA_RET_ERROR_PROCESS_FUNC_SET_RF_FREQ;
	llcc68_status = llcc68_cal_img_in_mhz(pContext, 470, 510); 																														 	//  7. 启动镜像频率校准
	if(llcc68_status != LLCC68_STATUS_OK) return BSP_LORA_RET_ERROR_PROCESS_FUNC_CAL_IMG;
	llcc68_status = llcc68_set_pa_cfg(pContext, &PaCfgParams); 																														 	//  8. 配置功率放大器
	if(llcc68_status != LLCC68_STATUS_OK) return BSP_LORA_RET_ERROR_PROCESS_FUNC_SET_PA_CFG;
	llcc68_status = llcc68_set_tx_params(pContext, TX_PWR_DBM, LLCC68_RAMP_200_US); 																			 	//  9. 设置发送功率与功率放大器上升时间参数
	if(llcc68_status != LLCC68_STATUS_OK) return BSP_LORA_RET_ERROR_PROCESS_FUNC_SET_TX_PARAMS;
	llcc68_status = llcc68_set_buffer_base_address(pContext, TX_BASE_ADDR, RX_BASE_ADDR); 																 	// 10. 设置发送与接收操作的缓冲区起始地址
	if(llcc68_status != LLCC68_STATUS_OK) return BSP_LORA_RET_ERROR_PROCESS_FUNC_SET_BUFFER_BASE_ADDRESS;
	llcc68_status = llcc68_set_lora_mod_params(pContext, &ModParamsLora); 																								 	// 11. 设置 LoRa 数据包的调制参数
	if(llcc68_status != LLCC68_STATUS_OK) return BSP_LORA_RET_ERROR_PROCESS_FUNC_SET_LORA_MOD_PARAMS;
	llcc68_status = llcc68_set_lora_pkt_params(pContext, &PktParamsLora); 																									// 12. 设置LoRa包参数
	if(llcc68_status != LLCC68_STATUS_OK) return BSP_LORA_RET_ERROR_PROCESS_FUNC_SET_LORA_PKT_PARAMS;
	llcc68_status = llcc68_set_dio_irq_params(pContext, LLCC68_IRQ_ALL, LLCC68_IRQ_ALL, LLCC68_IRQ_NONE, LLCC68_IRQ_NONE); 	// 13. 设置哪些中断信号被重定向到专用 DIO 引脚
	if(llcc68_status != LLCC68_STATUS_OK) return BSP_LORA_RET_ERROR_PROCESS_FUNC_SET_DIO_IRQ_PARAMS;
	// 更新状态:开始接收
	Stat = BSP_LORA_STAT_RX_START;
	// 返回'OK'
	return BSP_LORA_RET_OK;
}


// LORA数字IO引脚1外部中断回调
void BSP_LORA_EXTI_Callback(uint16_t GPIO_Pin)
{
	UNUSED(GPIO_Pin);
	// 产生外部中断标志
	ExtiFlag = 1;
}


// LORA状态机
BSP_LORA_Ret_t BSP_LORA_SM(BSP_LORA_Stat_t * pStat)
{
	// 获取状态
	*pStat = Stat;
	// 如果发生中断
	if(ExtiFlag == 1)
	{
		// 处理外部中断
		return ExtiHandle();
	}
	// 处理状态
	switch(Stat)
	{
	case BSP_LORA_STAT_NONE: Stat = BSP_LORA_STAT_INIT; return BSP_LORA_RET_OK;
	case BSP_LORA_STAT_IDLE: return IdleHandle();
	case BSP_LORA_STAT_INIT: return Init();
	case BSP_LORA_STAT_TX_START: return StartTx();
	case BSP_LORA_STAT_TX_ING: return TxingHandle();
	case BSP_LORA_STAT_TX_DONE: return TxDoneHandle();
	case BSP_LORA_STAT_TX_TIMEOUT: return TxTimeoutHandle();
	case BSP_LORA_STAT_RX_START: return StartRx();
	case BSP_LORA_STAT_RX_ING: return RxingHandle();
	case BSP_LORA_STAT_RX_DONE: return RxDoneHandle();
	default: return BSP_LORA_RET_NONE;
	}
}

// LORA准备传输
BSP_LORA_Ret_t BSP_LORA_ReadyTx(uint8_t * pBytes, uint8_t Size)
{
	// 如果LORA未初始化
	if(Stat != BSP_LORA_STAT_IDLE && Stat != BSP_LORA_STAT_RX_ING)
	{
	    return BSP_LORA_RET_ERROR_PROCESS_BUSY;   // 不许越过 INIT/收发过程
	}
	// 如果未准备传输环境
	if(TxSize != 0)
	{
		// 返回'错误'
		return BSP_LORA_RET_ERROR_PROCESS_BUF_TX_DIRTY;
	}
	// 如果参数为空地址
	if(pBytes == NULL)
	{
		// 返回'错误'
		return BSP_LORA_RET_ERROR_PARAM_POINTER_NULL;
	}
	// 传输大小超过单包最大大小
	if(Size > BSP_LORA_PACKET_SIZE_MAX || Size == 0)
	{
		// 返回'错误'
		return BSP_LORA_RET_ERROR_PARAM_OUT_OF_RANGE;
	}
	// 拷贝传输数据到传输缓冲区
	memcpy((void *)TxBuf, (const void *)pBytes, Size);
	// 更新传输大小
	TxSize = Size;
	// 更新状态
	Stat = BSP_LORA_STAT_TX_START;
	// 返回'OK'
	return BSP_LORA_RET_OK;
}

// LORA格式化准备传输
BSP_LORA_Ret_t BSP_LORA_FormatReadyTx(char * pFormat, ...)
{
	// 字节源
	uint8_t Bytes[BSP_LORA_PACKET_SIZE_MAX + 1] = {0};
	// 变参列表
	va_list Args;
	// 字节源大小
	int Size;

	// 如果格式串为空地址
	if(pFormat == NULL)
	{
		// 返回错误
		return BSP_LORA_RET_ERROR_PARAM_POINTER_NULL;
	}
	// 格式化到本地缓冲区
	va_start(Args, pFormat);
	Size = vsnprintf((char *)Bytes, sizeof(Bytes), (const char *)pFormat, Args);
	va_end(Args);
	// 格式化失败或字节源大小超过单包大小上限
	if(Size <= 0 || Size > (int)BSP_LORA_PACKET_SIZE_MAX)
	{
		// 返回错误
		return BSP_LORA_RET_ERROR_PARAM_OUT_OF_RANGE;
	}
	// 准备传输
	return BSP_LORA_ReadyTx(Bytes, Size);
}

// LORA尝试接收
BSP_LORA_Ret_t BSP_LORA_TryRx(uint8_t * pBytes, uint8_t * pSize)
{
	// 如果LORA未初始化
	if(Stat != BSP_LORA_STAT_IDLE && Stat != BSP_LORA_STAT_RX_ING)
	{
	    return BSP_LORA_RET_ERROR_PROCESS_BUSY;   // 不许越过 INIT/收发过程
	}
	// 如果未接收到数据
	if(RxSize == 0)
	{
		// 返回'错误'
		return BSP_LORA_RET_ERROR_PROCESS_BUF_RX_EMPTY;
	}
	// 如果参数为空地址
	if(pBytes == NULL || pSize == NULL)
	{
		// 返回'参数空指针'
		return BSP_LORA_RET_ERROR_PARAM_POINTER_NULL;
	}

	// 拷贝接收缓冲区内存到字节源
	memcpy((void *)pBytes, (const void *)RxBuf, RxSize);
	// 获取接收缓冲区内存大小
	*pSize = RxSize;
	// 重置接收大小
	RxSize = 0;
	// 返回'OK'
	return BSP_LORA_RET_OK;
}
