# Bsp lora

LLCC68（Semtech）Sub-GHz 收发模组的板级封装。驱动本体是 Semtech 官方实现，原样放在 `driver/`；本层负责引脚、SPI 时序、DIO1 中断与收发状态机。

## 目录

| 路径 | 内容 |
|------|------|
| `bsp_lora.c/.h` | 板级封装：HAL 上下文、13 步上电初始化、状态机、收发缓冲、对外接口 |
| `driver/` | Semtech 官方 LLCC68 驱动 v2.5.0（GBK，注释已中文化）+ 已实现的 HAL，用法见 [driver/README.md](driver/README.md) |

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

引脚宏都在 `Core/Inc/main.h`：`LORA_NSS_Pin`、`LORA_BUSY_Pin`、`LORA_RESET_Pin`、`LORA_DIO1_Pin`、`LORA_DIO1_EXTI_IRQn` 及对应的 `_GPIO_Port`。网关板与终端板的 LoRa 引脚完全一致。

## 现状：可用

- `driver/llcc68_hal.c`：`write` / `read` / `reset` / `wakeup` 四个函数已实现，每次 SPI 事务前轮询 BUSY，上限 20 ms。
- `bsp_lora.c`：HAL 上下文实例、13 步初始化、状态机、收发缓冲、`EXTI_Callback` 全部就位。
- `App/it/app_it.c`：`HAL_GPIO_EXTI_Callback` 已把 `LORA_DIO1_Pin` 转发给 `BSP_LORA_EXTI_Callback()`。
- 联调进度：终端侧可稳定发送（`TX` 计数递增、状态在 `TX_ING` / `RX_ING` 间切换），网关侧接收尚在排查。

## 对外接口

| 接口 | 作用 |
|------|------|
| `BSP_LORA_SM(BSP_LORA_Stat_t * pStat)` | 状态机节拍，必须每轮调用；`*pStat` 带回本轮处理前的状态 |
| `BSP_LORA_ReadyTx(uint8_t * pBytes, uint8_t Size)` | 提交一帧待发数据，`Size` 为 1~255 |
| `BSP_LORA_TryRx(uint8_t * pBytes, uint8_t * pSize)` | 取走一帧已收到的数据；成功时才更新 `*pSize` |
| `BSP_LORA_EXTI_Callback(uint16_t GPIO_Pin)` | DIO1 外部中断回调，由 `app_it.c` 转发 |

返回值统一为 `BSP_LORA_Ret_t`：`OK` 表示本轮正常推进，`NONE` 表示无动作，其余值表示具体失败点（枚举名直接标出是哪条 LLCC68 命令失败）。上层 Demo 把非 `OK` / 非 `NONE` 的值记下来显示即可。

## 状态机

| 状态 | 值 | 处理 |
|------|----|------|
| `NONE` | -1 | 冷启动，直接进 `INIT` |
| `IDLE` | 0 | `IdleHandle`，转为 `RX_START`：接收自维持 |
| `INIT` | 1 | `Init`，13 步配置，结束进 `RX_START` |
| `TX_START` | 2 | `StartTx`，待机 → 写包参数 → 写缓冲 → `set_tx` |
| `TX_ING` | 3 | 等待 DIO1 的 `TX_DONE` / `TIMEOUT` |
| `TX_DONE` | 4 | 清 `TxSize`，回 `IDLE` |
| `TX_TIMEOUT` | 5 | 清 `TxSize`，回 `IDLE` |
| `RX_START` | 6 | `StartRx`，`set_rx_with_timeout_in_rtc_step(最大步数)` |
| `RX_ING` | 7 | 等待 `RX_DONE` |
| `RX_DONE` | 8 | 读缓冲区状态 + 读数据，回 `IDLE` |

三条关键行为：

1. **中断与相位解耦**：`SM()` 先看 `ExtiFlag`，为 1 就只做 `ExtiHandle()`，本轮不再推进别的状态。中断里只置标志，SPI 与状态迁移都在主循环。
2. **相位校验**：`TX_DONE` / `TX_TIMEOUT` 只在 `Stat == TX_ING` 时生效，`RX_DONE` 只在 `RX_ING` 时生效。迟到的中断或上电残留的 IRQ 会被丢掉，不会把状态带偏。
3. **接收自维持**：`RX_DONE` 处理完回 `IDLE`，下一轮 `IdleHandle` 立刻转 `RX_START`，不需要上层反复调 `TryRx` 或重新触发接收。

出错自愈：连续 3 次 `get_and_clear_irq_status` 失败（`BSP_LORA_TRY_EXTI_HANDLE_CNT_MAX`），会清标志、清计数并回 `INIT`，靠硬件复位把 SPI 从异常状态里拉回来。

## 初始化序列

`Init()` 的 13 步顺序不能调整，`set_pkt_type` 之前的调制/包参数命令会被芯片拒绝：

```text
 1 llcc68_reset()                       硬件复位 + 等 BUSY
 2 llcc68_wakeup()                      NSS 唤醒脉冲 + 等 BUSY
 3 llcc68_set_standby(STDBY_RC)
 4 llcc68_set_reg_mode(DC_DC)
 5 llcc68_set_pkt_type(LORA)
 6 llcc68_set_rf_freq(470 MHz)
 7 llcc68_cal_img_in_mhz(470, 510)      镜像频率校准
 8 llcc68_set_pa_cfg(&PaCfgParams)
 9 llcc68_set_tx_params(22 dBm, RAMP_200_US)
10 llcc68_set_buffer_base_address(0x00, 0x00)
11 llcc68_set_lora_mod_params(&ModParamsLora)
12 llcc68_set_lora_pkt_params(&PktParamsLora)
13 llcc68_set_dio_irq_params(IRQ_ALL, IRQ_ALL, IRQ_NONE, IRQ_NONE)
```

任何一步失败都直接返回对应的 `BSP_LORA_RET_ERROR_PROCESS_FUNC_*`，状态停在这一轮不会推进。

## 空口参数

两块板必须完全一致，否则表现为「发得出去、收不到」。

| 参数 | 取值 | 位置 |
|------|------|------|
| 频点 | 470 MHz（`470 * 100 * 10000UL` Hz） | `FREQ_HZ` |
| 扩频因子 | SF9 | `ModParamsLora.sf` |
| 带宽 | 125 kHz | `ModParamsLora.bw` |
| 编码率 | 4/5 | `ModParamsLora.cr` |
| 低速率优化 | 关 | `ModParamsLora.ldro` |
| 前导码 | 8 符号 | `PREAMBLE_SYMB` |
| 包头 | 显式 | `header_type` |
| CRC | 开 | `crc_is_on` |
| IQ | 不反转 | `invert_iq_is_on` |
| 发射功率 | 22 dBm | `TX_PWR_DBM` |
| PA 配置 | `pa_duty=0x04, hp_max=0x07, device_sel=0x00, pa_lut=0x01` | `PaCfgParams` |
| 缓冲基址 | TX / RX 都是 `0x00` | `TX_BASE_ADDR` / `RX_BASE_ADDR` |
| DIO1 触发源 | `LLCC68_IRQ_ALL` | 第 13 步 |
| 同步字 | 未显式配置，用芯片默认值 | — |

发送时 `StartTx()` 会用 `TxSize` 重设一次 `pkt_params`（接收时用的是 255），这是显式包头的必需动作，不要删。

## 注意

- **半双工**：芯片同一时刻只能处于 STDBY / TX / RX 之一。`ReadyTx()` 只是把数据放进 `TxBuf` 并把状态改成 `TX_START`，真正发射在下一次 `SM()`；正在接收时提交会覆盖接收窗口，业务上要自己排时序。
- **`TxSize` 是脏标志**：非 0 时 `ReadyTx()` 返回 `BUF_TX_DIRTY`。所有发送失败分支和 `TX_DONE` / `TX_TIMEOUT` 都会清 `TxSize`，否则再也发不出去。
- **接收缓冲只有 255 字节**：`RxBuf` 在一帧新数据到来时被覆盖。`TryRx()` 不取走就会丢上一帧，网关 Demo 每 100 ms 取一次。
- **DIO1 是电平镜像**：IRQ 标志不清，DIO1 一直为高，上升沿不再触发。所以 `ExtiHandle()` 第一件事就是 `get_and_clear_irq_status`。
- **BUSY 必须先等低**：每次 SPI 事务前都要确认 BUSY 已拉低，否则命令被芯片丢弃，表现为「SPI 有波形、模组无反应」。
- **调试建议**：把 `Stat` 与最近一次错误码打到 OLED，能直接看出卡在初始化、发送还是接收；`Stat` 在 `TX_ING` / `RX_ING` 之间来回跳说明状态机在跑，收不到包时再查天线、频点与同步字。
- 延时不使用 `HAL_Delay()`，用 `BSP_DELAY_Us/Ms`。
