# App 应用层

流程编排层：决定初始化顺序、主循环节拍和模块调用关系。不直接操作引脚，唯一例外是 `it/` 里对 HAL 弱回调的转发。

## 目录

| 路径 | 职责 | 状态 |
|------|------|------|
| `main/app_main.c/.h` | 应用总入口 | 可用 |
| `it/app_it.c/.h` | HAL 中断回调实现，转发到 Bsp / Components | 可用 |
| `protocol/app_protocol.c/.h` | 无状态协议换算 | 仅 GBK 拆字 |
| `demo/app_demo.c/.h` | 临时验证入口，不属于产品逻辑 | 调试口 echo、LoRa 网关接收 Demo 可用 |

## 对外接口

只有 [app_main.h](main/app_main.h) 的两个函数被 `Core/Src/main.c` 调用：

```c
void APP_MAIN_Init(void);
void APP_MAIN_Task(void);
```

`app_it.h` 只 include `main.h`，没有任何对外声明 —— 它实现的是 HAL 弱回调，由中断向量直接触发，不需要别人调用。

## 当前实现

`APP_MAIN_Init()`：

```text
BSP_DELAY_Init()          DWT 计时，必须最先
COMPONENTS_OLED_Init()    16 条命令 + 整屏刷新，约 23 ms
APP_DEMO_BSP_LORA_GatewayDemo()   示例区，网关接收 Demo（while(1) 不返回）
```

`APP_MAIN_Task()`：目前只调 `BSP_DEBUG_SM()`，其余分区留空注释。

> 示例区打开的是 `APP_DEMO_BSP_LORA_GatewayDemo()`，它内部是 `while(1)`，所以 `APP_MAIN_Task()` 当前不会被执行。恢复常规主循环时把示例区整行注释掉即可。

主循环内的四个分区顺序固定：

| 分区 | 放什么 |
|------|--------|
| 状态机 | 各模块的 `*_SM()`：串口收发、帧超时、定时节拍 |
| 更新器 | 周期性取数与换算，结果写进全局变量 |
| 变量 | 全局状态量与缓存定义 |
| 业务 | 判断与显示，只读变量，不碰硬件细节 |

不要打乱顺序，否则状态机拿不到每轮的节拍。

## 调用约定

- 每个模块的 `_SM()` 是它唯一的节拍来源，**每轮都要调**；漏调该模块就静默停摆。
- 初始化顺序：`BSP_DELAY_Init()` 必须在最前，任何用 `BSP_DELAY_Us()` 的模块都依赖它。
- 需要操作硬件时调 `BSP_*` / `COMPONENTS_*`，本层不出现 `HAL_GPIO_*`、`HAL_UART_*`、`HAL_I2C_*`。
- 中断只置标志，解析和动作都回到 `APP_MAIN_Task()` 里做。
- 可调参数集中在 `app_config.h` 一类的配置头，不要散落在各 `.c`。

## 阻塞点

| 位置 | 时长 | 说明 |
|------|------|------|
| `COMPONENTS_OLED_Init()` | 约 23 ms | 命令逐条轮询等待 + 整屏刷新 |
| `COMPONENTS_OLED_Refresh()` | 数据变化时约 23 ms | 显存没变化时立即返回 |
| `APP_DEMO_BSP_DEBUG_TxRxDemo()` | 永不返回 | 内部 `while(1)`，只在调试时打开 |
| `APP_DEMO_BSP_LORA_GatewayDemo()` | 永不返回 | 内部 `while(1)`，每轮 100 ms 节流 |

单轮 `APP_MAIN_Task()` 要远小于采样周期；器件变多之后，阻塞等待要拆成独立状态机。

## 已知问题

- `it/app_it.c` 的 `HAL_UART_ErrorCallback` 中 USART1 分支为空，串口出错后 `bsp_debug` 的发送状态机会停在忙态，调试口静默失效。详见 [it/README.md](it/README.md)。
- `demo/app_demo.c` 里调试口回环 Demo 的接收缓冲只有 64 B，而 `bsp_debug` 的接收缓冲是 1024 B，超长帧会越界。属于临时测试代码，详见 [demo/README.md](demo/README.md)。

## 新增业务模块

1. 建 `App/xxx/app_xxx.c/.h`，实现 `APP_XXX_Init()` 与 `APP_XXX_SM()`，返回值带错误码。
2. 在 `.cproject` include 列表登记 `../User/App/xxx`。
3. 在 `APP_MAIN_Init()` 的初始化区、`APP_MAIN_Task()` 的状态机区挂接。
4. 中断相关的转发补进 `app_it.c`。
