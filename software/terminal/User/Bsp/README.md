# Bsp 板级层

把这块终端板上真实存在的引脚和外设封装成函数。上层不关心 GPIO 端口、通道号与电平极性，只调用 `BSP_LED_SetBrt()` 这类接口。

## 文件

| 文件 | 内容 | 状态 |
|------|------|------|
| `led/bsp_led.c/.h` | 两路 LED 的 PWM 调光 | 已实现 |
| `beep/bsp_beep.c/.h` | 蜂鸣器 PWM 调音量 | 已实现 |
| `debug/bsp_debug.c/.h` | USART1 收发状态机、缓冲、`printf` 重定向 | 已实现 |
| `sw/bsp_sw.c/.h` | 两个按键的状态表与回调 | 已实现 |
| `delay/bsp_delay.c/.h` | DWT CYCCNT 微秒延时与秒/微秒时间戳 | 已实现 |
| `dma/bsp_dma.c/.h` | ADC1 双通道循环搬运，导出原始值指针 | 已实现 |
| `light_sensor/bsp_light_sensor.c/.h` | 光敏电阻分压换算光照强度 | 已实现 |
| `lora/bsp_lora.c/.h` | LLCC68 初始化、收发状态机、DIO1 中断 | 已实现，见 [lora/README.md](lora/README.md) |

没有 `bsp_it.c`：HAL 回调统一实现在 [../App/it/app_it.c](../App/it/app_it.c)，再转发到本层各模块。

## 各模块要点

### bsp_led —— PWM 调光

用属性表把 LED 编号映射到定时器通道，新增 LED 只改表：

```c
static const LED_t LEDs[BSP_LED_ID_MAX] = {
    [BSP_LED_ID_2] = { .htim = &htim1, .channel = TIM_CHANNEL_1 },  /* PA8  */
    [BSP_LED_ID_3] = { .htim = &htim1, .channel = TIM_CHANNEL_3 },  /* PB15 */
};
```

`BSP_LED_SetBrt()` 把 0~100 的亮度换算成 `CCR = brt * ARR / 100` 写入比较寄存器，不写死 ARR，改周期不用改驱动。`TurnOn`/`TurnOff` 是 100/0 的封装，`Toggle` 按 `100 - 当前亮度` 翻转。

LED3 走 TIM1 的互补通道，`BSP_LED_Start()` 里用 `HAL_TIMEx_PWMN_Start(&htim1, TIM_CHANNEL_3)`，与 LED2 的 `HAL_TIM_PWM_Start()` 不同。

### bsp_beep —— PWM 调音量

单实例，`&htim4` 的 `TIM_CHANNEL_4`（PB9）。接口与 LED 同构：`Start`、`SetVol`、`GetVol`、`ToggleVol`，另有语义化的 `Ring`（100）与 `Mute`（0）。

### bsp_debug —— 调试串口状态机

USART1（PA9/PA10，115200 8N1），收发各一块 1024 字节缓冲，四态机管理：

```text
IDLE -> READY -> BUSY -> PEND -> IDLE
```

| 接口 | 作用 |
|------|------|
| `BSP_DEBUG_SM()` | 状态机节拍，必须每轮主循环调用 |
| `BSP_DEBUG_ReadyTx(buf, size)` | 把待发数据拷进发送缓冲，下一轮状态机自动发 |
| `BSP_DEBUG_TryRx(buf)` | 有完整一帧则拷出并返回字节数，否则返回 0 |
| `BSP_DEBUG_TxCpltCallback()` | 发送完成回调，由 `app_it.c` 转发 |
| `BSP_DEBUG_RxEventCallback(size)` | 接收空闲回调，由 `app_it.c` 转发 |

接收用 `HAL_UARTEx_ReceiveToIdle_IT()`，靠"空闲中断"判定一帧结束，不需要逐字节超时。`__io_putchar()` 在此模块重定向了 `printf`，底层是阻塞发送，仅供调试。

`BSP_DEBUG_ReadyTx()` 不检查长度，超过 1024 字节会越界，调用方自己保证。

### bsp_sw —— 按键

`BSP_SW_STATs[]` 是导出的 `volatile` 状态表，中断写、主循环读：

```c
extern volatile BSP_SW_STAT_t BSP_SW_STATs[BSP_SW_ID_MAX];
```

`app_it.c` 的 `HAL_GPIO_EXTI_Callback()` 按引脚号区分 SW1/SW2，再读电平判断按下还是释放，只改状态表，不做任何处理。引脚配置为上下拉输入、上升沿与下降沿都触发。

### bsp_delay —— DWT 计时

打开 `CoreDebug->DEMCR` 的 TRCENA 与 `DWT->CYCCNT`，用 CPU 周期做基准：

| 接口 | 作用 |
|------|------|
| `BSP_DELAY_Init()` | 使能 CYCCNT，必须在任何延时/时间戳之前调用 |
| `BSP_DELAY_Us/Ms/S()` | 忙等延时，精度取决于主频（72 MHz 下 1 μs = 72 拍） |
| `BSP_DELAY_GetUsStamp()` | 返回 32 位微秒时间戳，约 71.6 min 回绕 |
| `BSP_DELAY_GetSStamp()` | 返回 32 位秒时间戳 |

内部用 `uint64_t CyccntTotal` 累加 32 位计数器的增量，保证超过 59.65 s 后仍连续。取时间戳时应像 DHT22、JW01 那样做差值比较，不要直接比大小。

### bsp_dma —— ADC 循环搬运

ADC1 扫描 IN0（PA0 光敏）与 IN1（PA1 土壤），连续转换，`DMA1_Channel1` 循环模式把结果写进 `AdcRaw[2]`：

```c
static volatile uint16_t AdcRaw[2] = {0};

const BSP_DMA_AdcRaw_t BSP_DMA_AdcRaw = {
    .pLightSensor = AdcRaw + 0,
    .pSoil        = AdcRaw + 1
};
```

`BSP_DMA_InitLightSensorSoil()` 先做 ADC 校准再启动 DMA，调用一次即可。上层通过 `BSP_DMA_AdcRaw.pLightSensor` / `.pSoil` 直接读最新采样值，永远返回最近一次转换结果，不会阻塞。

### bsp_light_sensor —— 光敏电阻

读取 `*BSP_DMA_AdcRaw.pLightSensor`，按分压公式反推阻值，再用拟合式换算：

```c
PinV  = adc * 3.3 / 0xFFF;          /* 12 位 ADC */
LS1   = R9 * PinV / (3.3 - PinV);   /* R9 = 10 kΩ */
Lux   = 1.5e7 / powf(LS1, 1.54) + 0.5;
```

系数 `1.5e7` / `1.54` 与分压电阻 `R9` 都写在函数体内，换板只改这几处常量。`PinV` 接近 3.3 V 时分母趋零，阻值会溢出，实际使用中光敏分压不会顶到电源，暂不做饱和保护。

### bsp_lora —— LLCC68 收发

SPI1（SCK PA5 / MISO PA6 / MOSI PA7）加 NSS PA4、BUSY PB0、RESET PB1、DIO1 PB10，引脚宏全在 `Core/Inc/main.h` 的 `LORA_*`。`driver/` 是 Semtech 官方驱动，`llcc68_hal.c` 负责 BUSY 等待与 SPI 时序，`bsp_lora.c` 负责 13 步初始化与状态机。

| 接口 | 作用 |
|------|------|
| `BSP_LORA_SM(&Stat)` | 状态机节拍，必须每轮调用，`Stat` 带回本轮处理前的状态 |
| `BSP_LORA_ReadyTx(buf, size)` | 提交一帧待发数据（1~255 字节），成功返回 `OK` 才会真正排队发送 |
| `BSP_LORA_TryRx(buf, &size)` | 取走一帧已收到的数据，成功才更新 `size` |
| `BSP_LORA_EXTI_Callback(pin)` | DIO1 上升沿回调，由 `app_it.c` 转发，只置标志 |

本模块与本板其他 Bsp 不同：返回 `BSP_LORA_Ret_t` 枚举而不是 `RETURN_t` 结构体，因为收发数据通过入参缓冲带回。半双工、DIO1 电平镜像、空口参数一致性等细节见 [lora/README.md](lora/README.md)。

## 接口范式

```c
typedef struct
{
    BSP_LED_RESULT_t result;   /* 错误码 */
    BSP_LED_Brt_t    brt;      /* 需要回读的数据 */
}
BSP_LED_RETURN_t;

BSP_LED_RETURN_t BSP_LED_Start(void);
BSP_LED_RETURN_t BSP_LED_SetBrt(BSP_LED_ID_t BSP_LED_ID, BSP_LED_Brt_t brt);
BSP_LED_RETURN_t BSP_LED_TurnOn(BSP_LED_ID_t BSP_LED_ID);
```

统一返回结构体而不是裸 `int`：错误码与业务数据一次带出，调用方按 `result` 判断。编号枚举带 `_MIN`/`_MAX` 哨兵，越界判断统一写 `id <= XXX_MIN || id >= XXX_MAX`。

例外：`bsp_debug`、`bsp_delay`、`bsp_dma`、`bsp_light_sensor` 不涉及编号与业务回读，直接返回 `void` 或 `uint16_t`，不套 `RETURN_t`。

## 引脚来源

配好引脚并设置 User Label 后，CubeMX 会在 `Core/Inc/main.h` 生成 `LED2_Pin`、`LED2_GPIO_Port`、`SW1_Pin` 这类宏。Bsp 直接使用这些宏，不要在 `.c` 里写死 `GPIOB` / `GPIO_PIN_12`，否则改板就要改驱动。当前的引脚对应关系见 [../README.md](../README.md) 的硬件资源表。

## 约束

- 只 include `main.h`、`gpio.h`、`tim.h`、`usart.h`、`adc.h`、`i2c.h`、本层头文件和 `common_*.h`，不能 include `app_*.h`。
- 中断回调留在 `app_it.c`，且只做置标志、写缓冲，处理交给 App。
- 不做业务判断（例如"温度超阈值就开蜂鸣器"属于 App）。
- 初始化/启动函数保持幂等，允许重复调用。
- 不用 `HAL_Delay()`，需要延时时用 `BSP_DELAY_Us/Ms`。

## 新增一个外设

1. 在 CubeMX 中配置引脚与外设，设置 User Label，重新生成代码。
2. 建 `bsp_xxx.c/.h`，实现 `BSP_XXX_Start()` 与读写接口，返回结构体带错误码。
3. 在 `APP_MAIN_Init()` 中调用启动函数。
4. 若涉及中断，把 HAL 回调加到 `app_it.c` 里转发到本模块，不要在 `stm32f1xx_it.c` 的 `USER CODE` 段里写业务。
5. 在 `.cproject` 补新目录的 include 路径。
