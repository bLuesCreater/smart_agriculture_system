# Components 器件层

传感器、模组与显示屏的驱动。同一份驱动换板时只改通信接口，业务判断全留在 App。

## 文件

| 文件 | 器件 | 通信方式 | 状态 |
|------|------|----------|------|
| `dht22/components_dht22.c/.h` | DHT22 温湿度 | 单总线，PC15 软件时序 | 已实现 |
| `jw01_co2/components_jw01_co2.c/.h` | JW01-CO2 二氧化碳 | USART2，9600 8N1 | 已实现 |
| `soil/components_soil.c/.h` | 土壤湿度电极 | ADC1_IN1（PA1） | 已实现 |
| `oled/components_oled.c/.h` | SSD1306 128×64 OLED | I2C1，400 kHz，DMA 发送 | 已实现，详见 [oled/README.md](oled/README.md) |

## 各模块要点

### components_dht22 —— 单总线温湿度

- `COMPONENTS_DHT22_GetHumidityTemperature()` 一次完整读帧：拉低 1 ms 起始信号 → 等回应 → 逐位读 40 bit → 等总线释放。
- 每一位靠"低电平结束 + 40 μs 后采样高电平长度"判 0/1；每个等待都用 `BSP_DELAY_GetUsStamp()` 做 1 ms 超时。
- `COMPONENTS_DHT22_SM()` 不读数据，只做帧间隔：出错或读完后置 `STAT_FRAME_GAP`，满 2 s 才回到 `STAT_READABLE`，避免越界重复读。
- 返回 `OK` / `TIMEOUT` / `BUSY`；`BUSY` 表示还在帧间隔，不是错误。
- 读取过程是阻塞的，单次约 4~5 ms，只在 `APP_MAIN_Task()` 里调用。

### components_jw01_co2 —— 串口二氧化碳

- `Start()` 先启动 `HAL_UARTEx_ReceiveToIdle_IT(&huart2, RxBuf, 3 * 6)`，接收缓冲是 3 帧长度。
- `COMPONENTS_JW01_CO2_RxEventCallback()` 由 `app_it.c` 转发，只负责重启空闲中断接收。
- 状态机 `IDLE → PREHEAT → BUSY`：上电预热 60 s，期间 `GetCO2Concentration()` 返回 `UNREADY`。
- 取数时把缓冲拷贝一份，再扫描 `0x2C` 帧头，交给 `APP_PROTOCOL_Jw01Co2Raw2CO2Concentration()` 校验地址与校验和。
- 找不到合法帧返回 `NO_RAW`；注意校验失败时协议函数返回 0，当前实现直接当浓度 0 用，没有额外区分。

### components_soil —— 土壤湿度

- 读 `*BSP_DMA_AdcRaw.pSoil`，按 10 kΩ 分压反推电极等效电阻，再用线性对数拟合：

```c
SoilMoisture = -31.85 * logf(SoilR) + 392.5;   /* K = -31.85, Y = 392.5 */
```

- 结果钳在 0~100，输出 `float` 百分比。
- 拟合系数写在 `.c` 顶部宏里，换探头只改 `K` / `Y` 与分压电阻。

## 接口风格

本层统一「返回状态枚举 + 出参带数据」：

```c
typedef enum
{
    COMPONENTS_DHT22_RET_OK,
    COMPONENTS_DHT22_RET_TIMEOUT,
    COMPONENTS_DHT22_RET_BUSY
}
COMPONENTS_DHT22_RET_t;

void COMPONENTS_DHT22_SM(void);
COMPONENTS_DHT22_RET_t COMPONENTS_DHT22_GetHumidityTemperature(COMPONENTS_DHT22_HumidityTemperature_t * pHumidityTemperature);
```

OLED 例外，用 `COMPONENTS_OLED_Ret_t` 区分 `BUSY` / `TIMEOUT` / `ERROR` / `OVERFLOW` / `UNKNOW`，因为绘图接口有参数校验与查字失败两种错误。

## 分层现状

```text
App -> Components -> Bsp（bsp_dma / bsp_delay）-> HAL
```

但三个模块目前都直接碰了 HAL，且反向 include 了 `app_protocol.h`：

| 模块 | 直接依赖 |
|------|----------|
| `dht22` | `HAL_GPIO_ReadPin/WritePin`（PC15）、`bsp_delay`、`app_protocol` |
| `jw01_co2` | `huart2` + `HAL_UARTEx_ReceiveToIdle_IT`、`bsp_delay`、`app_protocol` |
| `soil` | `bsp_dma`、`math.h` |
| `oled` | `hi2c1` + `HAL_I2C_*`、`app_protocol` |

要收敛到严格分层，需要把帧解析下沉到本层或 `Common`，并为 I2C、USART2 补 Bsp 封装。当前以功能跑通为准，新增器件时不要继续扩大这类依赖。

## 约束

- 不做业务判断，只负责"读出来并换算成物理量"。
- 时序要求高的器件（单总线）可在本层用 `BSP_DELAY_Us` 实现微秒延时，禁止 `HAL_Delay()`。
- 器件地址、量程、校准系数写在 `.c`/`.h` 的宏里，方便换型号。
- 采样周期由 `app_main.c` 决定，本层不自建长周期节拍（帧间隔状态机除外）。
- 中断回调只置标志或重启接收，解析放在 `*_Get*()` 里。

## 新增器件

1. 建 `components_xxx.c/.h`，文件名与器件型号对应。
2. 在 `.h` 定义数据结构、返回枚举、接口函数。
3. 在 `.c` 中用 `static` 保存状态机上下文，通过 Bsp 接口或外设句柄收发。
4. 在 `APP_MAIN_Init()` 初始化、在 `APP_MAIN_Task()` 轮询 `*_SM()`。
5. 补 `.cproject` 的 include 路径。
