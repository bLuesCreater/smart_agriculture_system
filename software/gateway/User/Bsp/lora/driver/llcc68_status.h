/**
 * @file      llcc68_status.h
 *
 * @brief     LLCC68 无线驱动状态定义
 *
 * The Clear BSD License
 * Copyright Semtech Corporation 2025. All rights reserved.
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

#ifndef LLCC68_STATUS_H
#define LLCC68_STATUS_H

#ifdef __cplusplus
extern "C" {
#endif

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

/*
 * -----------------------------------------------------------------------------
 * --- 公共类型 ----------------------------------------------------------------
 */

/**
 * @brief LLCC68 接口返回状态枚举定义
 */
typedef enum llcc68_status_e
{
    LLCC68_STATUS_OK = 0,
    LLCC68_STATUS_UNSUPPORTED_FEATURE,
    LLCC68_STATUS_UNKNOWN_VALUE,
    LLCC68_STATUS_ERROR,
} llcc68_status_t;

/*
 * -----------------------------------------------------------------------------
 * --- 公共函数原型 ------------------------------------------------------------
 */

#ifdef __cplusplus
}
#endif

#endif  // LLCC68_STATUS_H

/* --- EOF ------------------------------------------------------------------ */
