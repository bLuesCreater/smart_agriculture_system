# Bsp lora

LLCC68（Semtech）Sub-GHz 收发模组的板级封装。驱动本体是 Semtech 官方 BSD 许可实现，原样放在 `driver/`；本层负责引脚、SPI 时序与对外接口。

## 目录

| 路径 | 内容 |
|------|------|
| `bsp_lora.c/.h` | 板级封装，**当前为空，只有 include** |
| `driver/` | Semtech 官方 LLCC68 驱动 v2.5.0（GBK，注释已中文化），用法见 [driver/README.md](driver/README.md) |
| `.github/`、`.gitignore` | 官方仓库残留，与固件无关，可删 |

## 硬件连接

| 信号 | 引脚 | 配置 | 配置位置 |
|------|------|------|----------|
| NSS | PA4 | 推挽输出，上电默认拉高 | `MX_GPIO_Init` |
| SCK | PA5 | SPI1 | `MX_SPI1_Init` |
| MISO | PA6 | SPI1 | 同上 |
| MOSI | PA7 | SPI1 | 同上 |
| BUSY | PB0 | 输入 | `MX_GPIO_Init` |
| RESET | PB1 | 推挽输出，上电默认拉高 | `MX_GPIO_Init` |
| DIO1 | PB10 | EXTI，上升沿触发 | `MX_GPIO_Init` + `EXTI15_10_IRQn` |

SPI1 参数：主机、8 位、MSB 先出、CPOL = 0、CPHA = 1Edge（模式 0）、预分频 32 → 2.25 MHz，在 LLCC68 的 16 MHz 上限内。

引脚宏都在 `Core/Inc/main.h`：`LORA_NSS_Pin`、`LORA_BUSY_Pin`、`LORA_RESET_Pin`、`LORA_DIO1_Pin` 及对应的 `_GPIO_Port`。

## 当前状态：未完成

编译能过、链接能过，但功能不可用：

1. `driver/llcc68_hal.c` 里 `llcc68_hal_write` / `_read` / `_reset` / `_wakeup` 四个函数**函数体为空**，返回类型却是 `llcc68_hal_status_t`，编译产生 4 条 `-Wreturn-type` 警告。运行时会返回寄存器残值，而 `llcc68.c` 里每条命令都靠这个返回值判断成败，行为不可预期。
2. `bsp_lora.c` 只有 include，没有任何实现；`bsp_lora.h` 除了 include `llcc68_hal.h` 也没有函数声明。
3. `App/demo/app_demo.c` 的 `APP_DEMO_BSP_LORA_InitDemo()` / `APP_DEMO_BSP_LORA_TxRxDemo()` 是空函数。

## 待补清单

| 顺序 | 内容 |
|------|------|
| 1 | 在 `bsp_lora.c` 里定义 `llcc68_hal_context_t` 实例，填 `hspi = &hspi1`、NSS/RESET/BUSY/DIO1 的端口与引脚 |
| 2 | `llcc68_hal_write()`：等 BUSY 变低 → NSS 拉低 → 发 `command` → 发 `data` → NSS 拉高 → 返回 `LLCC68_HAL_STATUS_OK` |
| 3 | `llcc68_hal_read()`：发 `command` → 按 `data_length` 读回，读时写 `LLCC68_NOP` 占位 |
| 4 | `llcc68_hal_reset()`：RESET 拉低 → 延时 1~2 ms → 拉高 → 等 BUSY 变低 |
| 5 | `llcc68_hal_wakeup()`：NSS 拉低保持一段时间再拉高，随后等 BUSY |
| 6 | `BSP_LORA_Init/Tx/Rx` 等对外接口，供 `App/demo` 调用 |
| 7 | 把 DIO1 的 EXTI 回调接进 `app_it.c`（现在 `HAL_GPIO_EXTI_Callback` 的 `LORA_DIO1_Pin` 分支是空的） |

第 2~5 项的实现有个前提：`llcc68_hal.c` 里已经有这四个函数的**空定义**，所以要么直接在该文件里填空，要么先删掉那四个空函数再在 `bsp_lora.c` 里实现 —— 两处都写会报重复符号。`llcc68_hal_context_t` 实例本身放哪都行，只要与实现同一编译单元即可。

## 注意

- `llcc68_hal.h` 已经 include 了 `spi.h`，并在 `llcc68_hal_context_t` 里直接持有 `SPI_HandleTypeDef *`，所以 HAL 实现离不开 `&hspi1`。
- 每次 SPI 事务前都要等 BUSY 拉低，否则命令被静默丢弃；这是「SPI 波形正常但模组无响应」的典型原因。
- 官方驱动里 `llcc68_set_rx()` 是带超时的单次接收；连续接收要用 `llcc68_set_rx_with_timeout_in_rtc_step()`。
- 两块测试板互通要求频点、扩频因子、带宽、同步字完全一致，不一致时表现为「发得出去、收不到」。
- 延时不使用 `HAL_Delay()`，用 `BSP_DELAY_Us/Ms`。
