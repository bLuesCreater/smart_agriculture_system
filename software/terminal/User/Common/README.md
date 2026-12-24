# Common 通用层

与 MCU、板子、业务都无关的纯软件模块。理论上可以拿到 PC 上单独编译测试。

## 文件

| 文件 | 内容 | 状态 |
|------|------|------|
| `log/common_log.c/.h` | 分级日志输出 | 空文件，只有头文件保护宏，均未实现 |

按需补充（尚未创建）：

- `common_ringbuf.c/.h` 环形缓冲，用于串口收发
- `common_crc.c/.h` CRC8 / CRC16
- `common_soft_timer.c/.h` 软件定时器与节拍

## log 的规划接口

Common 不能直接调 HAL，也不能 include `main.h`。约定用函数指针注册输出后端：

```c
typedef void (*COMMON_LOG_Write_t)(const char *buf, uint16_t len);

void COMMON_LOG_Init(COMMON_LOG_Write_t write);
void COMMON_LOG_Info(const char *fmt, ...);
```

由 `APP_MAIN_Init()` 把 `BSP_DEBUG_ReadyTx` 注册进来。这样 Common 保持零硬件依赖，换串口或换板都不用改。

## 当前替代方案

`common_log` 还没写，现在直接 `printf`，由 `bsp_debug.c` 的 `__io_putchar()` 重定向到 USART1。日志模块补上后，业务侧调用从 `printf` 换成 `COMMON_LOG_Info` 即可。

注意 `printf` 是阻塞发送，只适合调试输出；主循环里的高频打印会直接拖慢采样与刷屏。

## 约束

- 不 include `main.h`、`gpio.h`，不出现 `HAL_` 调用。
- 不定义全局可变状态；确需内部状态时用 `static` 封装在 `.c` 内。
- 日志总开关用 `COMMON_LOG_ENABLE`，Release 下可整体裁掉。
- 缓冲区大小、日志级别等常量集中放在 `.h`。
- 需要延时或时间戳时由上层以参数传入，本层不依赖 `bsp_delay`。

## 新增工具模块

1. 建 `common_xxx.c/.h`，接口只依赖 C 标准库。
2. 不做业务逻辑，不感知传感器与协议。
3. 上层按需 include，禁止反向依赖 App / Bsp / Components。
4. 新增目录后同步补 `.cproject` 的 include 路径。
