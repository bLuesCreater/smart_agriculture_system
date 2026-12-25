# App 应用层

业务逻辑层：决定初始化什么、什么时候采、数据怎么换算、屏幕上怎么摆。本层不直接操作引脚（`it/` 的回调转发除外）。

## 文件

| 文件 | 职责 | 状态 |
|------|------|------|
| `main/app_main.c/.h` | 应用总入口，`APP_MAIN_Init()` / `APP_MAIN_Task()` | 已实现 |
| `protocol/app_protocol.c/.h` | JW01-CO2 校验、DHT22 校验与换算、GBK 拆字 | 已实现 |
| `it/app_it.c/.h` | HAL 中断回调实现，转发到 Bsp / Components | 已实现 |
| `demo/app_demo.c/.h` | 临时验证入口，不属于产品逻辑 | 调试口回环、LoRa 终端上报 Demo |

## 对外接口

`app_main.h` 是唯一入口，只暴露两个函数：

```c
void APP_MAIN_Init(void);
void APP_MAIN_Task(void);
```

`app_it.h` 只 include `main.h`，其函数体实现的是 HAL 的弱回调，无需调用方声明。

## 当前实现

```c
void APP_MAIN_Init(void)
{
    BSP_DELAY_Init();                       /* DWT 计时，后续所有微秒等待都靠它 */
    BSP_DMA_InitLightSensorSoil();          /* ADC 校准并启动双通道循环搬运 */
    COMPONENTS_OLED_Init();                 /* 发初始化命令表 + 清屏 */
    BSP_LED_Start();
    BSP_BEEP_Start();

    APP_DEMO_BSP_LORA_TerminalDemo();       /* 示例区：LoRa 上报 Demo，while(1) 不返回 */
}

void APP_MAIN_Task(void)
{
    BSP_DEBUG_SM();                         /* 调试口收发状态机，必须每轮调用 */
    COMPONENTS_JW01_CO2_SM();               /* CO2 预热/就绪状态机 */
    COMPONENTS_DHT22_SM();                  /* DHT22 帧间隔状态机 */

    /* 取数 */
    COMPONENTS_JW01_CO2_GetCO2Concentration(&CO2Concentration);
    COMPONENTS_DHT22_GetHumidityTemperature(&HumidityTemperature);
    BSP_LIGHT_SENSOR_GetLightIntensity(&LightIntensity);
    COMPONENTS_SOIL_GetSoilMoisture(&SoilMoisture);

    /* 5 行 12 号字，行距 12 px，y = 2 / 14 / 26 / 38 / 50 */
    COMPONENTS_OLED_FomatDrawSentence(0, 2, 12, ..., "湿度: %05.2f %%RH", HumidityTemperature.Humidity);
    COMPONENTS_OLED_FomatDrawSentence(0, 14, 12, ..., "温度: %03.2f C", HumidityTemperature.Temperature);
    COMPONENTS_OLED_FomatDrawSentence(0, 26, 12, ..., "CO2浓度: %04u ppm", CO2Concentration);
    COMPONENTS_OLED_FomatDrawSentence(0, 38, 12, ..., "光照: %04u Lux", LightIntensity);
    COMPONENTS_OLED_FomatDrawSentence(0, 50, 12, ..., "土壤湿度: %03.0f %%", SoilMoisture);

    COMPONENTS_OLED_Refresh();              /* 内容没变时立即返回 */
}
```

三处注意：

- 三个 `*_SM()` 是各模块的节拍，删掉串口或传感器就不工作，每轮都要调用。
- 返回值为 `OK` 之外时跳过对应行，不画脏数据：DHT22 忙/超时就不刷温湿度，CO2 预热未完成就不刷浓度。
- 本任务里有两处阻塞：DHT22 单总线读取（约 4~5 ms）和 OLED 等待 DMA 完成（数据变化时约 23 ms，超时上限 100 ms）。单轮最坏在 30 ms 量级，后续接入更多器件时要拆成独立状态机。

> 示例区目前打开的是 `APP_DEMO_BSP_LORA_TerminalDemo()`，它内部是 `while(1)`，所以上面的采样与显示流程暂时不会运行。做 LoRa 联调时保持现状，恢复传感器显示时把示例区整行注释掉即可。

## 数据流

```text
ADC1 IN0/IN1 --DMA1_CH1 循环--> AdcRaw[] --> bsp_light_sensor ┐
                                                            ├--> app_main 组 5 行
USART2 --空闲中断--> components_jw01_co2 --> app_protocol ──┤
PC15   --软件时序--> components_dht22     --> app_protocol ──┤
ADC1 IN1 ----------> components_soil ------------------------┘
                                                            ↓
                        components_oled 显存 Gram --> Refresh --I2C1 DMA--> SSD1306
```

串口与总线的处理方式统一为「中断只置状态，主循环再处理」：

- `bsp_debug`：中断回调把缓冲区状态置为 `BUF_STAT_PEND`，搬运在 `BSP_DEBUG_SM()` 与 `BSP_DEBUG_TryRx()` 里做。
- `components_jw01_co2`：`RxEventCallback` 只重启接收，解析在 `GetCO2Concentration()` 里做。
- `components_oled`：发送完成回调把状态置回 `STAT_IDLE`，`Refresh()` 轮询等待。

## 协议换算

`app_protocol` 是纯函数集合，没有状态，输入原始字节、输出物理量：

| 函数 | 作用 |
|------|------|
| `APP_PROTOCOL_Jw01Co2Raw2CO2Concentration()` | 校验模块地址 `0x2C` 与 6 字节和，返回 ppm，失败返回 0 |
| `APP_PROTOCOL_Dht22Raw2HumidityTemperature()` | 校验 4 字节和，按 0.1 定标、最高位为温度符号，换算 ℃/%RH |
| `APP_PROTOCOL_GbkRaw2Word()` | 把 GBK 字节流拆成单字：小于 `0x80` 为 1 字节，否则 2 字节 |

注意 `Jw01Co2Raw2CO2Concentration` 失败时也返回 0，与"浓度真的是 0"无法区分；上层目前只按 `GetCO2Concentration` 的返回码判断。

## 约束

- 只允许 include `app_*.h`、`bsp_*.h`、`components_*.h`、`common_*.h`、`main.h` 及 CubeMX 生成的外设头。
- 不出现 `HAL_` 前缀的 GPIO/外设调用；需要操作硬件时调用 Bsp 或 Components 接口。
- 中断只通过标志位或状态表通知本层，解析与动作都在 `APP_MAIN_Task()` 里完成。
- 单次 `APP_MAIN_Task()` 的执行时间要远小于采样周期，禁止阻塞等待。
- 显示用到的每个字符都必须在当前字库里，改格式化串前先查 [Components/oled/README.md](../Components/oled/README.md) 的字符集表。

## 已知偏差

`components_dht22`、`components_jw01_co2`、`components_oled` 都 include 了 `app_protocol.h`，形成 `Components → App` 的反向依赖。换算逻辑本身无状态，后续可整体下沉到 `Common` 或各 `Components` 目录，届时删除这条依赖即可。

## 新增业务模块

1. 建 `app_xxx.c/.h`，实现 `APP_XXX_Init()` / `APP_XXX_SM()`，返回结构体或状态枚举带错误码。
2. 在 `app_main.c` 的 `APP_MAIN_Init()` 中初始化，在 `APP_MAIN_Task()` 中按节拍调用。
3. 可变参数放 `app_config` 这类集中配置头里，不要散落在各个 `.c` 里。
