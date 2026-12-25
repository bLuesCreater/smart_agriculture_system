# Bsp 板级支持层

把 MCU 外设封装成与业务无关的接口：用哪个串口、延时怎么算、LoRa 模组的片选和时序，全部收在这一层。上层只看到 `BSP_XXX_YYY()`。

## 目录

| 目录 | 外设 | 对外接口 | 状态 |
|------|------|----------|------|
| `debug/` | USART1（PA9 / PA10，115200 8N1） | `BSP_DEBUG_SM` / `TryRx` / `ReadyTx` + `__io_putchar` | 可用 |
| `delay/` | DWT CYCCNT | `BSP_DELAY_Init` / `Us` / `Ms` / `S` / `GetUsStamp` / `GetSStamp` | 可用 |
| `lora/` | SPI1 + NSS / BUSY / RESET / DIO1 | `BSP_LORA_SM` / `ReadyTx` / `TryRx` / `EXTI_Callback` | 可用 |

各模块细节见各自目录下的 README。

## 约定

- 接口名 `BSP_模块_动作`，初始化为 `BSP_XXX_Init()`，周期推进为 `BSP_XXX_SM()`。
- 中断回调命名为 `BSP_XXX_xxxCallback()`，由 [App/it](../App/it/README.md) 转发进来；本层不直接实现 `HAL_*_Callback`，避免和 CubeMX 生成的代码抢同名弱函数。
- 需要周期性处理的模块提供 `BSP_XXX_SM()`，由 `APP_MAIN_Task()` 每轮调用；中断里只置标志或状态。
- 本层不 include `app_*.h`，不出现业务判断（阈值、单位换算、显示文案）。
- 不使用 `HAL_Delay()`，需要等待时用 `BSP_DELAY_Us/Ms`。

## 新增 Bsp 模块

1. 建 `Bsp/xxx/bsp_xxx.c/.h/README.md`，头文件保护 `__BSP_XXX_H__`。
2. 在 `.cproject` include 列表加 `../User/Bsp/xxx`。
3. 需要中断的，在 `app_it.c` 里把对应 HAL 回调转进来。
4. 需要周期推进的，加 `BSP_XXX_SM()` 并在 `APP_MAIN_Task()` 的「状态机」区调用。
