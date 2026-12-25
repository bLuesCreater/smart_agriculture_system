# App main

应用总入口。由 `Core/Src/main.c` 在全部 `MX_*_Init()` 之后调用，此时 GPIO、DMA、SPI1、I2C1、USART1 都已就绪。

## 文件

| 文件 | 内容 |
|------|------|
| `app_main.h` | 只声明 `APP_MAIN_Init()` / `APP_MAIN_Task()`，include `main.h` |
| `app_main.c` | 两个函数的实现 + 各模块头文件 |

## 初始化

```c
void APP_MAIN_Init(void)
{
	/* 初始化 开始 */
	BSP_DELAY_Init();          /* DWT 计时，必须最先 */
	COMPONENTS_OLED_Init();    /* 初始化命令表 + 清屏，约 23 ms */
	/* 初始化 结束 */

	/* 启动 开始 */
	/* 启动 结束 */

	/* 示例 开始 */
	APP_DEMO_BSP_LORA_GatewayDemo();
//	APP_DEMO_BSP_DEBUG_TxRxDemo();
	/* 示例 结束 */
}
```

三个分区的用途：

| 分区 | 放什么 |
|------|--------|
| 初始化 | `_Init()` 类调用，只做配置，不进入循环 |
| 启动 | 需要在上电后立刻触发一次的动作：启动首次转换、发开机提示 |
| 示例 | 临时验证代码，验证完要么删要么注释 |

## 主循环

```c
void APP_MAIN_Task(void)
{
	/* 状态机 开始 */
	BSP_DEBUG_SM();
	/* 状态机 结束 */

	/* 更新器 开始 */
	/* 更新器 结束 */

	/* 变量 开始 */
	/* 变量 结束 */

	/* 业务 开始 */
	/* 业务 结束 */
}
```

分区语义见 [../README.md](../README.md)。当前只有调试口状态机在跑。

## 约束

- 单次 `APP_MAIN_Task()` 的时间要远小于采样周期，不能出现阻塞等待。
- 全局变量在「变量」区定义；其他函数要用时在 `app_main.c` 内 `extern`，或改为参数传递。
- 只 include `app_*.h`、`bsp_*.h`、`components_*.h`、`main.h`。

## 改动前的注意点

- 示例区的两个 Demo 都是 `while(1)`，取消注释其中一个后就再也回不到主循环，`APP_MAIN_Task()` 不会执行。
- 删掉某个 `_SM()` 之前确认没有别处在推进同一模块，否则该模块静默停止收发或刷新。
