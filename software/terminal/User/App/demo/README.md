# App demo

临时验证入口，不属于产品逻辑。里面的函数只在 `APP_MAIN_Init()` 的「示例」区手动打开。

## 函数

| 函数 | 作用 | 状态 |
|------|------|------|
| `APP_DEMO_BSP_DEBUG_TxRxDemo()` | USART1 回环：收到什么发回什么 | 可用，**内部 `while(1)` 不返回** |
| `APP_DEMO_BSP_LORA_TerminalDemo()` | LoRa 终端上报：每 2 s 发一帧，状态打到 OLED | 可用，**内部 `while(1)` 不返回** |

## 打开方式

在 [app_main.c](../main/app_main.c) 的「示例」区取消注释：

```c
APP_DEMO_BSP_LORA_TerminalDemo();
// APP_DEMO_BSP_DEBUG_TxRxDemo();
```

## LoRa 终端上报 Demo

每轮 10 ms：`BSP_LORA_SM(&Stat)` → `BSP_LORA_TryRx()` → 每 200 轮（约 2 s）`BSP_LORA_ReadyTx()` 发一帧 → 每 10 轮（约 100 ms）刷屏。

帧格式两字节：`'T'`（0x54）+ `'0' + TxCnt % 10`，即 `"T0"`~`"T9"` 循环。`BSP_LORA_PACKET_SIZE_MAX` 是 255，本 Demo 只用来做链路验证。

| OLED 行 | 内容 | 判读 |
|---------|------|------|
| 第 1 行 `ST:%02d` | 状态机状态（本轮处理前的值） | 在 `02/03`（发送）与 `06/07`（接收）之间切换说明状态机在跑 |
| 第 2 行 `ERR:%d` | 最近一次错误码 | 一直为 `0` 表示没有命令失败 |
| 第 3 行 `TX:%d` | 成功提交的帧数 | 稳定递增说明发送链路正常；不动说明一直是 `BUF_TX_DIRTY` |
| 第 4 行 `RX:%d` | 最近一次收到的长度 | 网关下发应答后才会非 0，本 Demo 不回复 |

三个注意点：

1. `TxCnt` 只在 `ReadyTx()` 返回 `OK` 时自增，上一帧还没发完会返回 `BUF_TX_DIRTY`，下一轮再试，不会丢帧。
2. 发送期间芯片是半双工，`ST` 会短暂离开接收态；这是正常的，不是丢包。
3. `TX` 涨但 `ST` 从不出现 `05`（`TX_TIMEOUT`），说明射频发射是成功的；对端收不到要查空口参数与天线，见 [Bsp/lora/README.md](../../Bsp/lora/README.md)。

## 调试口回环的三个注意点

1. `BSP_DEBUG_ReadyTx()` 只把数据放进发送缓冲，**不会立即发**。发送状态机至少要跑两次 `BSP_DEBUG_SM()`：第一次 `IDLE → READY`，第二次才真正调 `HAL_UART_Transmit_IT`。demo 的 `while(1)` 每轮都调所以没问题；写在别处时要么连调两次，要么等下一轮主循环。
2. 不要在这里用 `printf`。`printf` 经 `__io_putchar()` 走阻塞发送，会和 `HAL_UART_Transmit_IT` 抢同一个 USART1，表现为丢字或 `HAL_BUSY`。
3. 接收缓冲只有 64 B，而 `bsp_debug` 的接收缓冲是 1024 B。一次收到超过 64 B 就会写穿栈上的 `RxBuf`，只适合短帧调试。

## 清理

产品化时整个目录可以从工程里排除，或至少保证「示例」区全部注释掉。`while(1)` 的 demo 一旦被打开，主循环、OLED 刷新、后续状态机都不会再执行。
