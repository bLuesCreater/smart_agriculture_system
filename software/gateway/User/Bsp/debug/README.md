# Bsp debug

USART1 上的收发通道：接收用空闲中断（`HAL_UARTEx_ReceiveToIdle_IT`），发送用中断方式。对外是一个可轮询的状态机，收发各有一个 1 KB 静态缓冲，调用方不直接碰 HAL。

## 硬件与配置

| 项 | 值 |
|----|----|
| 外设 | USART1 |
| 引脚 | PA9 = TX，PA10 = RX |
| 参数 | 115200，8 数据位，1 停止位，无校验，无流控 |
| 中断 | `USART1_IRQn`，优先级 0，已在 `MX_USART1_UART_Init` 的 MspInit 里使能 |

## 数据结构

```c
#define BUF_BYTES_SIZE 1024

typedef enum { BUF_STAT_IDLE, BUF_STAT_READY, BUF_STAT_BUSY, BUF_STAT_PEND } BUF_STAT_t;

static BUF_t  Bufs[BUF_ID_MAX];   /* Tx / Rx 各 1024 B，合计 2 KB .bss */
static Flag_t Flag;               /* TxBufStat / RxBufStat */
```

状态机代码都是 `static`，外部只能通过下表五个接口访问。

## 发送流程

| 当前状态 | 条件 | 动作 | 下一状态 |
|----------|------|------|----------|
| `IDLE` | `Size > 0` | 无（只登记，不发） | `READY` |
| `READY` | — | `HAL_UART_Transmit_IT()` | `BUSY` |
| `BUSY` | 发送完成中断 | `BSP_DEBUG_TxCpltCallback()` | `PEND` |
| `PEND` | — | 清空发送缓冲 | `IDLE` |

**`BSP_DEBUG_ReadyTx()` 之后至少两次 `BSP_DEBUG_SM()` 才会真正发出去**：第一次 `IDLE → READY`，第二次才从 `READY` 启动中断发送。这是「调了 `ReadyTx` 却没数据」最常见的原因。

## 接收流程

| 当前状态 | 动作 |
|----------|------|
| `IDLE` | 清接收缓冲 → `HAL_UARTEx_ReceiveToIdle_IT(..., BUF_BYTES_SIZE)` → 进 `BUSY` |
| `BUSY` | 等空闲事件；回调里记下本帧字节数并置 `PEND` |
| `PEND` | 调 `BSP_DEBUG_TryRx()` 取走数据，状态回 `IDLE`；下一轮 `SM()` 重新开接收 |

`TryRx()` 返回本帧字节数，没数据返回 0。数据被取走到下一轮 `SM()` 之间接收是关闭的，这段窗口里到的字节会丢。

## 接口

| 函数 | 说明 |
|------|------|
| `BSP_DEBUG_SM()` | 推进收发两个状态机，必须每轮调用 |
| `BSP_DEBUG_TryRx(uint8_t * Bytes)` | 取走一帧，返回字节数；无数据返回 0 |
| `BSP_DEBUG_ReadyTx(uint8_t * Bytes, uint16_t Size)` | 把数据放进发送缓冲，不立即发送 |
| `BSP_DEBUG_TxCpltCallback()` | 由 `HAL_UART_TxCpltCallback` 转发 |
| `BSP_DEBUG_RxEventCallback(uint16_t Size)` | 由 `HAL_UARTEx_RxEventCallback` 转发 |
| `__io_putchar(int ch)` | `printf` 重定向，弱符号，被 `Core/Src/syscalls.c` 的 `_write` 调用 |

## 与 printf 的关系

`printf` 走 `__io_putchar()`，内部是 `HAL_UART_Transmit(..., HAL_MAX_DELAY)` 的**阻塞**发送，和本模块的中断发送共用 USART1。两者不要同时使用，否则会出现 `HAL_BUSY`、丢字或顺序错乱。

浮点格式化（`%f`）当前**没有**链接进来：链接参数里没有 `-u _printf_float`，`gateway.map` 里也找不到 `_printf_float` 符号。要打印浮点得自己加这个链接选项（约 7 KB Flash），否则先用 `%d.%02d` 定点输出。

## 已知问题

| 问题 | 影响 | 建议 |
|------|------|------|
| `ReadyTx()` 不检查 `Size` | 超过 1024 会写穿静态缓冲 | 调用方保证长度，或在函数内截断 |
| `TxSM` 不检查 `HAL_UART_Transmit_IT` 返回值 | 返回 `HAL_BUSY` 时状态已置 `BUSY`，但没有真正发送，永远等不到完成回调 | 非 `HAL_OK` 时退回 `IDLE` |
| `RxSM` 不检查 `ReceiveToIdle_IT` 返回值 | 启动失败时状态仍是 `BUSY`，接收停摆 | 同上 |
| 没有 `HAL_UART_ErrorCallback` 转发 | 出错后发送状态机停在 `BUSY`，调试口静默失效 | 在 `app_it.c` 补转发 |

## 资源占用

| 项 | 大小 |
|----|------|
| 收发缓冲 | 2 × 1024 B，`.bss` |
| 栈 | 状态机本身不占栈，`SM()` 帧很小 |
