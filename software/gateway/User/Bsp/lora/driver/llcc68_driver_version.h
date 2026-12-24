/*!
 * @file      llcc68_driver_version.h
 *
 * @brief     用于记录 LLCC68 驱动版本号的占位文件。
 *
 * The Clear BSD License
 * Copyright Semtech Corporation 2023. All rights reserved.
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

#ifndef LLCC68_DRIVER_VERSION_H
#define LLCC68_DRIVER_VERSION_H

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

/**
 * @brief 驱动版本号字符串的取值
 */
#define LLCC68_DRIVER_VERSION "v2.5.0"

/*
 * -----------------------------------------------------------------------------
 * --- 公共类型 ----------------------------------------------------------------
 */

/*
 * -----------------------------------------------------------------------------
 * --- 公共函数原型 ------------------------------------------------------------
 */

/**
 * @brief 以字符串形式获取驱动版本
 *
 * @return 描述驱动版本的字符串
 */
const char* llcc68_driver_version_get_version_string( void );

#ifdef __cplusplus
}
#endif

#endif  // LLCC68_DRIVER_VERSION_H

/* --- EOF ------------------------------------------------------------------ */
