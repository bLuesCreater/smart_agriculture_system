# 智慧农业全域物联网系统

基于 STM32F103C8T6 的「终端节点 + LoRa 网关」两层架构农业环境监测系统。终端节点采集温湿度、二氧化碳浓度、土壤湿度与光照强度并本地显示，通过 Sub-GHz LoRa 链路汇聚到网关，再由网关对接上位机与云平台。

- 主控：STM32F103C8T6（LQFP48，Cortex-M3，72 MHz）
- 无线：Semtech LLCC68 Sub-GHz 收发模组（SPI1）
- 开发环境：STM32CubeIDE（GCC）／ IAR EWARM
- 硬件设计：嘉立创 EDA 专业版（`.eprj3` 文件夹化工程）

---

## 系统架构

```
┌──────────────────────────┐        LoRa (Sub-GHz)        ┌──────────────────────┐
│      终端节点 Terminal    │  ───────────────────────▶    │     网关 Gateway     │
│                          │                              │                      │
│  DHT22      温湿度        │                              │   LLCC68 收发         │
│  JW01-CO2   CO2 浓度      │                              │   OLED 状态显示       │
│  土壤传感器  土壤湿度      │                              │   USART1 调试/上位机  │
│  光敏电阻    光照强度      │                              └──────────┬───────────┘
│  SSD1306    本地显示      │                                         │
│  LED / 蜂鸣器 / 按键      │                                         ▼
└──────────────────────────┘                              上位机 / 云平台
```

---

## 当前进度

| 模块 | 状态 |
|------|------|
| 终端：DHT22 温湿度采集 | 已完成 |
| 终端：JW01-CO2 浓度采集 | 已完成 |
| 终端：土壤湿度、光照强度采集（ADC + DMA） | 已完成 |
| 终端：SSD1306 OLED 数据刷新显示 | 已完成 |
| 终端：LED／蜂鸣器／按键 | 已完成 |
| 网关：OLED 显示、USART1 调试输出 | 已完成 |
| 两端：LoRa 驱动（LLCC68 HAL + 板级状态机） | 已完成 |
| 两端：LoRa 点对点收发联调 | **联调中**：终端可稳定发送，网关侧接收待打通 |
| 网关 ↔ 云平台／米家接入 | 待开发 |

> LoRa 的接口、状态机与调试要点见 [software/gateway/User/Bsp/lora/README.md](software/gateway/User/Bsp/lora/README.md)。HAL、板级封装与 DIO1 中断转发均已实现，两块板的 `Bsp/lora` 目录内容完全一致。

---

## 目录结构

```
smart_agriculture_system/
├── hardware/                              硬件设计（嘉立创 EDA 专业版）
│   ├── gateway_v1.0_20261216/             网关板工程
│   │   ├── gateway_v1.0_20261216.eprj3    工程索引
│   │   ├── sch/  pcb/  panel/             原理图 / PCB / 拼板
│   │   └── doc/                           Gerber、BOM、原理图 PDF
│   └── terminal_v1.0_20261216/            终端板工程（结构同上）
└── software/
    ├── gateway/                           网关固件
    │   ├── Core/                          CubeMX 生成：时钟、GPIO、SPI、I2C、USART、DMA
    │   ├── User/                          手写分层代码（App / Bsp / Components）
    │   ├── Drivers/                       STM32F1 HAL 库
    │   ├── EWARM/                         IAR 工程
    │   └── gateway.ioc                    CubeMX 配置源
    └── terminal/                          终端固件
        ├── Core/                          额外含 ADC、TIM
        ├── User/                          手写分层代码（含 Common/log）
        ├── Drivers/                       STM32F1 HAL 库
        └── terminal.ioc                   CubeMX 配置源
```

---

## 软件分层

`User/` 目录按四层组织，上层只调用下一层接口：

| 层 | 职责 | 命名前缀 | 位置 |
|----|------|----------|------|
| `App` | 业务编排、中断转接、协议解析 | `APP_` | `User/App/` |
| `Bsp` | 板级外设封装（与具体器件无关） | `BSP_` | `User/Bsp/` |
| `Components` | 具体器件驱动（OLED、DHT22、JW01 等） | `COMPONENTS_` | `User/Components/` |
| `Common` | 通用工具（日志等） | `COMMON_` | `User/Common/` |

关键约定：

- 中断回调不直接实现 `HAL_*_Callback`，统一在 `App/it/app_it.c` 转接后分发到各模块
- 需要轮询的模块提供 `XXX_SM()` 状态机函数，在 `APP_MAIN_Task()` 中每轮调用
- 应用层入口固定为 `APP_MAIN_Init()` / `APP_MAIN_Task()`，由 `Core/Src/main.c` 在 `MX_*_Init()` 之后调用
- 延时统一使用 `BSP_DELAY_Us/Ms`，不直接调用 `HAL_Delay()`

每个模块目录下都有独立 `README.md`，说明接口、引脚与实现状态，共 24 份，是最细粒度的文档来源。

---

## 外设与引脚分配

### 终端节点 Terminal

| 功能 | 器件 | 接口 / 引脚 |
|------|------|-------------|
| 温湿度 | DHT22 | 单总线 `PC15` |
| CO2 浓度 | JW01-CO2 | `USART2`：TX `PA2` / RX `PA3` |
| 光照强度 | 光敏电阻 | `ADC1_IN0` `PA0`（DMA 循环采样） |
| 土壤湿度 | 土壤传感器 | `ADC1_IN1` `PA1`（DMA 循环采样） |
| 显示 | SSD1306 128×64 | `I2C1`：SCL `PB6` / SDA `PB7`（TX DMA） |
| 指示灯 | LED2 / LED3 | `PA8`（TIM1_CH1）/ `PB15`（TIM1_CH3N） |
| 蜂鸣器 | 有源蜂鸣器 | `PB9`（TIM4_CH4） |
| 按键 | SW1 / SW2 | `PB12` / `PB13`（EXTI） |
| 无线收发 | LLCC68 | `SPI1`：SCK `PA5` / MISO `PA6` / MOSI `PA7` |
| 片选 / 忙 / 复位 / 中断 | LLCC68 | NSS `PA4`、BUSY `PB0`、RESET `PB1`、DIO1 `PB10`（EXTI15_10） |
| 调试串口 | — | `USART1`：TX `PA9` / RX `PA10`，115200 8N1 |

### 网关 Gateway

| 功能 | 器件 | 接口 / 引脚 |
|------|------|-------------|
| 无线收发 | LLCC68 | `SPI1`：SCK `PA5` / MISO `PA6` / MOSI `PA7` |
| 片选 / 忙 / 复位 / 中断 | LLCC68 | NSS `PA4`、BUSY `PB0`、RESET `PB1`、DIO1 `PB10`（EXTI15_10） |
| 显示 | SSD1306 128×64 | `I2C1`：SCL `PB6` / SDA `PB7`（TX DMA） |
| 调试串口 | — | `USART1`：TX `PA9` / RX `PA10`，115200 8N1 |

SPI1 参数：主机、8 位、MSB 先行、模式 0、预分频 32（约 2.25 MHz），处于 LLCC68 的 16 MHz 上限之内。

---

## 编译与烧录

### STM32CubeIDE（推荐）

1. `File → Import → General → Existing Projects into Workspace`
2. 选择 `software/gateway` 或 `software/terminal` 目录导入
3. 工具栏选择 `Debug` 或 `Release` 配置后构建
4. 通过 ST-Link 连接 SWD（`PA13` SWDIO / `PA14` SWCLK）下载

`.ioc` 文件可直接用 CubeMX 打开修改外设配置，重新生成代码时请保留 `User/` 目录（该目录不在生成范围内）。

### IAR EWARM

仅网关提供 IAR 工程：打开 `software/gateway/EWARM/Project.eww`。

---

## 编码说明

`User/` 下的源文件与模块文档使用 **GBK** 编码（与 Keil/IAR 中文环境一致），转换时请勿另存为 UTF-8，否则中文注释会乱码。本 README 使用 UTF-8 以便 GitHub 正常渲染。

提交规范：`type(scope): 摘要`，例如 `feat(terminal): 增加土壤湿度校准`、`fix(gateway): 修正 SPI 片选时序`。

---

## 版本对应

| 硬件版本 | 工程目录 | 对应固件 |
|----------|----------|----------|
| v1.0（2026-12-16） | `hardware/gateway_v1.0_20261216` | `software/gateway` |
| v1.0（2026-12-16） | `hardware/terminal_v1.0_20261216` | `software/terminal` |

生产文件（Gerber ZIP、BOM xlsx、原理图 PDF）位于各硬件工程的 `doc/` 目录下，日期后缀表示导出时间，最新版本以日期最大的文件为准。

---

## 相关说明

- 仓库已通过 `.gitignore` 排除 IDE 工作空间元数据（`.metadata/`）、编译产物（`Debug/`、`Release/`）与硬件工程备份副本（`*_backup/`），克隆后需先各自构建一次
- 本项目为课程实践项目，未声明开源许可证
