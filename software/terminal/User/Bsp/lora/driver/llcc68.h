/**
 * @file      llcc68.h
 *
 * @brief     LLCC68 无线收发驱动定义
 *
 * The Clear BSD License
 * Copyright Semtech Corporation 2021. All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted (subject to the limitations in the disclaimer
 * below) provided that the following conditions are met:
 *     * Redistributions of source code must retain the above copyright
 *       notice, this list of conditions and the following disclaimer.
 *     * Redistributions in binary form must reproduce the above copyright
 *       notice, this list of conditions and the following disclaimer in the
 *       documentation and/or other materials provided with the distribution.
 *     * Neither the name of the Semtech corporation nor the
 *       names of its contributors may be used to endorse or promote products
 *       derived from this software without specific prior written permission.
 *
 * NO EXPRESS OR IMPLIED LICENSES TO ANY PARTY'S PATENT RIGHTS ARE GRANTED BY
 * THIS LICENSE. THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND
 * CONTRIBUTORS "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT
 * NOT LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A
 * PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL SEMTECH CORPORATION BE
 * LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 * SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
 * INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
 * CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
 * ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 */

#ifndef LLCC68_H
#define LLCC68_H

#ifdef __cplusplus
extern "C" {
#endif

/*
 * -----------------------------------------------------------------------------
 * --- 依赖 --------------------------------------------------------------------
 */

#include <stdint.h>
#include <stdbool.h>
#include "llcc68_status.h"

/*
 * -----------------------------------------------------------------------------
 * --- 公共宏 ------------------------------------------------------------------
 */

/*
 * -----------------------------------------------------------------------------
 * --- 公共常量 ----------------------------------------------------------------
 */

/**
 * @brief 函数 @ref llcc68_set_rx_with_timeout_in_rtc_step 与 @ref llcc68_set_tx_with_timeout_in_rtc_step
 *        中参数 timeout_in_rtc_step 的最大取值
 */
#define LLCC68_MAX_TIMEOUT_IN_RTC_STEP 0x00FFFFFE

/**
 * @brief 函数 @ref llcc68_set_rx 与 @ref llcc68_set_tx 中参数 timeout_in_ms 的最大取值
 */
#define LLCC68_MAX_TIMEOUT_IN_MS ( LLCC68_MAX_TIMEOUT_IN_RTC_STEP / 64 )

/**
 * @brief 用于 \ref llcc68_set_rx_with_timeout_in_rtc_step 的超时参数，使芯片一直接收直到收到数据包
 */
#define LLCC68_RX_SINGLE_MODE 0x00000000

/**
 * @brief 用于 @ref llcc68_set_rx_with_timeout_in_rtc_step 的超时参数，用于启动连续接收
 */
#define LLCC68_RX_CONTINUOUS 0x00FFFFFF

/**
 * @brief 调用 @ref llcc68_set_pa_cfg 且 @ref device_sel 置 1 后过流保护的默认取值
 */
#define LLCC68_OCP_PARAM_VALUE_60_MA 0x18

/**
 * @brief 调用 @ref llcc68_set_pa_cfg 且 @ref device_sel 置 0 后过流保护的默认取值
 */
#define LLCC68_OCP_PARAM_VALUE_140_MA 0x38

/**
 * @brief 芯片进入 @ref LLCC68_STANDBY_CFG_XOSC 模式后 XTA 与 XTB 微调电容的默认取值
 */
#define LLCC68_XTAL_TRIMMING_CAPACITOR_DEFAULT_VALUE_STDBY_XOSC 0x12

/**
 * @brief @ref llcc68_set_lora_symb_nb_timeout 中参数 nb_of_symbs 的最大取值
 */
#define LLCC68_MAX_LORA_SYMB_NUM_TIMEOUT 248

/**
 * @brief 可加入保留寄存器列表的寄存器最大数量
 */
#define LLCC68_MAX_NB_REG_IN_RETENTION 4

/*!
 * @brief 用于计算镜像频率校准参数的频率步长，单位为 MHz
 *
 * @see llcc68_cal_img_in_mhz
 */
#define LLCC68_IMAGE_CALIBRATION_STEP_IN_MHZ 4

#define LLCC68_CHIP_MODES_POS ( 4U )
#define LLCC68_CHIP_MODES_MASK ( 0x07UL << LLCC68_CHIP_MODES_POS )

#define LLCC68_CMD_STATUS_POS ( 1U )
#define LLCC68_CMD_STATUS_MASK ( 0x07UL << LLCC68_CMD_STATUS_POS )

#define LLCC68_GFSK_RX_STATUS_PKT_SENT_POS ( 0U )
#define LLCC68_GFSK_RX_STATUS_PKT_SENT_MASK ( 0x01UL << LLCC68_GFSK_RX_STATUS_PKT_SENT_POS )

#define LLCC68_GFSK_RX_STATUS_PKT_RECEIVED_POS ( 1U )
#define LLCC68_GFSK_RX_STATUS_PKT_RECEIVED_MASK ( 0x01UL << LLCC68_GFSK_RX_STATUS_PKT_RECEIVED_POS )

#define LLCC68_GFSK_RX_STATUS_ABORT_ERROR_POS ( 2U )
#define LLCC68_GFSK_RX_STATUS_ABORT_ERROR_MASK ( 0x01UL << LLCC68_GFSK_RX_STATUS_ABORT_ERROR_POS )

#define LLCC68_GFSK_RX_STATUS_LENGTH_ERROR_POS ( 3U )
#define LLCC68_GFSK_RX_STATUS_LENGTH_ERROR_MASK ( 0x01UL << LLCC68_GFSK_RX_STATUS_LENGTH_ERROR_POS )

#define LLCC68_GFSK_RX_STATUS_CRC_ERROR_POS ( 4U )
#define LLCC68_GFSK_RX_STATUS_CRC_ERROR_MASK ( 0x01UL << LLCC68_GFSK_RX_STATUS_CRC_ERROR_POS )

#define LLCC68_GFSK_RX_STATUS_ADRS_ERROR_POS ( 5U )
#define LLCC68_GFSK_RX_STATUS_ADRS_ERROR_MASK ( 0x01UL << LLCC68_GFSK_RX_STATUS_ADRS_ERROR_POS )

/*
 * -----------------------------------------------------------------------------
 * --- 公共类型 ----------------------------------------------------------------
 */

/**
 * @brief LLCC68 睡眠模式配置定义
 */
typedef enum llcc68_sleep_cfgs_e
{
    LLCC68_SLEEP_CFG_COLD_START = ( 0 << 2 ),
    LLCC68_SLEEP_CFG_WARM_START = ( 1 << 2 ),
} llcc68_sleep_cfgs_t;

/**
 * @brief LLCC68 待机模式枚举定义
 */
typedef enum llcc68_standby_cfgs_e
{
    LLCC68_STANDBY_CFG_RC   = 0x00,
    LLCC68_STANDBY_CFG_XOSC = 0x01,
} llcc68_standby_cfgs_t;

typedef uint8_t llcc68_standby_cfg_t;

/**
 * @brief LLCC68 电源稳压器模式枚举定义
 */
typedef enum llcc68_reg_mods_e
{
    LLCC68_REG_MODE_LDO  = 0x00,  // 默认
    LLCC68_REG_MODE_DCDC = 0x01,
} llcc68_reg_mod_t;

/**
 * @brief LLCC68 功率放大器配置参数结构体定义
 */
typedef struct llcc68_pa_cfg_params_s
{
    uint8_t pa_duty_cycle;
    uint8_t hp_max;
    uint8_t device_sel;
    uint8_t pa_lut;
} llcc68_pa_cfg_params_t;

/**
 * @brief LLCC68 回退模式枚举定义
 */
typedef enum llcc68_fallback_modes_e
{
    LLCC68_FALLBACK_STDBY_RC   = 0x20,
    LLCC68_FALLBACK_STDBY_XOSC = 0x30,
    LLCC68_FALLBACK_FS         = 0x40,
} llcc68_fallback_modes_t;

/**
 * @brief LLCC68 中断掩码枚举定义
 */
enum llcc68_irq_masks_e
{
    LLCC68_IRQ_NONE              = ( 0 << 0 ),
    LLCC68_IRQ_TX_DONE           = ( 1 << 0 ),
    LLCC68_IRQ_RX_DONE           = ( 1 << 1 ),
    LLCC68_IRQ_PREAMBLE_DETECTED = ( 1 << 2 ),
    LLCC68_IRQ_SYNC_WORD_VALID   = ( 1 << 3 ),
    LLCC68_IRQ_HEADER_VALID      = ( 1 << 4 ),
    LLCC68_IRQ_HEADER_ERROR      = ( 1 << 5 ),
    LLCC68_IRQ_CRC_ERROR         = ( 1 << 6 ),
    LLCC68_IRQ_CAD_DONE          = ( 1 << 7 ),
    LLCC68_IRQ_CAD_DETECTED      = ( 1 << 8 ),
    LLCC68_IRQ_TIMEOUT           = ( 1 << 9 ),
    LLCC68_IRQ_ALL               = LLCC68_IRQ_TX_DONE | LLCC68_IRQ_RX_DONE | LLCC68_IRQ_PREAMBLE_DETECTED |
                     LLCC68_IRQ_SYNC_WORD_VALID | LLCC68_IRQ_HEADER_VALID | LLCC68_IRQ_HEADER_ERROR |
                     LLCC68_IRQ_CRC_ERROR | LLCC68_IRQ_CAD_DONE | LLCC68_IRQ_CAD_DETECTED | LLCC68_IRQ_TIMEOUT,
};

typedef uint16_t llcc68_irq_mask_t;

/**
 * @brief 校准设置
 */
enum llcc68_cal_mask_e
{
    LLCC68_CAL_RC64K      = ( 1 << 0 ),
    LLCC68_CAL_RC13M      = ( 1 << 1 ),
    LLCC68_CAL_PLL        = ( 1 << 2 ),
    LLCC68_CAL_ADC_PULSE  = ( 1 << 3 ),
    LLCC68_CAL_ADC_BULK_N = ( 1 << 4 ),
    LLCC68_CAL_ADC_BULK_P = ( 1 << 5 ),
    LLCC68_CAL_IMAGE      = ( 1 << 6 ),
    LLCC68_CAL_ALL        = LLCC68_CAL_RC64K | LLCC68_CAL_RC13M | LLCC68_CAL_PLL | LLCC68_CAL_ADC_PULSE |
                     LLCC68_CAL_ADC_BULK_N | LLCC68_CAL_ADC_BULK_P | LLCC68_CAL_IMAGE,
};

typedef uint8_t llcc68_cal_mask_t;

/**
 * @brief LLCC68 TCXO 控制电压枚举定义
 */
typedef enum llcc68_tcxo_ctrl_voltages_e
{
    LLCC68_TCXO_CTRL_1_6V = 0x00,
    LLCC68_TCXO_CTRL_1_7V = 0x01,
    LLCC68_TCXO_CTRL_1_8V = 0x02,
    LLCC68_TCXO_CTRL_2_2V = 0x03,
    LLCC68_TCXO_CTRL_2_4V = 0x04,
    LLCC68_TCXO_CTRL_2_7V = 0x05,
    LLCC68_TCXO_CTRL_3_0V = 0x06,
    LLCC68_TCXO_CTRL_3_3V = 0x07,
} llcc68_tcxo_ctrl_voltages_t;

/**
 * @brief LLCC68 数据包类型枚举定义
 */
typedef enum llcc68_pkt_types_e
{
    LLCC68_PKT_TYPE_GFSK    = 0x00,
    LLCC68_PKT_TYPE_LORA    = 0x01,
} llcc68_pkt_type_t;

/**
 * @brief LLCC68 功率放大器上升时间枚举定义
 */
typedef enum llcc68_ramp_time_e
{
    LLCC68_RAMP_10_US   = 0x00,
    LLCC68_RAMP_20_US   = 0x01,
    LLCC68_RAMP_40_US   = 0x02,
    LLCC68_RAMP_80_US   = 0x03,
    LLCC68_RAMP_200_US  = 0x04,
    LLCC68_RAMP_800_US  = 0x05,
    LLCC68_RAMP_1700_US = 0x06,
    LLCC68_RAMP_3400_US = 0x07,
} llcc68_ramp_time_t;

/**
 * @brief LLCC68 GFSK 调制整形枚举定义
 */
typedef enum llcc68_gfsk_pulse_shape_e
{
    LLCC68_GFSK_PULSE_SHAPE_OFF   = 0x00,
    LLCC68_GFSK_PULSE_SHAPE_BT_03 = 0x08,
    LLCC68_GFSK_PULSE_SHAPE_BT_05 = 0x09,
    LLCC68_GFSK_PULSE_SHAPE_BT_07 = 0x0A,
    LLCC68_GFSK_PULSE_SHAPE_BT_1  = 0x0B,
} llcc68_gfsk_pulse_shape_t;

/**
 * @brief LLCC68 GFSK 接收带宽枚举定义
 */
typedef enum llcc68_gfsk_bw_e
{
    LLCC68_GFSK_BW_4800   = 0x1F,
    LLCC68_GFSK_BW_5800   = 0x17,
    LLCC68_GFSK_BW_7300   = 0x0F,
    LLCC68_GFSK_BW_9700   = 0x1E,
    LLCC68_GFSK_BW_11700  = 0x16,
    LLCC68_GFSK_BW_14600  = 0x0E,
    LLCC68_GFSK_BW_19500  = 0x1D,
    LLCC68_GFSK_BW_23400  = 0x15,
    LLCC68_GFSK_BW_29300  = 0x0D,
    LLCC68_GFSK_BW_39000  = 0x1C,
    LLCC68_GFSK_BW_46900  = 0x14,
    LLCC68_GFSK_BW_58600  = 0x0C,
    LLCC68_GFSK_BW_78200  = 0x1B,
    LLCC68_GFSK_BW_93800  = 0x13,
    LLCC68_GFSK_BW_117300 = 0x0B,
    LLCC68_GFSK_BW_156200 = 0x1A,
    LLCC68_GFSK_BW_187200 = 0x12,
    LLCC68_GFSK_BW_234300 = 0x0A,
    LLCC68_GFSK_BW_312000 = 0x19,
    LLCC68_GFSK_BW_373600 = 0x11,
    LLCC68_GFSK_BW_467000 = 0x09,
} llcc68_gfsk_bw_t;

/**
 * @brief LLCC68 GFSK 调制参数结构体定义
 */
typedef struct llcc68_mod_params_gfsk_s
{
    uint32_t                  br_in_bps;
    uint32_t                  fdev_in_hz;
    llcc68_gfsk_pulse_shape_t pulse_shape;
    llcc68_gfsk_bw_t          bw_dsb_param;
} llcc68_mod_params_gfsk_t;

/**
 * @brief LLCC68 LoRa 扩频因子枚举定义
 */
typedef enum llcc68_lora_sf_e
{
    LLCC68_LORA_SF5  = 0x05,
    LLCC68_LORA_SF6  = 0x06,
    LLCC68_LORA_SF7  = 0x07,
    LLCC68_LORA_SF8  = 0x08,
    LLCC68_LORA_SF9  = 0x09,
    LLCC68_LORA_SF10 = 0x0A,
    LLCC68_LORA_SF11 = 0x0B,
} llcc68_lora_sf_t;

/**
 * @brief LLCC68 LoRa 带宽枚举定义
 */
typedef enum llcc68_lora_bw_e
{
    LLCC68_LORA_BW_500 = 6,
    LLCC68_LORA_BW_250 = 5,
    LLCC68_LORA_BW_125 = 4,
    LLCC68_LORA_BW_062 = 3,
    LLCC68_LORA_BW_041 = 10,
    LLCC68_LORA_BW_031 = 2,
    LLCC68_LORA_BW_020 = 9,
    LLCC68_LORA_BW_015 = 1,
    LLCC68_LORA_BW_010 = 8,
    LLCC68_LORA_BW_007 = 0,
} llcc68_lora_bw_t;

/**
 * @brief LLCC68 LoRa 编码率枚举定义
 */
typedef enum llcc68_lora_cr_e
{
    LLCC68_LORA_CR_4_5 = 0x01,
    LLCC68_LORA_CR_4_6 = 0x02,
    LLCC68_LORA_CR_4_7 = 0x03,
    LLCC68_LORA_CR_4_8 = 0x04,
} llcc68_lora_cr_t;

/**
 * @brief LLCC68 LoRa 调制参数结构体定义
 */
typedef struct llcc68_mod_params_lora_s
{
    llcc68_lora_sf_t sf;    //!< LoRa 扩频因子
    llcc68_lora_bw_t bw;    //!< LoRa 带宽
    llcc68_lora_cr_t cr;    //!< LoRa 编码率
    uint8_t          ldro;  //!< 低速率优化配置
} llcc68_mod_params_lora_t;

/**
 * @brief LLCC68 GFSK 前导码长度接收检测尺寸枚举定义
 */
typedef enum llcc68_gfsk_preamble_detector_e
{
    LLCC68_GFSK_PREAMBLE_DETECTOR_OFF        = 0x00,
    LLCC68_GFSK_PREAMBLE_DETECTOR_MIN_8BITS  = 0x04,
    LLCC68_GFSK_PREAMBLE_DETECTOR_MIN_16BITS = 0x05,
    LLCC68_GFSK_PREAMBLE_DETECTOR_MIN_24BITS = 0x06,
    LLCC68_GFSK_PREAMBLE_DETECTOR_MIN_32BITS = 0x07,
} llcc68_gfsk_preamble_detector_t;

/**
 * @brief LLCC68 GFSK 地址过滤配置枚举定义
 */
typedef enum llcc68_gfsk_address_filtering_e
{
    LLCC68_GFSK_ADDRESS_FILTERING_DISABLE                      = 0x00,
    LLCC68_GFSK_ADDRESS_FILTERING_NODE_ADDRESS                 = 0x01,
    LLCC68_GFSK_ADDRESS_FILTERING_NODE_AND_BROADCAST_ADDRESSES = 0x02,
} llcc68_gfsk_address_filtering_t;

/**
 * @brief LLCC68 GFSK 数据包长度模式枚举定义
 */
typedef enum llcc68_gfsk_pkt_len_modes_e
{
    LLCC68_GFSK_PKT_FIX_LEN = 0x00,  //!< 收发双方已知数据包长度，数据包中不含报头
    LLCC68_GFSK_PKT_VAR_LEN = 0x01,  //!< 数据包长度可变，数据包中含报头
} llcc68_gfsk_pkt_len_modes_t;

/**
 * @brief LLCC68 GFSK CRC 类型枚举定义
 */
typedef enum llcc68_gfsk_crc_types_e
{
    LLCC68_GFSK_CRC_OFF         = 0x01,
    LLCC68_GFSK_CRC_1_BYTE      = 0x00,
    LLCC68_GFSK_CRC_2_BYTES     = 0x02,
    LLCC68_GFSK_CRC_1_BYTE_INV  = 0x04,
    LLCC68_GFSK_CRC_2_BYTES_INV = 0x06,
} llcc68_gfsk_crc_types_t;

/**
 * @brief LLCC68 GFSK 白化控制枚举定义
 */
typedef enum llcc68_gfsk_dc_free_e
{
    LLCC68_GFSK_DC_FREE_OFF       = 0x00,
    LLCC68_GFSK_DC_FREE_WHITENING = 0x01,
} llcc68_gfsk_dc_free_t;

/**
 * @brief LLCC68 LoRa 数据包长度模式枚举定义
 */
typedef enum llcc68_lora_pkt_len_modes_e
{
    LLCC68_LORA_PKT_EXPLICIT = 0x00,  //!< 数据包中含报头
    LLCC68_LORA_PKT_IMPLICIT = 0x01,  //!< 数据包中不含报头
} llcc68_lora_pkt_len_modes_t;

/**
 * @brief LLCC68 LoRa 数据包参数结构体定义
 */
typedef struct llcc68_pkt_params_lora_s
{
    uint16_t                    preamble_len_in_symb;  //!< 前导码长度（以符号为单位）
    llcc68_lora_pkt_len_modes_t header_type;           //!< 报头类型
    uint8_t                     pld_len_in_bytes;      //!< 载荷长度（以字节为单位）
    bool                        crc_is_on;             //!< CRC 使能
    bool                        invert_iq_is_on;       //!< IQ 极性设置
} llcc68_pkt_params_lora_t;

/**
 * @brief LLCC68 GFSK 数据包参数结构体定义
 */
typedef struct llcc68_pkt_params_gfsk_s
{
    uint16_t                        preamble_len_in_bits;   //!< 前导码长度（以位为单位）
    llcc68_gfsk_preamble_detector_t preamble_detector;      //!< 前导码检测长度
    uint8_t                         sync_word_len_in_bits;  //!< 同步字长度（以位为单位）
    llcc68_gfsk_address_filtering_t address_filtering;      //!< 地址过滤配置
    llcc68_gfsk_pkt_len_modes_t     header_type;            //!< 报头类型
    uint8_t                         pld_len_in_bytes;       //!< 载荷长度（以字节为单位）
    llcc68_gfsk_crc_types_t         crc_type;               //!< CRC 类型配置
    llcc68_gfsk_dc_free_t           dc_free;                //!< 白化配置
} llcc68_pkt_params_gfsk_t;

/**
 * @brief LLCC68 LoRa CAD 符号数量枚举定义
 *
 * @note 表示一次 CAD 操作所使用的符号数量
 */
typedef enum llcc68_cad_symbs_e
{
    LLCC68_CAD_01_SYMB = 0x00,
    LLCC68_CAD_02_SYMB = 0x01,
    LLCC68_CAD_04_SYMB = 0x02,
    LLCC68_CAD_08_SYMB = 0x03,
    LLCC68_CAD_16_SYMB = 0x04,
} llcc68_cad_symbs_t;

/**
 * @brief LLCC68 LoRa CAD 退出模式枚举定义
 *
 * @note 表示 CAD 完成后要执行的动作
 */
typedef enum llcc68_cad_exit_modes_e
{
    LLCC68_CAD_ONLY = 0x00,
    LLCC68_CAD_RX   = 0x01,
    LLCC68_CAD_LBT  = 0x10,
} llcc68_cad_exit_modes_t;

/**
 * @brief LLCC68 CAD 参数结构体定义
 */
typedef struct llcc68_cad_param_s
{
    llcc68_cad_symbs_t      cad_symb_nb;      //!< CAD 符号数量
    uint8_t                 cad_detect_peak;  //!< CAD 峰值检测
    uint8_t                 cad_detect_min;   //!< CAD 最小检测
    llcc68_cad_exit_modes_t cad_exit_mode;    //!< CAD 退出模式
    uint32_t                cad_timeout;      //!< CAD 超时值
} llcc68_cad_params_t;

/**
 * @brief LLCC68 芯片模式枚举定义
 */
typedef enum llcc68_chip_modes_e
{
    LLCC68_CHIP_MODE_UNUSED    = 0,
    LLCC68_CHIP_MODE_RFU       = 1,
    LLCC68_CHIP_MODE_STBY_RC   = 2,
    LLCC68_CHIP_MODE_STBY_XOSC = 3,
    LLCC68_CHIP_MODE_FS        = 4,
    LLCC68_CHIP_MODE_RX        = 5,
    LLCC68_CHIP_MODE_TX        = 6,
} llcc68_chip_modes_t;

/**
 * @brief LLCC68 命令状态枚举定义
 */
typedef enum llcc68_cmd_status_e
{
    LLCC68_CMD_STATUS_RESERVED          = 0,
    LLCC68_CMD_STATUS_RFU               = 1,
    LLCC68_CMD_STATUS_DATA_AVAILABLE    = 2,
    LLCC68_CMD_STATUS_CMD_TIMEOUT       = 3,
    LLCC68_CMD_STATUS_CMD_PROCESS_ERROR = 4,
    LLCC68_CMD_STATUS_CMD_EXEC_FAILURE  = 5,
    LLCC68_CMD_STATUS_CMD_TX_DONE       = 6,
} llcc68_cmd_status_t;

/**
 * @brief LLCC68 芯片状态结构体定义
 */
typedef struct llcc68_chip_status_s
{
    llcc68_cmd_status_t cmd_status;  //!< 上一条命令的状态
    llcc68_chip_modes_t chip_mode;   //!< 当前芯片模式
} llcc68_chip_status_t;

/**
 * @brief LLCC68 接收缓冲区状态结构体定义
 */
typedef struct llcc68_rx_buffer_status_s
{
    uint8_t pld_len_in_bytes;      //!< 缓冲区中可用字节数
    uint8_t buffer_start_pointer;  //!< 缓冲区中第一个字节的位置
} llcc68_rx_buffer_status_t;

typedef struct llcc68_rx_status_gfsk_s
{
    bool pkt_sent;
    bool pkt_received;
    bool abort_error;
    bool length_error;
    bool crc_error;
    bool adrs_error;
} llcc68_rx_status_gfsk_t;

/**
 * @brief LLCC68 GFSK 数据包状态结构体定义
 */
typedef struct llcc68_pkt_status_gfsk_s
{
    llcc68_rx_status_gfsk_t rx_status;
    int8_t                  rssi_sync;  //!< 最近一个数据包测得的 RSSI
    int8_t                  rssi_avg;   //!< RSSI 平均值
} llcc68_pkt_status_gfsk_t;

/**
 * @brief LLCC68 LoRa 数据包状态结构体定义
 */
typedef struct llcc68_pkt_status_lora_s
{
    int8_t rssi_pkt_in_dbm;         //!< 最近一个数据包的 RSSI
    int8_t snr_pkt_in_db;           //!< 最近一个数据包的信噪比(SNR)
    int8_t signal_rssi_pkt_in_dbm;  //!< RSSI 估计值（解扩后）
} llcc68_pkt_status_lora_t;

/**
 * @brief LLCC68 GFSK 接收统计结构体定义
 */
typedef struct llcc68_stats_gfsk_s
{
    uint16_t nb_pkt_received;
    uint16_t nb_pkt_crc_error;
    uint16_t nb_pkt_len_error;
} llcc68_stats_gfsk_t;

/**
 * @brief LLCC68 LoRa 接收统计结构体定义
 */
typedef struct llcc68_stats_lora_s
{
    uint16_t nb_pkt_received;
    uint16_t nb_pkt_crc_error;
    uint16_t nb_pkt_header_error;
} llcc68_stats_lora_t;

/**
 * @brief LLCC68 错误枚举定义
 */
enum llcc68_errors_e
{
    LLCC68_ERRORS_RC64K_CALIBRATION = ( 1 << 0 ),
    LLCC68_ERRORS_RC13M_CALIBRATION = ( 1 << 1 ),
    LLCC68_ERRORS_PLL_CALIBRATION   = ( 1 << 2 ),
    LLCC68_ERRORS_ADC_CALIBRATION   = ( 1 << 3 ),
    LLCC68_ERRORS_IMG_CALIBRATION   = ( 1 << 4 ),
    LLCC68_ERRORS_XOSC_START        = ( 1 << 5 ),
    LLCC68_ERRORS_PLL_LOCK          = ( 1 << 6 ),
    LLCC68_ERRORS_PA_RAMP           = ( 1 << 8 ),
};

typedef uint16_t llcc68_errors_mask_t;

/*
 * -----------------------------------------------------------------------------
 * --- 公共函数原型 ------------------------------------------------------------
 */

//
// 工作模式相关函数
//

/**
 * @brief 将芯片设置为睡眠模式
 *
 * @param [in]  context 芯片实现上下文
 * @param [in]  cfg 睡眠模式配置
 *
 * @returns 操作状态
 */
llcc68_status_t llcc68_set_sleep( const void* context, const llcc68_sleep_cfgs_t cfg );

/**
 * @brief 将芯片设置为待机模式
 *
 * @param [in]  context 芯片实现上下文
 * @param [in]  cfg 待机模式配置
 *
 * @returns 操作状态
 */
llcc68_status_t llcc68_set_standby( const void* context, const llcc68_standby_cfg_t cfg );

/**
 * @brief 将芯片设置为频率合成模式
 *
 * @param [in] context 芯片实现上下文
 *
 * @returns 操作状态
 */
llcc68_status_t llcc68_set_fs( const void* context );

/**
 * @brief 将芯片设置为发送模式
 *
 * @remark 使用本命令前须先通过 @ref llcc68_set_pkt_type 配置数据包类型。
 *
 * @remark 默认情况下，数据包发送完成，或数据包在超时前未完全发送时，芯片会自动返回 RC 待机模式。
 *         该行为可通过 @ref llcc68_set_rx_tx_fallback_mode 修改。
 *
 * @remark 若超时参数为 0，则不使用超时。
 *
 * @param [in] context 芯片实现上下文
 * @param [in] timeout_in_ms 发送操作超时配置，单位为毫秒
 *
 * @returns 操作状态
 */
llcc68_status_t llcc68_set_tx( const void* context, const uint32_t timeout_in_ms );

/**
 * @brief 将芯片设置为发送模式
 *
 * @remark 使用本命令前须先通过 @ref llcc68_set_pkt_type 配置数据包类型。
 *
 * @remark 默认情况下，数据包发送完成，或数据包在超时前未完全发送时，芯片会自动返回 RC 待机模式。
 *         该行为可通过 @ref llcc68_set_rx_tx_fallback_mode 修改。
 *
 * @remark 超时时长可用以下公式计算：
 * \f$ timeout\_duration\_ms = timeout_in_rtc_step \times * \frac{1}{64} \f$
 *
 * @remark 最大取值为 LLCC68_MAX_TIMEOUT_IN_RTC_STEP（即 262 143 ms）
 *
 * @remark 若超时参数为 0，则不使用超时。
 *
 * @param [in] context 芯片实现上下文
 * @param [in] timeout_in_rtc_step 发送操作超时配置
 *
 * @returns 操作状态
 */
llcc68_status_t llcc68_set_tx_with_timeout_in_rtc_step( const void* context, const uint32_t timeout_in_rtc_step );

/**
 * @brief 将芯片设置为接收模式
 *
 * @remark 使用本命令前须先通过 @ref llcc68_set_pkt_type 配置数据包类型。
 *
 * @remark 默认情况下，一旦收到数据包，或在超时前未收到数据包，芯片会自动返回 RC 待机模式。
 *         该行为可通过 @ref llcc68_set_rx_tx_fallback_mode 修改。
 *
 * @remark 超时参数可取值如下（特殊值）：
 *
 * | 特殊值                | 含义                                                                                  |
 * | ----------------------| --------------------------------------------------------------------------------------|
 * | LLCC68_RX_SINGLE_MODE | 单次模式：芯片保持接收直到收到数据包，随后切回 RC 待机                                |
 *
 * @remark 参见 @ref llcc68_handle_rx_done
 *
 * @param [in] context 芯片实现上下文
 * @param [in] timeout_in_ms 接收操作超时配置，单位为毫秒
 *
 * @returns 操作状态
 */
llcc68_status_t llcc68_set_rx( const void* context, const uint32_t timeout_in_ms );

/**
 * @brief 将芯片设置为接收模式
 *
 * @remark 使用本命令前须先通过 @ref llcc68_set_pkt_type 配置数据包类型。
 *
 * @remark 默认情况下，一旦收到数据包，或在超时前未收到数据包，芯片会自动返回 RC 待机模式。
 *         该行为可通过 @ref llcc68_set_rx_tx_fallback_mode 修改。
 *
 * @remark 超时时长由以下公式得到：
 * \f$ timeout\_duration\_ms = timeout_in_rtc_step \times \frac{1}{64} \f$
 *
 * @remark 最大超时值为 LLCC68_MAX_TIMEOUT_IN_RTC_STEP（即 262 143 ms）。
 *
 * @remark 超时参数可取值如下（特殊值）：
 *
 * | 特殊值                | 含义                                                                                  |
 * | ----------------------| --------------------------------------------------------------------------------------|
 * | LLCC68_RX_SINGLE_MODE | 单次模式：芯片保持接收直到收到数据包，随后切回 RC 待机                                |
 * | LLCC68_RX_CONTINUOUS  | 连续模式：芯片收到数据包后仍保持在接收模式                                            |
 *
 * @remark 参见 @ref llcc68_handle_rx_done
 *
 * @param [in] context 芯片实现上下文
 * @param [in] timeout_in_rtc_step 接收操作超时配置
 *
 * @returns 操作状态
 */
llcc68_status_t llcc68_set_rx_with_timeout_in_rtc_step( const void* context, const uint32_t timeout_in_rtc_step );

/**
 * @brief 配置使接收超时停止的事件
 *
 * @remark 两个可选方式为：
 *   - 同步字 / 报头检测（默认）
 *   - 前导码检测
 *
 * @param [in] context 芯片实现上下文
 * @param [in] enable 若为 true，则定时器在检测到同步字 / 报头时停止
 *
 * @returns 操作状态
 */
llcc68_status_t llcc68_stop_timer_on_preamble( const void* context, const bool enable );

/**
 * @brief 将芯片设置为带占空比循环的接收模式
 *
 * @param [in] context 芯片实现上下文
 * @param [in] rx_time_in_ms 接收周期的超时时间，单位为毫秒
 * @param [in] sleep_time_in_ms 睡眠周期的长度，单位为毫秒
 *
 * @returns 操作状态
 */
llcc68_status_t llcc68_set_rx_duty_cycle( const void* context, const uint32_t rx_time_in_ms,
                                          const uint32_t sleep_time_in_ms );

/**
 * @brief 将芯片设置为带占空比循环的接收模式
 *
 * @remark 接收模式时长由以下公式定义：
 * \f$ rx\_duration\_ms = rx_time \times \frac{1}{64} \f$
 *
 * @remark 睡眠模式时长由以下公式定义：
 * \f$ sleep\_duration\_ms = sleep_time \times \frac{1}{64} \f$
 *
 * @remark 最大超时值为 0xFFFFFF（即 511 秒）。
 *
 * @param [in] context 芯片实现上下文
 * @param [in] rx_time 接收周期的超时时间
 * @param [in] sleep_time 睡眠周期的长度
 *
 * @returns 操作状态
 */
llcc68_status_t llcc68_set_rx_duty_cycle_with_timings_in_rtc_step( const void*    context,
                                                                   const uint32_t rx_time_in_rtc_step,
                                                                   const uint32_t sleep_time_in_rtc_step );

/**
 * @brief 将芯片设置为 CAD（信道活动检测）模式
 *
 * @remark 调用本函数前须先通过 @ref llcc68_set_pkt_type 选择 LoRa 数据包类型。
 *
 * @remark 回退模式通过 @ref llcc68_set_cad_params 配置。
 *
 * @param [in] context 芯片实现上下文
 *
 * @returns 操作状态
 */
llcc68_status_t llcc68_set_cad( const void* context );

/**
 * @brief 将芯片设置为发送连续波（射频单音）。
 *
 * @remark 使用本命令前须先通过 @ref llcc68_set_pkt_type 配置数据包类型。
 *
 * @param [in] context 芯片实现上下文
 *
 * @returns 操作状态
 */
llcc68_status_t llcc68_set_tx_cw( const void* context );

/**
 * @brief 将芯片设置为发送无限前导码（调制信号）。
 *
 * @remark 使用本命令前须先通过 @ref llcc68_set_pkt_type 配置数据包类型。
 *
 * @param [in] context 芯片实现上下文
 *
 * @returns 操作状态
 */
llcc68_status_t llcc68_set_tx_infinite_preamble( const void* context );

/**
 * @brief 配置所使用的稳压器模式
 *
 * @remark 应根据 PCB 实现中是否使用 LDO 或 DC/DC，调用本函数设置正确的稳压器模式。
 *
 * @param [in] context 芯片实现上下文
 * @param [in] mode 稳压器模式配置
 *
 * @returns 操作状态
 */
llcc68_status_t llcc68_set_reg_mode( const void* context, const llcc68_reg_mod_t mode );

/**
 * @brief 对请求的模块执行校准
 *
 * @remark 本函数只能在 RC 待机模式下调用
 *
 * @remark 函数退出时芯片会返回 RC 待机模式。潜在的校准问题可通过 @ref llcc68_get_device_errors 命令读取。
 *
 * @param [in] context 芯片实现上下文
 * @param [in] param 待校准模块的掩码
 *
 * @returns 操作状态
 */
llcc68_status_t llcc68_cal( const void* context, const llcc68_cal_mask_t param );

/**
 * @brief 启动镜像频率校准，对区间内所有频率有效（以步长为单位）
 *
 * @param [in] context 芯片实现上下文
 * @param [in] freq1 镜像频率校准区间下界，单位为步长
 * @param [in] freq2 镜像频率校准区间上界，单位为步长
 *
 * @remark freq1 必须小于或等于 freq2
 *
 * @returns 操作状态
 */
llcc68_status_t llcc68_cal_img( const void* context, const uint8_t freq1, const uint8_t freq2 );

/**
 * @brief 启动镜像频率校准，对区间内所有频率有效（以 MHz 为单位）
 *
 * @param [in] context 芯片实现上下文
 * @param [in] freq1_in_mhz 镜像频率校准区间下界，单位为 MHz
 * @param [in] freq2_in_mhz 镜像频率校准区间上界，单位为 MHz
 *
 * @remark freq1_in_mhz 必须小于或等于 freq2_in_mhz
 *
 * @returns 操作状态
 */
llcc68_status_t llcc68_cal_img_in_mhz( const void* context, const uint16_t freq1_in_mhz, const uint16_t freq2_in_mhz );

/**
 * @brief 配置功率放大器(PA)
 *
 * @remark 参数取决于所使用的芯片
 *
 * @param [in] context 芯片实现上下文
 * @param [in] params 功率放大器配置参数
 *
 * @returns 操作状态
 */
llcc68_status_t llcc68_set_pa_cfg( const void* context, const llcc68_pa_cfg_params_t* params );

/**
 * @brief 设置发送或接收成功后所使用的芯片模式。
 *
 * @remark 在接收占空比模式或自动收发(Auto TxRx)模式下不使用该设置。
 *
 * @param [in] context 芯片实现上下文
 * @param [in] fallback_mode 选定的回退模式
 *
 * @returns 操作状态
 */
llcc68_status_t llcc68_set_rx_tx_fallback_mode( const void* context, const llcc68_fallback_modes_t fallback_mode );

//
// 寄存器与缓冲区访问
//

/**
 * @brief 向寄存器存储空间写入数据。
 *
 * @param [in] context 芯片实现上下文
 * @param [in] address 写操作起始的寄存器地址
 * @param [in] buffer 要写入存储空间的字节缓冲区
 * @param [in] size 从 address 开始写入存储空间的字节数
 *
 * @returns 操作状态
 *
 * @see llcc68_read_register
 */
llcc68_status_t llcc68_write_register( const void* context, const uint16_t address, const uint8_t* buffer,
                                       const uint8_t size );

/**
 * @brief 从寄存器存储空间读取数据。
 *
 * @param [in] context 芯片实现上下文
 * @param [in] address 读操作起始的寄存器地址
 * @param [in] buffer 用于接收寄存器数据的字节缓冲区
 * @param [in] size 从 address 开始读取存储空间的字节数
 *
 * @returns 操作状态
 *
 * @see llcc68_write_register
 */
llcc68_status_t llcc68_read_register( const void* context, const uint16_t address, uint8_t* buffer,
                                      const uint8_t size );

/**
 * @brief 向射频发送缓冲区存储空间写入数据。
 *
 * @param [in] context 芯片实现上下文
 * @param [in] offset 芯片发送缓冲区中的起始地址
 * @param [in] buffer 要写入射频缓冲区的字节缓冲区
 * @param [in] size 写入射频发送缓冲区的字节数
 *
 * @returns 操作状态
 *
 * @see llcc68_read_buffer
 */
llcc68_status_t llcc68_write_buffer( const void* context, const uint8_t offset, const uint8_t* buffer,
                                     const uint8_t size );

/**
 * @brief 从射频接收缓冲区存储空间读取数据。
 *
 * @param [in] context 芯片实现上下文
 * @param [in] offset 芯片接收缓冲区中的起始地址
 * @param [in] buffer 用于接收射频接收缓冲区内容的字节缓冲区
 * @param [in] size 从射频接收缓冲区读取的字节数
 *
 * @returns 操作状态
 *
 * @see llcc68_write_buffer
 */
llcc68_status_t llcc68_read_buffer( const void* context, const uint8_t offset, uint8_t* buffer, const uint8_t size );

//
// DIO 与中断控制函数
//

/**
 * @brief 设置哪些中断信号被重定向到专用 DIO 引脚
 *
 * @remark 默认情况下不重定向任何中断信号。
 *
 * @remark 即使中断被重定向到某个 DIO，也必须在全局使能后才会产生中断。
 *
 * @remark 在所有被重定向的中断信号通过调用 @ref llcc68_clear_irq_status 清除之前，DIO 引脚将保持有效。
 *
 * @remark DIO2 与 DIO3 与其他功能复用，参见 @ref llcc68_set_dio2_as_rf_sw_ctrl 与
 *         @ref llcc68_set_dio3_as_tcxo_ctrl
 *
 * @param [in] context 芯片实现上下文
 * @param [in] irq_mask 用于存放系统中断掩码的变量
 * @param [in] dio1_mask 用于存放 dio1 中断掩码的变量
 * @param [in] dio2_mask 用于存放 dio2 中断掩码的变量
 * @param [in] dio3_mask 用于存放 dio3 中断掩码的变量
 *
 * @returns 操作状态
 *
 * @see llcc68_clear_irq_status, llcc68_get_irq_status, llcc68_set_dio2_as_rf_sw_ctrl, llcc68_set_dio3_as_tcxo_ctrl
 */
llcc68_status_t llcc68_set_dio_irq_params( const void* context, const uint16_t irq_mask, const uint16_t dio1_mask,
                                           const uint16_t dio2_mask, const uint16_t dio3_mask );

/**
 * @brief 获取系统中断状态
 *
 * @param [in] context 芯片实现上下文
 * @param [out] irq 指向用于存放系统中断状态的变量的指针
 *
 * @returns 操作状态
 *
 * @see llcc68_clear_irq_status
 */
llcc68_status_t llcc68_get_irq_status( const void* context, llcc68_irq_mask_t* irq );

/**
 * @brief 清除选定的系统中断
 *
 * @param [in] context 芯片实现上下文
 * @param [in] irq_mask 用于存放待清除系统中断的变量
 *
 * @returns 操作状态
 *
 * @see llcc68_get_irq_status
 */
llcc68_status_t llcc68_clear_irq_status( const void* context, const llcc68_irq_mask_t irq_mask );

/**
 * @brief 清除所有已置位的射频中断状态标志，并返回被清除的标志。
 *
 * @param [in] context 芯片实现上下文
 * @param [out] irq 指向用于存放系统中断状态的变量的指针；可为 NULL
 *
 * @returns 操作状态
 */
llcc68_status_t llcc68_get_and_clear_irq_status( const void* context, llcc68_irq_mask_t* irq );

/**
 * @brief 配置内嵌射频开关控制
 *
 * @param [in] context 芯片实现上下文
 * @param [in] enable 置为 true 时使能该功能
 *
 * @returns 操作状态
 */
llcc68_status_t llcc68_set_dio2_as_rf_sw_ctrl( const void* context, const bool enable );

/**
 * @brief 配置内嵌 TCXO 开关控制
 *
 * @remark 本函数只能在 RC 待机模式下调用。
 *
 * @remark 芯片在启动任何需要 TCXO 的操作前会等待超时结束。
 *
 * @param [in] context 芯片实现上下文
 * @param [in] tcxo_voltage 给 TCXO 供电的电压
 * @param [in] timeout TCXO 达到稳定所需的时间
 *
 * @returns 操作状态
 *
 */
llcc68_status_t llcc68_set_dio3_as_tcxo_ctrl( const void* context, const llcc68_tcxo_ctrl_voltages_t tcxo_voltage,
                                              const uint32_t timeout );

//
// 射频调制与数据包相关函数
//

/**
 * @brief 设置后续射频操作所使用的射频频率。
 *
 * @remark 本命令只能在选定数据包类型后调用。
 *
 * @param [in] context 芯片实现上下文
 * @param [in] freq_in_hz 为射频操作设置的频率，单位为 Hz
 *
 * @returns 操作状态
 */
llcc68_status_t llcc68_set_rf_freq( const void* context, const uint32_t freq_in_hz );

/**
 * @brief 设置后续射频操作所使用的射频频率 —— 以 PLL 步长为参数
 *
 * @remark 本命令只能在选定数据包类型后调用。
 *
 * @param [in] context 芯片实现上下文
 * @param [in] freq 为射频操作设置的频率，单位为 PLL 步长
 *
 * @returns 操作状态
 */
llcc68_status_t llcc68_set_rf_freq_in_pll_steps( const void* context, const uint32_t freq );

/**
 * @brief 设置数据包类型
 *
 * @param [in] context 芯片实现上下文
 *
 * @param [in] pkt_type 要设置的数据包类型
 *
 * @returns 操作状态
 */
llcc68_status_t llcc68_set_pkt_type( const void* context, const llcc68_pkt_type_t pkt_type );

/**
 * @brief 获取当前数据包类型
 *
 * @param [in] context 芯片实现上下文
 * @param [out] pkt_type 指向存放数据包类型的变量的指针
 *
 * @returns 操作状态
 */
llcc68_status_t llcc68_get_pkt_type( const void* context, llcc68_pkt_type_t* pkt_type );

/**
 * @brief 设置发送功率与功率放大器上升时间参数
 *
 * @param [in] context 芯片实现上下文
 * @param [in] pwr_in_dbm 发送输出功率，单位为 dBm
 * @param [in] ramp_time 功率放大器的上升时间配置
 *
 * @returns 操作状态
 */
llcc68_status_t llcc68_set_tx_params( const void* context, const int8_t pwr_in_dbm,
                                      const llcc68_ramp_time_t ramp_time );

/**
 * @brief 设置 GFSK 数据包的调制参数
 *
 * @remark 必须先调用 @ref llcc68_set_pkt_type 命令。
 *
 * 根据所配置的调制方式，可能需要应用规避措施。
 * 参见 @ref llcc68_workaround_gfsk_0_6_kbps、@ref llcc68_workaround_gfsk_1_2_kbps 与
 * @ref llcc68_workaround_gfsk_reset。
 *
 * @param [in] context 芯片实现上下文
 * @param [in] params GFSK 调制配置结构体
 *
 * @returns 操作状态
 *
 * @see llcc68_workaround_gfsk_0_6_kbps, llcc68_workaround_gfsk_1_2_kbps, llcc68_workaround_gfsk_reset
 */
llcc68_status_t llcc68_set_gfsk_mod_params( const void* context, const llcc68_mod_params_gfsk_t* params );

/**
 * @brief 设置 LoRa 数据包的调制参数
 *
 * @remark 必须先调用 @ref llcc68_set_pkt_type 命令。
 *
 * @param [in] context 芯片实现上下文
 * @param [in] params LoRa 调制配置结构体
 *
 * @returns 操作状态
 */
llcc68_status_t llcc68_set_lora_mod_params( const void* context, const llcc68_mod_params_lora_t* params );

/**
 * @brief 设置 GFSK 数据包的数据包参数
 *
 * @remark 必须先调用 @ref llcc68_set_pkt_type 命令。
 *
 * @param [in] context 芯片实现上下文
 * @param [in] params GFSK 数据包配置结构体
 *
 * @returns 操作状态
 */
llcc68_status_t llcc68_set_gfsk_pkt_params( const void* context, const llcc68_pkt_params_gfsk_t* params );

/**
 * @brief 设置 LoRa 数据包的数据包参数
 *
 * @remark 必须先调用 @ref llcc68_set_pkt_type 命令。
 *
 * @param [in] context 芯片实现上下文
 * @param [in] params LoRa 数据包配置结构体
 *
 * @returns 操作状态
 */
llcc68_status_t llcc68_set_lora_pkt_params( const void* context, const llcc68_pkt_params_lora_t* params );

/*!
 * @brief 设置 GFSK 使用的节点地址与广播地址
 *
 * 该设置仅在使能过滤时使用。
 *
 * @param [in] context 芯片实现上下文
 * @param [in] node_address 用作过滤的节点地址
 * @param [in] broadcast_address 用作过滤的广播地址
 *
 * @returns 操作状态
 */
llcc68_status_t llcc68_set_gfsk_pkt_address( const void* context, const uint8_t node_address,
                                             const uint8_t broadcast_address );

/**
 * @brief 设置 CAD 操作的参数
 *
 * @remark 必须先调用 @ref llcc68_set_pkt_type 命令。
 *
 * @param [in] context 芯片实现上下文
 * @param [in] params CAD 配置结构体
 *
 * @returns 操作状态
 */
llcc68_status_t llcc68_set_cad_params( const void* context, const llcc68_cad_params_t* params );

/**
 * @brief 设置发送与接收操作的缓冲区起始地址
 *
 * @param [in] context 芯片实现上下文
 * @param [in] tx_base_address 发送操作使用的起始地址
 * @param [in] rx_base_address 接收操作使用的起始地址
 *
 * @returns 操作状态
 */
llcc68_status_t llcc68_set_buffer_base_address( const void* context, const uint8_t tx_base_address,
                                                const uint8_t rx_base_address );

/**
 * @brief 设置芯片处于接收模式时使用的超时时间（仅 LoRa）
 *
 * @remark 最大超时值为 \ref LLCC68_MAX_LORA_SYMB_NUM_TIMEOUT
 * @remark 若超时设置为 0，则该功能被禁用
 *
 * @param [in] context 芯片实现上下文
 * @param [in] nb_of_symbs 以符号数为单位的超时
 *
 * @returns 操作状态
 */
llcc68_status_t llcc68_set_lora_symb_nb_timeout( const void* context, const uint8_t nb_of_symbs );

//
// 通信状态信息
//

/**
 * @brief 获取芯片状态
 *
 * @param [in] context 芯片实现上下文
 * @param [out] radio_status 指向存放射频状态的结构体的指针
 *
 * @returns 操作状态
 */
llcc68_status_t llcc68_get_status( const void* context, llcc68_chip_status_t* radio_status );

/**
 * @brief 获取 LoRa 与 GFSK 接收操作的当前接收缓冲区状态
 *
 * @details 本函数用于获取已接收载荷的长度，以及从接收缓冲区读取数据时使用的起始地址。
 *
 * @param [in] context 芯片实现上下文
 * @param [out] rx_buffer_status 指向用于存放当前状态的结构体的指针
 *
 * @returns 操作状态
 */
llcc68_status_t llcc68_get_rx_buffer_status( const void* context, llcc68_rx_buffer_status_t* rx_buffer_status );

/**
 * @brief 获取最近一次收到的 GFSK 数据包的状态
 *
 * @param [in] context 芯片实现上下文
 * @param [out] pkt_status 指向用于存放数据包状态的结构体的指针
 *
 * @returns 操作状态
 */
llcc68_status_t llcc68_get_gfsk_pkt_status( const void* context, llcc68_pkt_status_gfsk_t* pkt_status );

/**
 * @brief 获取最近一次收到的 LoRa 数据包的状态
 *
 * @param [in] context 芯片实现上下文
 * @param [out] pkt_status 指向用于存放数据包状态的结构体的指针
 *
 * @returns 操作状态
 */
llcc68_status_t llcc68_get_lora_pkt_status( const void* context, llcc68_pkt_status_lora_t* pkt_status );

/**
 * @brief 获取瞬时 RSSI 值。
 *
 * @remark 本函数应在接收模式下调用。
 *
 * @param [in] context 芯片实现上下文
 * @param [out] rssi_in_dbm 指向用于存放 RSSI 值（单位 dBm）的变量的指针
 *
 * @returns 操作状态
 *
 * @see llcc68_set_rx
 */
llcc68_status_t llcc68_get_rssi_inst( const void* context, int16_t* rssi_in_dbm );

/**
 * @brief 获取 GFSK 通信的统计数据
 *
 * @param [in] context 芯片实现上下文
 * @param [out] stats 指向用于存放 GFSK 相关统计数据的结构体的指针
 *
 * @returns 操作状态
 */
llcc68_status_t llcc68_get_gfsk_stats( const void* context, llcc68_stats_gfsk_t* stats );

/**
 * @brief 获取 LoRa 通信的统计数据
 *
 * @param [in] context 芯片实现上下文
 * @param [out] stats 指向用于存放 LoRa 相关统计数据的结构体的指针
 *
 * @returns 操作状态
 */
llcc68_status_t llcc68_get_lora_stats( const void* context, llcc68_stats_lora_t* stats );

/**
 * @brief 复位 LoRa 与 GFSK 通信的所有统计数据
 *
 * @param [in] context 芯片实现上下文
 *
 * @returns 操作状态
 */
llcc68_status_t llcc68_reset_stats( const void* context );

//
// 其他
//

/**
 * @brief 对芯片执行硬复位
 *
 * @param [in] context 芯片实现上下文
 *
 * @returns 操作状态
 */
llcc68_status_t llcc68_reset( const void* context );

/**
 * @brief 将无线收发器从睡眠模式唤醒。
 *
 * @param [in]  context 芯片实现上下文
 *
 * @returns 操作状态
 */
llcc68_status_t llcc68_wakeup( const void* context );

/**
 * @brief 获取所有当前生效的错误列表
 *
 * @param [in] context 芯片实现上下文
 * @param [out] errors 指向用于存放错误列表的变量的指针
 *
 * @returns 操作状态
 */
llcc68_status_t llcc68_get_device_errors( const void* context, llcc68_errors_mask_t* errors );

/**
 * @brief 清除所有当前生效的错误
 *
 * @param [in] context 芯片实现上下文
 *
 * @returns 操作状态
 */
llcc68_status_t llcc68_clear_device_errors( const void* context );

/**
 * @brief 获取不低于所需最小带宽的 GFSK 接收带宽所对应的参数。
 *
 * @param [in] bw 所需最小带宽，单位为 Hz
 * @param [out] param 指向用于存放该参数取值的变量的指针
 *
 * @returns 操作状态
 */
llcc68_status_t llcc68_get_gfsk_bw_param( const uint32_t bw, uint8_t* param );

/**
 * @brief 获取给定 LoRa 带宽的实际赫兹值
 *
 * @param [in] bw LoRa 带宽参数
 *
 * @returns LoRa 带宽的实际值，单位为 Hz
 */
uint32_t llcc68_get_lora_bw_in_hz( llcc68_lora_bw_t bw );

/**
 * @brief 计算 LoRa 空中传输时间的分子。
 *
 * @remark 要得到实际的空中传输时间（秒），需将该值除以 LoRa 带宽（Hz）。
 *
 * @param [in] pkt_p 指向存放 LoRa 数据包参数的结构体的指针
 * @param [in] mod_p 指向存放 LoRa 调制参数的结构体的指针
 *
 * @returns LoRa 空中传输时间分子
 */
uint32_t llcc68_get_lora_time_on_air_numerator( const llcc68_pkt_params_lora_t* pkt_p,
                                                const llcc68_mod_params_lora_t* mod_p );

/**
 * @brief 获取 LoRa 发送的空中传输时间（毫秒）
 *
 * @param [in] pkt_p 指向存放 LoRa 数据包参数的结构体的指针
 * @param [in] mod_p 指向存放 LoRa 调制参数的结构体的指针
 *
 * @returns LoRa 发送的空中传输时间值，单位为毫秒
 */
uint32_t llcc68_get_lora_time_on_air_in_ms( const llcc68_pkt_params_lora_t* pkt_p,
                                            const llcc68_mod_params_lora_t* mod_p );

/**
 * @brief 计算 GFSK 空中传输时间的分子。
 *
 * @remark 要得到实际的空中传输时间（秒），需将该值除以 GFSK 比特率（bit/s）。
 *
 * @param [in] pkt_p 指向存放 GFSK 数据包参数的结构体的指针
 *
 * @returns GFSK 空中传输时间分子
 */
uint32_t llcc68_get_gfsk_time_on_air_numerator( const llcc68_pkt_params_gfsk_t* pkt_p );

/**
 * @brief 获取 GFSK 发送的空中传输时间（毫秒）
 *
 * @param [in] pkt_p 指向存放 GFSK 数据包参数的结构体的指针
 * @param [in] mod_p 指向存放 GFSK 调制参数的结构体的指针
 *
 * @returns GFSK 发送的空中传输时间值，单位为毫秒
 */
uint32_t llcc68_get_gfsk_time_on_air_in_ms( const llcc68_pkt_params_gfsk_t* pkt_p,
                                            const llcc68_mod_params_gfsk_t* mod_p );

/**
 * @brief 生成一个或多个 32 位随机数。
 *
 * @remark 使用本命令前须先通过 @ref llcc68_set_pkt_type 配置有效的数据包类型。
 *
 * @param [in]  context 芯片实现上下文
 * @param [out] numbers 用于存放随机数的数组
 * @param [in]  n 需要的随机数个数
 *
 * @returns 操作状态
 *
 * 该操作可能会产生中断。调用方代码有责任在调用本函数前关闭射频中断，并在需要时于调用后
 * 重新使能；或确保此过程中产生的中断不会对软件造成非预期的影响。
 *
 * 请注意，该发生器产生的随机数不服从均匀分布或高斯分布。若需要均匀分布，请自行进行适当的
 * 软件后处理。
 */
llcc68_status_t llcc68_get_random_numbers( const void* context, uint32_t* numbers, unsigned int n );

/**
 * @brief 获取给定频率（Hz）对应的 PLL 步长数
 *
 * @param [in] freq_in_hz 频率，单位为 Hz
 *
 * @returns PLL 步长数
 */
uint32_t llcc68_convert_freq_in_hz_to_pll_step( uint32_t freq_in_hz );

/**
 * @brief 获取给定超时时间（毫秒）对应的 RTC 步长数
 *
 * @param [in] timeout_in_ms 超时时间，单位为毫秒
 *
 * @returns RTC 步长数
 */
uint32_t llcc68_convert_timeout_in_ms_to_rtc_step( uint32_t timeout_in_ms );

/**
 * @brief 接收完成后的通用收尾函数
 *
 * @remark 本函数可在任何接收流程之后调用，且在带超时的接收流程之后必须调用。
 *
 * @param [in] context 芯片实现上下文
 *
 * @returns 操作状态
 */
llcc68_status_t llcc68_handle_rx_done( const void* context );

//
// 寄存器访问
//

/**
 * @brief 配置接收增益提升模式
 *
 * @remark 该配置不会被保留在保留寄存器中。每次芯片退出睡眠模式后都需重新使能接收增益提升模式。
 *
 * @param [in] context 芯片实现上下文
 * @param [in] state 增益提升模式使能
 *
 * @returns 操作状态
 */
llcc68_status_t llcc68_cfg_rx_boosted( const void* context, const bool state );

/**
 * @brief 配置 GFSK 数据包使用的同步字
 *
 * @param [in] context 芯片实现上下文
 * @param [in] sync_word 存放待配置同步字的缓冲区
 * @param [in] sync_word_len 同步字长度，单位为字节
 *
 * @returns 操作状态
 */
llcc68_status_t llcc68_set_gfsk_sync_word( const void* context, const uint8_t* sync_word, const uint8_t sync_word_len );

/**
 * @brief 配置 LoRa 数据包使用的同步字
 *
 * @remark 在 LoRaWAN 应用场景下，规定了以下两个取值：
 *   - 0x12 表示 LoRaWAN 私有网络（默认）
 *   - 0x34 表示 LoRaWAN 公有网络
 *
 * @param [in] context 芯片实现上下文
 * @param [in] sync_word 待配置的同步字
 *
 * @returns 操作状态
 */
llcc68_status_t llcc68_set_lora_sync_word( const void* context, const uint8_t sync_word );

/**
 * @brief 配置 GFSK 数据包中用于计算 CRC 的种子
 *
 * @param [in] context 芯片实现上下文
 * @param [in] seed 用于计算 CRC 值的种子值
 *
 * @returns 操作状态
 */
llcc68_status_t llcc68_set_gfsk_crc_seed( const void* context, uint16_t seed );

/**
 * @brief 配置 GFSK 数据包中用于计算 CRC 的多项式
 *
 * @param [in] context 芯片实现上下文
 * @param [in] polynomial 用于计算 CRC 值的多项式
 *
 * @returns 操作状态
 */
llcc68_status_t llcc68_set_gfsk_crc_polynomial( const void* context, const uint16_t polynomial );

/**
 * @brief 配置 GFSK 数据包中使用的白化种子
 *
 * @param [in] context 芯片实现上下文
 * @param [in] seed 数据白化使用的种子值
 *
 * @returns 操作状态
 */
llcc68_status_t llcc68_set_gfsk_whitening_seed( const void* context, const uint16_t seed );

/**
 * @brief 配置发送 PA 钳位
 *
 * @remark 规避措施 —— 对于 LLCC68，在芯片初始化过程中调用本函数可优化 PA 钳位阈值。该调用必须在
 *         上电复位之后或从冷启动唤醒之后进行（详见数据手册 DS_LLCC68_V1.0 第 15.2 章）
 *
 * @param [in] context 芯片实现上下文
 *
 * @returns 操作状态
 */
llcc68_status_t llcc68_cfg_tx_clamp( const void* context );

/**
 * @brief 停止 RTC 并清除相关事件
 *
 * @remark 规避措施 —— 建议在每次带超时的接收流程之后调用本函数，它会停止 RTC 并清除超时事件
 *         （若有）（详见数据手册 DS_LLCC68_V1.0 第 15.4 章）
 *
 * @param [in] context 芯片实现上下文
 *
 * @returns 操作状态
 */
llcc68_status_t llcc68_stop_rtc( const void* context );

/**
 * @brief 配置过流保护(OCP)的取值
 *
 * @remark 可配置的最大值为 63（即 157.5 mA）
 *
 * @param [in] context 芯片实现上下文
 * @param [in] ocp_in_step_of_2_5_ma OCP 取值，步长为 2.5 mA
 *
 * @returns 操作状态
 */
llcc68_status_t llcc68_set_ocp_value( const void* context, const uint8_t ocp_in_step_of_2_5_ma );

/**
 * @brief 配置内部微调电容取值
 *
 * @remark 该器件带有内部可编程电容，分别独立连接到器件的 XTA 与 XTB 引脚。每个电容可独立调节，
 *         步长为 0.47 pF，叠加在最小值 11.3pF 之上。
 *
 * @param [in] context 芯片实现上下文
 * @param [in] trimming_cap_xta 连接到 XTA 引脚的微调电容取值
 * @param [in] trimming_cap_xtb 连接到 XTB 引脚的微调电容取值
 *
 * @returns 操作状态
 */
llcc68_status_t llcc68_set_trimming_capacitor_values( const void* context, const uint8_t trimming_cap_xta,
                                                      const uint8_t trimming_cap_xtb );

/**
 * @brief 将寄存器加入保留寄存器列表
 *
 * @remark 最多可将 4 个寄存器加入保留寄存器列表
 * @remark 本函数会持续向列表追加寄存器，直到列表填满
 * @remark 已加入列表的寄存器无法移除，除非芯片进入不带保留的睡眠模式或发生复位
 *
 * @param [in] context 芯片实现上下文
 * @param [in] register_address 需保留的寄存器地址数组
 * @param [in] register_nb 需保留的寄存器数量
 *
 * @returns 操作状态
 */
llcc68_status_t llcc68_add_registers_to_retention_list( const void* context, const uint16_t* register_addr,
                                                        uint8_t register_nb );

/**
 * @brief 将 LLCC68_REG_RXGAIN、LLCC68_REG_TX_MODULATION 与 LLCC68_REG_IQ_POLARITY 寄存器加入
 *        保留寄存器列表
 *
 * @remark 这些寄存器用于本驱动实现的规避措施
 * @remark 本函数占用 4 个可用位置中的 3 个来加入保留寄存器列表
 * @remark 若应用需要芯片进入不带保留的睡眠模式，建议在初始化阶段调用一次本函数
 *
 * @param [in] context 芯片实现上下文
 *
 * @returns 操作状态
 *
 * @see llcc68_add_registers_to_retention_list
 */
llcc68_status_t llcc68_init_retention_list( const void* context );

/**
 * @brief 从接收到的报头中获取 LoRa 编码率与 CRC 配置
 *
 * @remark 仅当调用 @ref llcc68_set_lora_pkt_params() 时 pkt_params 的 header_type 字段等于
 *         @ref LLCC68_LORA_PKT_EXPLICIT，本函数的输出才有效
 * @remark cr 与 crc_is_on 的取值从收到的 LoRa 数据包报头中提取
 *
 * @param [in]  context    芯片实现上下文
 * @param [out] cr         LoRa 编码率
 * @param [out] crc_is_on  LoRa CRC 配置
 *
 * @returns 操作状态
 */
llcc68_status_t llcc68_get_lora_params_from_header( const void* context, llcc68_lora_cr_t* cr, bool* crc_is_on );

/**
 * @brief 应用针对 GFSK 1.2 kbps 的规避措施
 *
 * 仅在满足以下全部条件时，在调用 @ref llcc68_set_gfsk_mod_params 与 @ref llcc68_set_gfsk_pkt_params
 * 之后应用该规避措施：
 *  - llcc68_mod_params_gfsk_s.br_in_bps = 1200 bps；且
 *  - llcc68_mod_params_gfsk_s.fdev_in_hz = 5000 Hz；且
 *  - llcc68_mod_params_gfsk_s.bw_dsb_param = @ref LLCC68_GFSK_BW_19500
 *
 * @param [in] context 芯片实现上下文
 *
 * @return 操作状态
 *
 * @see llcc68_set_gfsk_mod_params, llcc68_set_gfsk_pkt_params, llcc68_workaround_gfsk_reset
 */
llcc68_status_t llcc68_workaround_gfsk_1_2_kbps( const void* context );

/**
 * @brief 应用针对 GFSK 0.6 kbps 的规避措施
 *
 * 仅在满足以下全部条件时，在调用 @ref llcc68_set_gfsk_mod_params 与 @ref llcc68_set_gfsk_pkt_params
 * 之后应用该规避措施：
 *  - llcc68_mod_params_gfsk_s.br_in_bps = 600 bps；且
 *  - llcc68_mod_params_gfsk_s.fdev_in_hz = 800 Hz；且
 *  - llcc68_mod_params_gfsk_s.bw_dsb_param = @ref LLCC68_GFSK_BW_4800
 *
 * @param [in] context 芯片实现上下文
 *
 * @return 操作状态
 *
 * @see llcc68_set_gfsk_mod_params, llcc68_set_gfsk_pkt_params, llcc68_workaround_gfsk_reset
 */
llcc68_status_t llcc68_workaround_gfsk_0_6_kbps( const void* context );

/**
 * @brief 复位由 @ref llcc68_workaround_gfsk_1_2_kbps 或 @ref llcc68_workaround_gfsk_0_6_kbps
 *        应用的规避措施
 *
 * 在尝试配置与 @ref llcc68_workaround_gfsk_0_6_kbps 或 @ref llcc68_workaround_gfsk_1_2_kbps 中所
 * 指定的调制方式不同的调制方式之前，必须先调用本规避措施复位函数。
 *
 * @param [in] context 芯片实现上下文
 *
 * @return 操作状态
 *
 * @see llcc68_workaround_gfsk_1_2_kbps, llcc68_workaround_gfsk_0_6_kbps
 */
llcc68_status_t llcc68_workaround_gfsk_reset( const void* context );

/**
 * @brief 15.1.2 规避措施
 *
 * 驱动会在适当位置自动调用该规避措施。
 *
 * @remark 在任何数据包发送之前，LLCC68_REG_TX_MODULATION 的第 2 位应设置为：
 * LoRa 带宽(BW) = 500 kHz 时设为 0
 * 其他 LoRa 带宽及其他调制方式时设为 1
 *
 * @param [in] context 芯片实现上下文。
 * @param [in] pkt_type 调制类型
 * @param [in] bw 若为 LoRa 调制，则必须指定带宽
 *
 * @returns 操作状态
 */
llcc68_status_t llcc68_tx_modulation_workaround( const void* context, llcc68_pkt_type_t pkt_type, llcc68_lora_bw_t bw );

#ifdef __cplusplus
}
#endif

#endif  // LLCC68_H

/* --- 文件结束 ------------------------------------------------------------- */
