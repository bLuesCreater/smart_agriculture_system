# App demo

临时验证入口，不属于产品逻辑。里面的函数只在 `APP_MAIN_Init()` 的「示例」区手动打开。

## 函数

| 函数 | 作用 | 状态 |
|------|------|------|
| `APP_DEMO_BSP_DEBUG_TxRxDemo()` | USART1 回环：收到什么发回什么 | 可用，**内部 `while(1)` 不返回** |
| `APP_DEMO_BSP_LORA_GatewayDemo()` | LoRa 网关接收：轮询状态机并把状态打到 OLED | 可用，**内部 `while(1)` 不返回** |

## 打开方式

在 [app_main.c](../main/app_main.c) 的「示例」区取消注释：

```c
APP_DEMO_BSP_LORA_GatewayDemo();
// APP_DEMO_BSP_DEBUG_TxRxDemo();
```

## LoRa 网关接收 Demo

每轮固定顺序：`BSP_LORA_SM(&Stat)` → `BSP_LORA_TryRx(RxData, &RxSize)` → 画四行 → `COMPONENTS_OLED_Refresh()` → `BSP_DELAY_Ms(100)`。

| OLED 行 | 内容 | 判读 |
|---------|------|------|
| 第 1 行 `ST:%02d` | 状态机状态（本轮处理前的值） | `06/07` 为接收中，`02/03` 为发送，`01` 表示正在重新初始化 |
| 第 2 行 `ERR:%d` | 最近一次错误码 | `0` 表示状态机一直正常跑；持续非 0 说明 SPI / BUSY 有问题 |
| 第 3 行 `LEN:%d` | 最近一次成功接收的长度 | 保持上次成功的值，不会因为失败被清零 |
| 第 4 行 `D:%02X` | 载荷首字节 | 配合终端 Demo 的 `'T'`（0x54）判断是不是同一帧 |

两个注意点：

1. `BSP_LORA_TryRx()` 失败时不改 `*pSize`，所以 `LEN` 停在上次成功的值。想区分「从没收到」和「收到过」，看上电后 `LEN` 有没有从 0 变过。
2. `BSP_LORA_SM()` 连续 3 次读 IRQ 失败会自己回 `INIT` 重新初始化，此时 `ST` 会短暂变成 `01`。这是自愈逻辑，不是死机。

本 Demo 只收不发，网关下发应答要另加 `BSP_LORA_ReadyTx()`。

## 调试口回环的三个注意点

1. `BSP_DEBUG_ReadyTx()` 只把数据放进发送缓冲，**不会立即发**。发送状态机至少要跑两次 `BSP_DEBUG_SM()`：第一次 `IDLE → READY`，第二次才真正调 `HAL_UART_Transmit_IT`。demo 的 `while(1)` 每轮都调所以没问题；写在别处时要么连调两次，要么等下一轮主循环。
2. 不要在这里用 `printf`。`printf` 经 `__io_putchar()` 走阻塞发送，会和 `HAL_UART_Transmit_IT` 抢同一个 USART1，表现为丢字或 `HAL_BUSY`。
3. 接收缓冲只有 64 B，而 `bsp_debug` 的接收缓冲是 1024 B。一次收到超过 64 B 就会写穿栈上的 `RxBuf`，只适合短帧调试。

## 清理

产品化时整个目录可以从工程里排除，或至少保证「示例」区全部注释掉。`while(1)` 的 demo 一旦被打开，主循环、OLED 刷新、后续状态机都不会再执行。
