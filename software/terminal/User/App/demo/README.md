# App demo

临时验证入口，不属于产品逻辑。里面的函数只在 `APP_MAIN_Init()` 的「示例」区手动打开。

## 函数

| 函数 | 作用 | 状态 |
|------|------|------|
| `APP_DEMO_BSP_DEBUG_TxRxDemo()` | USART1 回环：收到什么发回什么 | 可用，**内部 `while(1)` 不返回** |
| `APP_DEMO_BSP_LORA_InitDemo()` | LoRa 初始化验证 | 空实现，待补 |
| `APP_DEMO_BSP_LORA_TxRxDemo()` | LoRa 收发验证 | 空实现，待补 |

## 打开方式

在 [app_main.c](../main/app_main.c) 的「示例」区取消注释：

```c
APP_DEMO_BSP_LORA_InitDemo();
// APP_DEMO_BSP_DEBUG_TxRxDemo();
```

## 调试口回环的三个注意点

1. `BSP_DEBUG_ReadyTx()` 只把数据放进发送缓冲，**不会立即发**。发送状态机至少要跑两次 `BSP_DEBUG_SM()`：第一次 `IDLE → READY`，第二次才真正调 `HAL_UART_Transmit_IT`。demo 的 `while(1)` 每轮都调所以没问题；写在别处时要么连调两次，要么等下一轮主循环。
2. 不要在这里用 `printf`。`printf` 经 `__io_putchar()` 走阻塞发送，会和 `HAL_UART_Transmit_IT` 抢同一个 USART1，表现为丢字或 `HAL_BUSY`。
3. 接收缓冲只有 64 B，而 `bsp_debug` 的接收缓冲是 1024 B。一次收到超过 64 B 就会写穿栈上的 `RxBuf`，只适合短帧调试。

## 清理

产品化时整个目录可以从工程里排除，或至少保证「示例」区全部注释掉。`while(1)` 的 demo 一旦被打开，主循环、OLED 刷新、后续状态机都不会再执行。
