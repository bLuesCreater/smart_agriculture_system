# Components 器件驱动层

面向具体器件的驱动：命令序列、显存管理、字库解码都在这一层。与「接在哪个引脚」尽量解耦，但直接使用 HAL 外设句柄（例如 `hi2c1`），不再经过 Bsp 包一层。

## 目录

| 目录 | 器件 | 接口前缀 | 状态 |
|------|------|----------|------|
| `oled/` | SSD1306 128×64 I2C OLED | `COMPONENTS_OLED_` | 可用 |

OLED 的细节（显存模型、字库体系、取模参数、坑点清单）都在 [oled/README.md](oled/README.md)。

## 约定

- 初始化统一 `COMPONENTS_XXX_Init()`，参数只收必要的句柄或配置，不收业务参数。
- 中断回调命名 `COMPONENTS_XXX_xxxCallback()`，由 [App/it](../App/it/README.md) 转发，本层不实现 `HAL_*_Callback`。
- 返回值用模块自己的枚举 `COMPONENTS_XXX_Ret_t`，「忙」「超时」「参数错」「未知字」要能区分开。
- 本层不做业务判断：温度是 ℃ 还是 0.1 ℃、该不该显示，都由 App 决定。
- 大缓冲放 `.bss` 静态数组，不要在栈上开；不要用指定初始化器给大数组赋初值（会把整块镜像塞进 Flash）。
- 不用 `HAL_Delay()`，需要延时时用 `BSP_DELAY_Us/Ms`。

## 已知问题

`components_oled.c` include 了 `App/protocol/app_protocol.h`，借用其中的 GBK 拆字函数，形成 `Components -> App` 的反向依赖。该函数无状态，后续可整体挪到 `Common/` 或 `oled/` 目录，依赖即可消除。
