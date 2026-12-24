# Bsp delay

用 Cortex-M3 内核的 DWT 周期计数器做微秒级延时与时间戳，不占用定时器，也不依赖 SysTick。

## 原理

| 项 | 值 |
|----|----|
| 计数源 | `DWT->CYCCNT`，每个 CPU 时钟加 1 |
| 时钟 | HCLK = 72 MHz（`SystemClock_Config` 中 PLL ×9），即 72 拍 = 1 μs |
| 使能 | `CoreDebug->DEMCR |= TRCENA`，`DWT->CTRL |= CYCCNTENA` |
| 位宽 | 32 位，72 MHz 下约 59.65 s 回绕一次 |

## 64 位扩拍

```c
static uint64_t CyccntTotal;   /* 累计拍数 */
static uint32_t CyccntLast;    /* 上次读到的 CYCCNT */
```

取时间戳前先调 `BSP_DELAY_RefreshCyccnt()`：把 `Now - CyccntLast`（无符号减法，天然兼容 32 位回绕）累加到 64 位总量。所以两次调用之间即使回绕也不会算错，但时间戳只在真正调用 `GetUsStamp/GetSStamp` 时推进。

## 接口

| 函数 | 说明 |
|------|------|
| `BSP_DELAY_Init(void)` | 打开 TRCENA 与 CYCCNT，计数器清零；**必须最先调用**，后续所有模块的微秒等待都依赖它 |
| `BSP_DELAY_Us(uint32_t Us)` | 忙等若干微秒 |
| `BSP_DELAY_Ms(uint32_t Ms)` | 内部按 1000 μs 循环，规避单次乘法溢出 |
| `BSP_DELAY_S(uint32_t S)` | 内部按 1000 ms 循环 |
| `BSP_DELAY_GetUsStamp(void)` | 32 位微秒时间戳（`CyccntTotal / 72` 截断） |
| `BSP_DELAY_GetSStamp(void)` | 32 位秒时间戳（`CyccntTotal / 72e6` 截断） |

## 注意

- `BSP_DELAY_Us()` 里的 `Us * 72` 是 32 位乘法，`Us > 59652425`（约 59.6 s）时溢出，等出来的时间会变短甚至立即返回。要延更久请用 `BSP_DELAY_Ms()` 或 `BSP_DELAY_S()`。
- 两个 `Get*Stamp()` 都返回 `uint32_t`：微秒戳约 71.6 min 回绕一次，秒戳约 136 年才回绕。只适合做短间隔差值 `Now - Last`（无符号减法）。
- 忙等独占 CPU，中断里不要用长延时。
- `bsp_delay.h` 里 `BSP_DELAY_Init();` 是空参数表的旧式声明，与 `.c` 的 `BSP_DELAY_Init(void)` 不一致，建议补成 `(void)`。
