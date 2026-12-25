# LLCC68 驱动（Semtech 官方库）

`driver/` 是 Semtech 官方 LLCC68 驱动的原样拷贝，版本 **v2.5.0**（`LLCC68_DRIVER_VERSION`），许可为 Clear BSD。只做了两件事：把英文注释译成中文，并把文件转成 **GBK** 编码以匹配本工程；此外按本工程硬件实现了 `llcc68_hal.c` 这一层薄封装。

本目录只负责「怎么跟芯片说话」，板级细节（状态机、收发流程、业务缓冲）在上一层的 [../bsp_lora.c](../bsp_lora.c) 里。

## 文件清单

| 文件 | 行数 | 内容 |
|------|------|------|
| `llcc68.c` | 1609 | 全部 API 实现，把每条命令编成字节流交给 HAL |
| `llcc68.h` | 1706 | 公共类型（包类型、调制参数、包参数、IRQ 掩码、PA 配置…）与全部 API 声明 |
| `llcc68_regs.h` | 231 | 寄存器地址、命令操作码、位掩码 |
| `llcc68_status.h` | 84 | 返回状态枚举 `llcc68_status_t` |
| `llcc68_hal.h` | 158 | HAL 接口声明 + `llcc68_hal_context_t` 定义 |
| `llcc68_hal.c` | 244 | HAL 实现：BUSY 等待、SPI 读写、复位与唤醒时序 |
| `llcc68_driver_version.c/.h` | 82 / 85 | 版本号字符串，`llcc68_driver_version_get_version_string()` |

## 分层位置

```text
App/demo  ->  Bsp/lora（bsp_lora.c）
                 └── llcc68.c（本目录，协议命令编码）
                        └── llcc68_hal.c（SPI 读写、NSS/RESET/BUSY 时序）
                               └── spi.h / main.h（hspi1、LORA_* 引脚宏）
```

`llcc68.c` 不直接碰 HAL：所有总线操作都经过 `llcc68_hal_write/read/reset/wakeup` 这四道口子。所以换 MCU 或换 SPI 口时只改 HAL，不改驱动。

## HAL 实现要点

| 函数 | 做的事 |
|------|--------|
| `llcc68_hal_write()` | 等 BUSY 低 → NSS 拉低 → 发 `command` → 发 `data` → NSS 拉高 |
| `llcc68_hal_read()` | 等 BUSY 低 → NSS 拉低 → 发 `command` → 用 `nop` 占位缓冲分批 `HAL_SPI_TransmitReceive` → NSS 拉高 |
| `llcc68_hal_reset()` | NSS 抬回高 → RESET 拉低 1 ms → 拉高 → 等 BUSY 低 |
| `llcc68_hal_wakeup()` | NSS 拉低 1 ms → 拉高 → 等 BUSY 低 |

相关常量在 `llcc68_hal.c` 头部：

| 常量 | 值 | 含义 |
|------|----|------|
| `BUSY_TIMEOUT_US` | 20000 | BUSY 等待上限，约 20 ms |
| `BUSY_POLL_STEP_US` | 10 | BUSY 轮询步进 |
| `SPI_TIMEOUT_MS` | 10 | 单次 SPI 事务超时 |
| `PULSE_MS` | 1 | 复位/唤醒脉冲宽度 |
| `NOP_SIZE` | 255 | 读操作占位缓冲长度 |

读数据必须用 `HAL_SPI_TransmitReceive()` 配 NOP 缓冲：F1 的 `HAL_SPI_Receive()` 在双线主机模式下内部就是 `TransmitReceive(pData, pData, ...)`，收多少就往同一块内存回写多少，结果是回放旧内容。

## context 约定

所有 API 的第一个参数都是 `const void* context`，驱动自己不看内容，原样透传给 HAL。实际传的是 `llcc68_hal_context_t`（定义在 `llcc68_hal.h`）：

```c
typedef struct
{
	SPI_HandleTypeDef * hspi;
	GPIO_TypeDef * nss_port;   uint16_t nss_pin;
	GPIO_TypeDef * rst_port;   uint16_t rst_pin;
	GPIO_TypeDef * busy_port;  uint16_t busy_pin;
	GPIO_TypeDef * dio1_port;  uint16_t dio1_pin;
} llcc68_hal_context_t;
```

调用方需要自己定义一个实例并填好字段（`hspi = &hspi1`），之后每个 API 都传它的地址。实例的生命周期必须覆盖整个收发过程，不能放在函数栈上；本工程把它定义在 `bsp_lora.c` 的 `HalContext`。HAL 内部第一件事就是把 `const void*` 转回 `llcc68_hal_context_t *`，漏了这一步会直接空指针。

## 返回状态

驱动返回 `llcc68_status_t`（`llcc68_status.h`）：

| 值 | 含义 |
|----|------|
| `LLCC68_STATUS_OK` = 0 | 成功 |
| `LLCC68_STATUS_UNSUPPORTED_FEATURE` = 1 | 当前配置下不支持 |
| `LLCC68_STATUS_UNKNOWN_VALUE` = 2 | 参数值无法映射到寄存器 |
| `LLCC68_STATUS_ERROR` = 3 | 总线或芯片错误 |

HAL 返回 `llcc68_hal_status_t`，只有两个值：`OK` = 0、`ERROR` = 3。驱动在大多数函数里直接强转：

```c
return ( llcc68_status_t ) llcc68_hal_write( context, buf, LLCC68_SIZE_SET_SLEEP, 0, 0 );
```

所以 HAL 只能返回这两个值，随便返回别的数字会被上层当成「未知状态」。

## API 分组

| 分组 | 代表函数 |
|------|----------|
| 复位与电源 | `llcc68_reset`、`llcc68_wakeup`、`llcc68_set_standby`、`llcc68_set_sleep`、`llcc68_set_fs` |
| 射频配置 | `llcc68_set_reg_mode`、`llcc68_set_pkt_type`、`llcc68_set_rf_freq`、`llcc68_set_pa_cfg`、`llcc68_set_tx_params` |
| 调制与包格式 | `llcc68_set_lora_mod_params`、`llcc68_set_lora_pkt_params`、`llcc68_set_gfsk_mod_params`、`llcc68_set_gfsk_pkt_params` |
| 收发 | `llcc68_set_tx`、`llcc68_set_rx`、`llcc68_set_rx_with_timeout_in_rtc_step`、`llcc68_set_cad`、`llcc68_set_rx_duty_cycle` |
| 缓冲区 | `llcc68_write_buffer`、`llcc68_read_buffer`、`llcc68_set_buffer_base_address`、`llcc68_get_rx_buffer_status` |
| IRQ 与 DIO | `llcc68_set_dio_irq_params`、`llcc68_get_irq_status`、`llcc68_clear_irq_status`、`llcc68_get_and_clear_irq_status` |
| 状态与统计 | `llcc68_get_status`、`llcc68_get_lora_pkt_status`、`llcc68_get_rssi_inst`、`llcc68_get_device_errors` |
| 寄存器直读 | `llcc68_write_register`、`llcc68_read_register`、`llcc68_get_random_numbers` |

## 典型上电顺序

顺序不能乱：`set_pkt_type` 之前的调制/包参数命令会被芯片拒绝。

```text
llcc68_reset()                     -> 走 HAL 的 RESET 引脚时序
llcc68_wakeup()                    -> 走 HAL 的 NSS 唤醒时序
llcc68_set_standby(STDBY_RC)
llcc68_set_reg_mode(DC_DC)         -> 用 DC-DC，降低发射功耗
llcc68_set_pkt_type(LORA)
llcc68_set_rf_freq(freq_in_hz)
llcc68_set_pa_cfg(&pa_cfg)         -> 功放配置，只配一次
llcc68_set_tx_params(pwr_dbm, ramp)
llcc68_set_buffer_base_address(tx_base, rx_base)
llcc68_set_lora_mod_params(&mod)   -> SF / BW / CR / LDRO
llcc68_set_lora_pkt_params(&pkt)   -> 前导码长度、包头类型、载荷长度、CRC、IQ
llcc68_set_dio_irq_params(...)     -> 决定 DIO1 什么时候拉高
llcc68_set_tx(timeout_ms) 或 llcc68_set_rx_with_timeout_in_rtc_step(...)
```

## 单位与常量

| 参数 | 单位 | 备注 |
|------|------|------|
| `llcc68_set_rf_freq()` | Hz | 另有 `_in_pll_steps` 版本 |
| `llcc68_set_tx()` | ms | 超时 |
| `llcc68_set_rx()` | ms | 单次接收，超时即回待机 |
| `*_with_timeout_in_rtc_step()` | RTC 步长（15.625 μs） | 连续接收传最大步数 `0xFFFFFF` |
| 载荷长度 | 字节 | 单包上限 255，超出要分包 |

## 注意

- **修改约定**：`llcc68.c/h` 属于第三方代码，逻辑不要改；要加功能请在上层 `bsp_lora.c` 里包一层。确有 bug 时在文件头注明改动点。
- **编码**：本目录所有 `.c/.h` 是 GBK，用 UTF-8 覆盖保存会破坏中文注释，甚至触发 `failure to convert GBK to UTF-8`。
- **每条返回路径都要抬 NSS**：`write` / `read` 中途失败也不能漏掉 NSS 拉高，否则下一次事务会粘在同一帧里。
- **BUSY 必须先等低**：每次 SPI 事务前都要确认 BUSY 已经拉低，否则命令被芯片丢弃，表现为「SPI 有波形、模组无反应」。
- **缓冲区**：`read_buffer` / `write_buffer` 的起始地址由 `set_buffer_base_address` 决定，驱动不会替你分配。
