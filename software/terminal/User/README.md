# User 手写代码区

本目录存放 STM32CubeMX 不会生成、也不会覆盖的工程代码。`Core/` 与 `Drivers/` 由 CubeMX 管理，`User/` 只通过 `main.c` 的 `USER CODE` 段被调用。

## 分层

| 目录 | 职责 | 主要内容 |
|------|------|----------|
| `App/` | 业务逻辑：初始化、采样调度、原始帧解析、显示组帧 | `main/` 总入口、`protocol/` 帧换算、`it/` HAL 回调转发、`demo/` 临时验证 |
| `Bsp/` | 板级封装：本板上实际存在的引脚与外设 | LED、BEEP、按键、调试口、DWT 延时、ADC+DMA、光敏、LoRa（LLCC68） |
| `Components/` | 器件驱动：传感器、模组、显示屏 | DHT22、JW01-CO2、土壤湿度、SSD1306 OLED |
| `Common/` | 与硬件无关的通用模块 | 目前只有空的 `log/` |

理想依赖方向是 `App → Bsp / Components → HAL`，反向只能通过回调或状态表。当前实现有几处偏差，读代码时按实际为准：

| 位置 | 现状 |
|------|------|
| `Components/oled` | 直接使用 `hi2c1` 与 `HAL_I2C_*`，未经过 Bsp 封装 |
| `Components/dht22` | 直接 `HAL_GPIO_ReadPin/WritePin` 操作 PC15，微秒延时用 `BSP_DELAY_Us` |
| `Components/jw01_co2` | 直接把 `huart2` 交给 `HAL_UARTEx_ReceiveToIdle_IT` |
| `Components/*` → `app_protocol` | 三个器件都 include 了 `app_protocol.h`，下层引用了上层 |
| `Bsp/lora` | 直接持有 `&hspi1` 并调用 `HAL_SPI_*`、`HAL_GPIO_*`，这是板级层的本职，不算偏差 |
| `Common/log` | 只有空文件，日志实际仍用 `printf` 走 `bsp_debug` |

## 生命周期

```c
/* main.c */
/* USER CODE BEGIN Includes */
#include "app_main.h"
/* USER CODE END Includes */

  /* USER CODE BEGIN 2 */
  APP_MAIN_Init();
  /* USER CODE END 2 */

  while (1)
  {
    /* USER CODE BEGIN 3 */
    APP_MAIN_Task();
  }
```

`APP_MAIN_Init()` 只做模块初始化与启动，不放阻塞等待；`APP_MAIN_Task()` 每轮主循环调用一次，负责轮询状态机、取数、画屏。

## 当前实现状态

| 层 | 文件 | 状态 |
|------|------|------|
| `App/` | `main/app_main.c/.h` | 已实现：初始化 5 个模块，每轮读 4 路传感器并刷新 OLED |
| `App/` | `protocol/app_protocol.c/.h` | 已实现：JW01 校验、DHT22 校验与换算、GBK 拆字 |
| `App/` | `it/app_it.c/.h` | 已实现：EXTI / UART / I2C 的 HAL 回调转发 |
| `App/` | `demo/app_demo.c/.h` | 临时验证：调试口回环、LoRa 终端上报 Demo |
| `Bsp/` | `lora/bsp_lora.c/.h` + `lora/driver/` | 已实现：LLCC68 HAL、13 步初始化、收发状态机、DIO1 中断转发 |
| `Bsp/` | `led/bsp_led.c/.h` | 已实现：两路 PWM 调光 |
| `Bsp/` | `beep/bsp_beep.c/.h` | 已实现：PWM 调音量 |
| `Bsp/` | `debug/bsp_debug.c/.h` | 已实现：USART1 收发状态机 + `printf` 重定向 |
| `Bsp/` | `sw/bsp_sw.c/.h` | 已实现：按键状态表 + 按下/释放回调 |
| `Bsp/` | `delay/bsp_delay.c/.h` | 已实现：DWT CYCCNT 微秒延时与时间戳 |
| `Bsp/` | `dma/bsp_dma.c/.h` | 已实现：ADC1 双通道循环搬运 |
| `Bsp/` | `light_sensor/bsp_light_sensor.c/.h` | 已实现：光敏阻值换算勒克斯 |
| `Components/` | `dht22/components_dht22.c/.h` | 已实现：单总线读帧 + 2 s 帧间隔状态机 |
| `Components/` | `jw01_co2/components_jw01_co2.c/.h` | 已实现：USART2 空闲中断收帧 + 60 s 预热 |
| `Components/` | `soil/components_soil.c/.h` | 已实现：对数拟合换算 0~100 % |
| `Components/` | `oled/components_oled.c/.h` | 已实现：显存 + 按需刷新 + 字库 + 图片 |
| `Common/` | `log/common_log.c/.h` | 空文件，待实现 |

## 本板硬件资源

| 对象 | 引脚 | 外设 | 说明 |
|------|------|------|------|
| `LED2` | PA8 | TIM1_CH1 | PWM 调光，0~100 % |
| `LED3` | PB15 | TIM1_CH3（互补输出 CH3N） | 启动用 `HAL_TIMEx_PWMN_Start()` |
| `BEEP` | PB9 | TIM4_CH4 | PWM 调音量，0~100 % |
| `SW1` | PB12 | EXTI15_10 | 上下拉输入，上升沿与下降沿都触发 |
| `SW2` | PB13 | EXTI15_10 | 同上 |
| `DHT22` | PC15 | GPIO 开漏 + 上拉 | 单总线，软件时序读写 |
| `LIGHT_SENSOR` | PA0 | ADC1_IN0 | 光敏电阻分压 |
| `SOIL` | PA1 | ADC1_IN1 | 土壤电极分压 |
| `CO2_TX` / `CO2_RX` | PA2 / PA3 | USART2 | JW01-CO2，9600 8N1，仅接收 |
| `RXD` / `TXD` | PA9 / PA10 | USART1 | 调试口，115200 8N1 |
| `SCK` / `SDA` | PB6 / PB7 | I2C1 | SSD1306，地址 `0x3C`，400 kHz |
| `LORA_NSS` | PA4 | GPIO 推挽输出 | LLCC68 片选，上电默认拉高 |
| `LORA_SPI_SCK` / `LORA_MISO` / `LORA_MOSI` | PA5 / PA6 / PA7 | SPI1 | LLCC68，模式 0，预分频 32 约 2.25 MHz |
| `LORA_BUSY` | PB0 | GPIO 输入 | 每次 SPI 事务前必须等它变低 |
| `LORA_RESET` | PB1 | GPIO 推挽输出 | 硬件复位，低脉冲 1 ms |
| `LORA_DIO1` | PB10 | EXTI15_10 | 上升沿触发，转 `BSP_LORA_EXTI_Callback()` |

> USART1 的 User Label 与实际方向相反：`RXD` 标在 PA9（实际是 TX），`TXD` 标在 PA10（实际是 RX）。`bsp_debug` 只用外设句柄，不读这两个宏，所以不影响功能，但改引脚时别按名字判断。

### 外设关键参数

| 外设 | 配置 |
|------|------|
| 系统时钟 | HSE + PLL×9，SYSCLK/HCLK 72 MHz，APB1 36 MHz，APB2 72 MHz |
| TIM1 / TIM4 | `Prescaler = 71`、`Period = 999`，即 1 kHz；亮度/音量统一用 0~100 百分比，驱动内部换算 `CCR` |
| ADC1 | 扫描 + 连续转换，2 个规则通道（IN0/IN1），采样时间 239.5 周期，DMA1_Channel1 循环模式 |
| USART1 | 115200 8N1，收发；空闲中断收帧，中断发送 |
| USART2 | 9600 8N1，仅接收；空闲中断收帧 |
| I2C1 | 400 kHz，7 位地址；显存发送走 DMA1_Channel6 |

已使能的中断：`EXTI15_10`、`USART1`、`USART2`、`I2C1_EV`、`DMA1_Channel1`、`DMA1_Channel6`。

## 编译配置

`.cproject` 已加入 `User` 下全部 32 条 include 路径（`App/*`、`Bsp/*`、`Bsp/lora/driver`、`Components/*`、`Components/oled/font/size*`、`Common/log` 等）。新增子目录时要同步添加，否则头文件报 not found。项目内 `.c` 默认全部参与编译，不需要手动加入构建。

其他必要选项：

```text
-finput-charset=GBK -fexec-charset=GBK      # OLED 字库与中文字面量按 GBK 编码
-u _printf_float                            # 显示 %.2f 需要，去除后约省 7 KB Flash
```

Debug 配置默认 `-O0`，HAL 全量参与编译时 64 KB Flash 余量很小，加入 LoRa 驱动后曾出现 `region FLASH overflowed`。超容量时改优化等级（`-Os` / `-Og`）或去掉 `-u _printf_float`，不要靠删模块腾空间。

## 命名与返回码约定

| 对象 | 约定 | 示例 |
|------|------|------|
| 文件 | 层前缀 + 模块名，全小写 | `bsp_led.c`、`components_dht22.c` |
| 函数 | 模块名大写 + 动词/名词 | `BSP_LED_SetBrt()`、`APP_PROTOCOL_Dht22Raw2HumidityTemperature()` |
| 头文件保护 | 双下划线 + 模块名 | `__BSP_LED_H__` |
| 模块内部变量与函数 | 一律 `static`，不导出 | — |

目前存在两种返回风格，同一模块内只用一种：

**Bsp：结构体带错误码和业务数据**

```c
typedef enum
{
    BSP_LED_RESULT_MIN = 0,
    BSP_LED_RESULT_UNKNOW_ID,
    BSP_LED_RESULT_UNKNOW_BRT,
    BSP_LED_RESULT_SUCCESS,
    BSP_LED_RESULT_MAX
}
BSP_LED_RESULT_t;

typedef struct
{
    BSP_LED_RESULT_t result;
    BSP_LED_Brt_t    brt;
}
BSP_LED_RETURN_t;

BSP_LED_RETURN_t BSP_LED_SetBrt(BSP_LED_ID_t BSP_LED_ID, BSP_LED_Brt_t brt);
```

**Components：只返回状态枚举，数据通过出参带回**

```c
typedef enum
{
    COMPONENTS_DHT22_RET_OK,
    COMPONENTS_DHT22_RET_TIMEOUT,
    COMPONENTS_DHT22_RET_BUSY
}
COMPONENTS_DHT22_RET_t;

COMPONENTS_DHT22_RET_t COMPONENTS_DHT22_GetHumidityTemperature(COMPONENTS_DHT22_HumidityTemperature_t * pHumidityTemperature);
```

编号类枚举一律带 `_MIN = 0` 与 `_MAX` 哨兵，越界判断写成 `id <= XXX_MIN || id >= XXX_MAX`，新增器件只改枚举，不改判断逻辑。

默认不导出全局变量；现有例外：`BSP_SW_STATs[]`（中断写、主循环读，`volatile`）、`BSP_DMA_AdcRaw`（ADC 原始值只读指针）和 `COMPONENTS_OLED_IMAGE_p*`（图片常量指针）。

## 新增一个功能的固定流程

1. 在对应层建 `xxx.c/.h`，头文件只放数据结构、枚举和接口声明。
2. 在 `.h` 中声明 `XXX_Init()` / `XXX_SM()` / `XXX_Get()` 等接口。
3. `.c` 内部变量全部 `static`，头文件里不定义变量。
4. 由上层调用：Bsp 与 Components 由 `App/main` 调，Common 谁都可调。
5. 若新增了目录，补 include 路径后重新编译验证。

## 禁止事项

- 在 `User/` 里修改 `Core/` 生成的外设文件（重新生成会丢）。
- 在 `App/` 里直接写 `HAL_GPIO_WritePin` 这类寄存器级调用（`App/it` 的回调转发除外）。
- 在中断回调里做解析、组包、延时或打印。
- 用 `HAL_Delay()` 做业务等待（会阻塞整个主循环），需要延时时用 `BSP_DELAY_Us/Ms`。
- 新增代码时再制造 `Components → App` 的依赖；需要换算时把逻辑放进 `app_protocol` 或下沉到本层。

## 子目录说明

- [App/README.md](App/README.md)
- [Bsp/README.md](Bsp/README.md)
- [Components/README.md](Components/README.md)
- [Common/README.md](Common/README.md)
- [Components/oled/README.md](Components/oled/README.md)
