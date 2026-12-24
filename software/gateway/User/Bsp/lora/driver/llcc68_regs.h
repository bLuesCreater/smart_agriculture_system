/**
 * @file      llcc68_regs.h
 *
 * @brief     LLCC68 寄存器定义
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

#ifndef LLCC68_REGS_H
#define LLCC68_REGS_H

/*
 * -----------------------------------------------------------------------------
 * --- 依赖 --------------------------------------------------------------------
 */

/*
 * -----------------------------------------------------------------------------
 * --- 公共宏 ------------------------------------------------------------------
 */

/*
 * -----------------------------------------------------------------------------
 * --- 公共常量 ----------------------------------------------------------------
 */

/**
 * @brief 存放 CRC 种子首字节的寄存器地址
 */
#define LLCC68_REG_CRCSEEDBASEADDRESS 0x06BC

/**
 * @brief 存放 CRC 多项式首字节的寄存器地址
 */
#define LLCC68_REG_CRCPOLYBASEADDRESS 0x06BE

/**
 * @brief 存放白化种子首字节的寄存器地址
 */
#define LLCC68_REG_WHITSEEDBASEADDRESS 0x06B8

/**
 * @brief 存放同步字（SyncWord）数值的寄存器地址
 */
#define LLCC68_REG_SYNCWORDBASEADDRESS 0x06C0

/**
 * @brief 存放 LoRa 调制解调器同步字数值的寄存器地址
 *        0x1424: LoRaWAN 私有网络，
 *        0x3444: LoRaWAN 公有网络
 */
#define LLCC68_REG_LR_SYNCWORD 0x0740

/**
 * @brief 存放从接收到的 LoRa 报头中提取的编码率配置的寄存器地址
 */
#define LLCC68_REG_LR_HEADER_CR 0x0749
#define LLCC68_REG_LR_HEADER_CR_POS ( 4U )
#define LLCC68_REG_LR_HEADER_CR_MASK ( 0x07UL << LLCC68_REG_LR_HEADER_CR_POS )

/**
 * @brief 存放从接收到的 LoRa 报头中提取的 CRC 配置的寄存器地址
 */
#define LLCC68_REG_LR_HEADER_CRC 0x076B
#define LLCC68_REG_LR_HEADER_CRC_POS ( 4U )
#define LLCC68_REG_LR_HEADER_CRC_MASK ( 0x01UL << LLCC68_REG_LR_HEADER_CRC_POS )

/*!
 * 产生 32 位随机数的寄存器地址
 */
#define LLCC68_REG_RNGBASEADDRESS 0x0819

/*!
 * 用于关闭 LNA 的寄存器地址
 */
#define LLCC68_REG_ANA_LNA 0x08E2

/*!
 * 用于关闭混频器的寄存器地址
 */
#define LLCC68_REG_ANA_MIXER 0x08E5

/*!
 * 存放接收增益（RX Gain）数值的寄存器地址
 *     0x94: 低功耗模式，
 *     0x96: 接收增强模式
 */
#define LLCC68_REG_RXGAIN 0x08AC

/**
 * @brief 修改芯片内部微调电容的取值
 */
#define LLCC68_REG_XTATRIM 0x0911

/**
 * @brief 设置过流保护中的最大电流值
 */
#define LLCC68_REG_OCP 0x08E7

/**
 * @brief 规避措施 —— 优化 IQ 反转操作，详见数据手册 DS_LLCC68_V1.0 第 15.4 节
 */
#define LLCC68_REG_IQ_POLARITY 0x0736

/**
 * @brief 规避措施 —— 500 kHz LoRa 带宽下的调制质量，详见数据手册 DS_LLCC68_V1.0 第 15.1 节
 */
#define LLCC68_REG_TX_MODULATION 0x0889

/**
 * @brief 规避措施 —— 提升天线失配时的耐受能力，详见数据手册 DS_LLCC68_V1.0 第 15.2 节
 */
#define LLCC68_REG_TX_CLAMP_CFG 0x08D8
#define LLCC68_REG_TX_CLAMP_CFG_POS ( 1U )
#define LLCC68_REG_TX_CLAMP_CFG_MASK ( 0x0FUL << LLCC68_REG_TX_CLAMP_CFG_POS )

/**
 * @brief RTC 控制
 */
#define LLCC68_REG_RTC_CTRL 0x0902

/**
 * @brief 事件清除
 */
#define LLCC68_REG_EVT_CLR 0x0944
#define LLCC68_REG_EVT_CLR_TIMEOUT_POS ( 1U )
#define LLCC68_REG_EVT_CLR_TIMEOUT_MASK ( 0x01UL << LLCC68_REG_EVT_CLR_TIMEOUT_POS )

/**
 * @brief 接收地址指针
 */
#define LLCC68_REG_RX_ADDRESS_POINTER 0x0803

/**
 * @brief 接收/发送载荷长度
 */
#define LLCC68_REG_RXTX_PAYLOAD_LEN 0x06BB

/**
 * @brief 输出禁止
 */
#define LLCC68_REG_OUT_DIS_REG 0x0580
#define LLCC68_REG_OUT_DIS_REG_DIO3_POS ( 3U )
#define LLCC68_REG_OUT_DIS_REG_DIO3_MASK ( 0x01UL << LLCC68_REG_OUT_DIS_REG_DIO3_POS )

/**
 * @brief 输入使能
 */
#define LLCC68_REG_IN_EN_REG 0x0583
#define LLCC68_REG_IN_EN_REG_DIO3_POS ( 3U )
#define LLCC68_REG_IN_EN_REG_DIO3_MASK ( 0x01UL << LLCC68_REG_IN_EN_REG_DIO3_POS )

/**
 * @brief 发送 bitbang A
 */
#define LLCC68_REG_BITBANG_A_REG 0x0680
#define LLCC68_REG_BITBANG_A_REG_ENABLE_POS ( 4U )
#define LLCC68_REG_BITBANG_A_REG_ENABLE_MASK ( 0x07UL << LLCC68_REG_BITBANG_A_REG_ENABLE_POS )
#define LLCC68_REG_BITBANG_A_REG_ENABLE_VAL ( 0x01UL << LLCC68_REG_BITBANG_A_REG_ENABLE_POS )

/**
 * @brief 发送 bitbang B
 */
#define LLCC68_REG_BITBANG_B_REG 0x0587
#define LLCC68_REG_BITBANG_B_REG_ENABLE_POS ( 0U )
#define LLCC68_REG_BITBANG_B_REG_ENABLE_MASK ( 0x0FUL << LLCC68_REG_BITBANG_B_REG_ENABLE_POS )
#define LLCC68_REG_BITBANG_B_REG_ENABLE_VAL ( 0x0CUL << LLCC68_REG_BITBANG_B_REG_ENABLE_POS )

/**
 * @brief 符号个数，取值由 LLCC68_REG_LR_SYNCH_TIMEOUT[7:3] * 2 ^ (2*LLCC68_REG_LR_SYNCH_TIMEOUT[2:0] + 1) 得到
 */
#define LLCC68_REG_LR_SYNCH_TIMEOUT 0x0706

/**
 * @brief 寄存器保留列表的基地址
 */
#define LLCC68_REG_RETENTION_LIST_BASE_ADDRESS 0x029F

/**
 * @brief GFSK 节点地址
 *
 * @remark 复位值为 0x00
 */
#define LLCC68_REG_GFSK_NODE_ADDRESS 0x06CD

/**
 * @brief GFSK 广播地址
 *
 * @remark 复位值为 0x00
 */
#define LLCC68_REG_GFSK_BROADCAST_ADDRESS 0x06CE

/*
 * -----------------------------------------------------------------------------
 * --- 公共类型 ----------------------------------------------------------------
 */

/*
 * -----------------------------------------------------------------------------
 * --- 公共函数原型 ------------------------------------------------------------
 */

#endif  // LLCC68_REGS_H

/* --- EOF ------------------------------------------------------------------ */
