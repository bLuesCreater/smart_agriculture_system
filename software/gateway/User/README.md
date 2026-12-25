# User 用户代码层

智能农业系统网关端（STM32F103C8T6，HAL + CubeMX）的全部自研代码。`Core/`、`Drivers/` 由 CubeMX 生成，除 `USER CODE` 段外不要手改；业务与驱动代码都放在本目录。

## 目录结构

| 目录 | 职责 | 是否碰硬件 |
|------|------|------------|
| `App/` | 流程编排：初始化什么、按什么节拍跑、数据怎么用 | 否，只调 Bsp / Components |
| `App/it/` | HAL 中断回调实现，只做转发 | 仅转发 |
| `App/protocol/` | 无状态协议换算 | 否 |
| `App/demo/` | 临时验证入口，不属于产品逻辑 | 否 |
| `Bsp/` | 板级支持：串口、延时、LoRa 模组的片选与时序 | 是 |
| `Components/` | 器件驱动：OLED 等，直接使用 HAL 外设句柄 | 是 |
| `Common/` | 跨层纯函数预留区，当前为空 | 否 |

```text
User
├── App
│   ├── main        APP_MAIN_Init / APP_MAIN_Task
│   ├── it          HAL 弱回调转发
│   ├── protocol    GBK 拆字等纯函数
│   └── demo        临时测试入口（含 LoRa 网关接收 Demo）
├── Bsp
│   ├── debug       USART1 收发状态机 + printf 重定向
│   ├── delay       DWT 微秒/毫秒延时
│   └── lora        LLCC68 模组（官方驱动 + 板级状态机，已可用）
├── Components
│   └── oled        SSD1306 128×64 I2C 显示
└── Common          预留
```

## 依赖方向

```text
Core/Src/main.c
   └── App/main ──┬── App/protocol
                  ├── Bsp/*        ── HAL ── 寄存器
                  └── Components/* ── HAL ── 寄存器
```

- 上层可以 include 下层，下层不能 include 上层的业务头文件。唯一的例外是 `Components/oled` include 了 `App/protocol/app_protocol.h`（GBK 拆字），见 [Components/README.md](Components/README.md)。
- 中断里只置标志，解析与动作都在 `APP_MAIN_Task()` 里完成。`BSP_LORA_EXTI_Callback()` 也只置 `ExtiFlag`，寄存器操作留给 `BSP_LORA_SM()`。

## 命名约定

| 前缀 | 层 | 例子 |
|------|-----|------|
| `APP_` | App | `APP_MAIN_Task`、`APP_PROTOCOL_GbkRaw2Word` |
| `BSP_` | Bsp | `BSP_DEBUG_SM`、`BSP_DELAY_Us`、`BSP_LORA_SM` |
| `COMPONENTS_` | Components | `COMPONENTS_OLED_Refresh` |
| `COMMON_` | Common | 预留 |

函数名格式 `层_模块_动作`：初始化为 `_Init()`，周期推进的状态机为 `_SM()`，中断转发为 `_xxxCallback()`。头文件保护统一 `__XXX_YYY_H__`。

## 构建

- 工程用 STM32CubeIDE 打开，`gateway.ioc` 是 CubeMX 配置源，构建输出在 `Debug/`。
- `.cproject` 里共 11 条 include 路径（含 `Bsp/lora` 与 `Bsp/lora/driver`），全部指向 `User/` 下的模块子目录。**新增目录必须同步登记**，否则编译报找不到头文件。
- `Common/` 目前不在 include 路径里，往里放文件时要先加上。
- Debug 配置默认 `-O0`，HAL 全量参与编译时 Flash 余量偏紧（终端侧曾出现 `region FLASH overflowed`）。遇到超容量先改 `-Os` 或去掉 `-u _printf_float`，不要靠删模块腾空间。

## 编码

本工程所有文本文件统一用 **GBK**：`.c`、`.h`、注释、`README.md` 全部如此。

- 不要用 UTF-8 覆盖保存，否则工具链会报 `failure to convert GBK to UTF-8`，注释在 Keil / STM32CubeIDE 里也会变乱码。
- 打开出现乱码时，先把编辑器编码切到 GBK / GB2312，不要顺手改成 UTF-8 再保存。
- 新增的 README 也按 GBK 保存。

## 当前状态

| 模块 | 状态 |
|------|------|
| OLED 显示（SSD1306，I2C1 + DMA） | 可用 |
| 调试串口 USART1（收发状态机 + `printf`） | 可用 |
| DWT 延时与时间戳 | 可用 |
| GBK 拆字 | 可用 |
| LoRa LLCC68 | 可用：HAL 四个函数 + 13 步初始化 + 收发状态机 + DIO1 EXTI 转发，见 [Bsp/lora/README.md](Bsp/lora/README.md) |

## 新增模块的步骤

1. 按层建目录：`Bsp/xxx/`、`Components/xxx/` 或 `App/xxx/`，成对放 `xxx.c`、`xxx.h`、`README.md`。
2. 在新目录下补 `.cproject` 的 include 路径。
3. 在 [App/main/app_main.c](App/main/app_main.c) 的对应分区挂接（初始化 / 启动 / 状态机 / 更新器 / 变量 / 业务）。
4. 需要中断的，在 [App/it/app_it.c](App/it/app_it.c) 里把 HAL 回调转给模块自己的 `_xxxCallback()`。
