# App it

HAL 弱回调的实现集中在这里，函数体只做一件事：判断是哪个外设，转给对应的 Bsp 或 Components 函数。不做解析，不赋值业务变量。

## 回调一览

| HAL 回调 | 判断条件 | 转发目标 | 状态 |
|----------|----------|----------|------|
| `HAL_GPIO_EXTI_Callback` | `LORA_DIO1_Pin`（PB10） | `BSP_LORA_EXTI_Callback` | 可用 |
| `HAL_I2C_MasterTxCpltCallback` | `I2C1` | `COMPONENTS_OLED_MasterTxCpltCallback` | 可用 |
| `HAL_I2C_ErrorCallback` | `I2C1` | `COMPONENTS_OLED_MasterErrorCallback` | 可用 |
| `HAL_UART_TxCpltCallback` | `USART1` | `BSP_DEBUG_TxCpltCallback` | 可用 |
| `HAL_UARTEx_RxEventCallback` | `USART1` | `BSP_DEBUG_RxEventCallback(Size)` | 可用 |
| 同上 | `USART2` | 无 | 预留，`main.c` 未初始化 USART2 |
| `HAL_UART_RxCpltCallback` | — | 无 | 空实现，接收统一走 `ReceiveToIdle_IT` 的 Ex 版本 |
| `HAL_UART_ErrorCallback` | `USART1` / `USART2` | 无 | **空实现，见下** |

## 关于 DIO1 中断

`BSP_LORA_EXTI_Callback()` 里只做一件事：`ExtiFlag = 1`。读 IRQ 寄存器、迁移状态都在 `BSP_LORA_SM()` 里完成，因为 SPI 事务不能在中断里阻塞等待 BUSY。

DIO1 是 IRQ 标志的电平镜像：标志没清就一直保持高，上升沿不会再触发，事件就丢了。所以这里必须只置标志、尽快退出，让主循环去清 IRQ。

## 关于 Size 参数

`HAL_UARTEx_RxEventCallback` 的 `Size` 是本次实际收到的字节数（空闲事件触发），必须原样传给 `BSP_DEBUG_RxEventCallback()`，否则接收状态机不知道这一帧有多长。

## 已知问题

`HAL_UART_ErrorCallback` 里 USART1 分支为空。`bsp_debug` 的发送状态机进入忙态（`BUF_STAT_BUSY`）后，只有发送完成回调能把它拉回空闲；一旦发生溢出/帧错误，调试口就永久卡死、不再发送。

修法：在这里补一条转发，例如给 `bsp_debug` 增加 `BSP_DEBUG_ErrorCallback()`，内部把 `TxBufStat` 和 `RxBufStat` 复位成 `IDLE` 并清缓冲。

## 约束

- 只转发，不在中断里做协议解析、不做显示刷新。
- 判断外设用 `huart->Instance == USARTx` / `hi2c->Instance == I2Cx`，不要比较全局句柄地址。
- 中断里调用的转发函数必须足够短，不能有等待和循环。
- 新增或改变转发关系时，同步更新对应模块的 README。
