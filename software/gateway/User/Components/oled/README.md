# Components OLED

SSD1306 128×64 I2C OLED 驱动。显存帧缓冲 + 异步刷新，绘图与通信完全解耦。

## 器件与接口

| 项 | 值 |
|----|----|
| 驱动 IC | SSD1306 |
| 分辨率 | 128 × 64，单色 |
| 接口 | I2C1，PB6 = SCL，PB7 = SDA |
| 从机地址 | 7 位 `0x3C`，HAL 传参用 `0x3C << 1` |
| 总线速率 | 400 kHz（整屏 1025 B 约 23 ms） |
| 控制字节 | `0x00` = 命令流，`0x40` = 显存数据流 |
| 复位 | 4 针模块靠上电 RC 复位，MCU 不控制 RES |

## 分层

```text
App -> Components（本目录，绘图 + 显存） -> HAL（hi2c1 + DMA1_Channel6） -> SSD1306
```

本层内部直接用 `hi2c1`，`Init()` 无参数。没有经过 Bsp 封装，换 I2C 口时要改本目录；同时 `components_oled.c` 还 include 了 `app_protocol.h`，用它的 GBK 拆字函数。

## 显存模型

```c
#define GRAM_SIZE          1024
#define RESOLUTION_WIDTH   128
#define RESOLUTION_HEIGHT  64
#define PAGE_SIZE          8

static uint8_t Gram[GRAM_SIZE];        /* .bss，全 0 */
```

显存按「页」组织：8 页 × 128 列，一个字节表示某列上连续的 8 个垂直像素。

| 概念 | 规则 |
|------|------|
| 像素 (x, y) 所在页 | `y >> 3` |
| 像素 (x, y) 在该字节的位 | `y & 7` |
| 下标 | `Gram[(y >> 3) * 128 + x]` |
| **bit0 位置** | **页内最上一行**（即 bit0 对应 y 最小） |

绘图 API 只改 `Gram`，不碰总线；只有 `Refresh()` 走 I2C。

## 通信与刷新

### 帧结构

```c
static volatile uint8_t GramFrame[1025];   /* [0] = 0x40，后 1024 B 显存 */
static volatile uint8_t CmdFrame[3];       /* [0] = 0x00，后 2 B 命令 */
```

两个缓冲都放在 `.bss`，控制字节在 `Init()` 里运行时赋值。**不要用 `= {[0] = 0x40}` 这种指定初始化**，那会把整个 1025 字节的初始镜像塞进 Flash（`.data` 段），白白多占 1 KB。

### 三态状态机

| 状态 | 含义 |
|------|------|
| `STAT_IDLE` | 空闲，可以发起传输 |
| `STAT_TX_CMD` | 正在发命令 |
| `STAT_TX_GRAM` | 正在发显存 |

`TxCmd` / `TxGram` 用 `HAL_I2C_Master_Transmit_IT` / `_DMA` 启动，`WaitTxCplt()` 轮询等待完成回调把状态置回 `IDLE`，超时上限 `TIMEOUT_MS = 100`，超时后强制回到 `STAT_IDLE` 并返回 `TIMEOUT`。回调在 `app_it.c` 里转发：

```c
HAL_I2C_MasterTxCpltCallback    -> COMPONENTS_OLED_MasterTxCpltCallback
HAL_I2C_ErrorCallback           -> COMPONENTS_OLED_MasterErrorCallback
```

需要 `DMA1_Channel6_IRQHandler` 与 `I2C1_EV_IRQHandler` 都已使能。

### 按需刷新

`Refresh()` 先比对影子缓冲，内容一致就直接返回：

```c
if(memcmp((const void *)Gram, (const void *)(GramFrame + 1), GRAM_SIZE) == 0)
    return COMPONENTS_OLED_RET_OK;
```

`GramFrame + 1` 保存的就是上一次真正发出去的内容，所以不需要额外的 1024 B 影子数组。数据不变时 `Refresh()` 耗时接近 0；变了才发 1025 B（约 23 ms）。

> 注意：`TxGram` 内的 `memcpy` 在启动 DMA **之前**。若 `HAL_I2C_Master_Transmit_DMA` 返回失败，影子已更新而屏幕未更新，该帧会永久丢失。实际很难触发。

## 接口清单

### 返回类型

```c
COMPONENTS_OLED_RET_OK        // 成功
COMPONENTS_OLED_RET_BUSY      // 状态机忙
COMPONENTS_OLED_RET_TIMEOUT   // 等待传输完成超时
COMPONENTS_OLED_RET_ERROR     // 参数非法 / HAL 错误
COMPONENTS_OLED_RET_OVERFLOW  // 格式化被截断
COMPONENTS_OLED_RET_UNKNOW    // 字库中无此字符
```

### 基础

| 函数 | 作用 |
|------|------|
| `COMPONENTS_OLED_Init(void)` | 发初始化命令表，清屏并刷新 |
| `COMPONENTS_OLED_Clear(void)` | 清 `Gram` 并立即 `Refresh()` |
| `COMPONENTS_OLED_Refresh(void)` | 内容有变化才把 `Gram` 搬到屏 |

### 绘图

| 函数 | 说明 |
|------|------|
| `FillRect(x, y, w, h, stat)` | 实心矩形，**自带裁剪**，完全出界返回 `OK` |
| `FillHorizontalLine(x, y, len, stat)` | 水平线 |
| `FillVerticalLine(x, y, len, stat)` | 垂直线 |
| `DrawEmptyRect(x, y, w, h, stat)` | 空心矩形框 |

### 文字与图片

| 函数 | 说明 |
|------|------|
| `DrawImage(x, y, pImage, stat, cover)` | 画任意 `tImage` |
| `DrawWord(x, y, word, size, stat, cover)` | 画单字，查库失败返回 `UNKNOW` |
| `DrawSentence(x, y, pSentence, size, stat, cover)` | 画 GBK 字符串，遇缺字跳过该字继续 |
| `FomatDrawSentence(x, y, size, stat, cover, fmt, ...)` | 格式化 + 绘制，内部 `vsnprintf` 到 64 B 栈缓冲 |

> `FomatDrawSentence` 的拼写应为 `Format`，改名需同步 `.h`、`.c` 与所有调用点。

### 测试入口

`COMPONENTS_OLED_AllBlackDemo` / `AllLightDemo` / `5PointsDemo` / `EmptyRectDemo` / `SentenceDemo` / `ImageDemo`，统一前缀 `COMPONENTS_OLED_`。

## 枚举语义

```c
COMPONENTS_OLED_PIXEL_STAT_ON   = 0    /* 点亮 */
COMPONENTS_OLED_PIXEL_STAT_OFF  = 1    /* 熄灭 */
COMPONENTS_OLED_PIXEL_STAT_EDGE = 2    /* 保留 */

COMPONENTS_OLED_COVER_ON   = 0    /* 先用反色填满本字矩形 */
COMPONENTS_OLED_COVER_OFF  = 1    /* 不覆盖，直接叠加 */
COMPONENTS_OLED_COVER_EDGE = 2    /* 保留 */
```

**ON 必须小于 OFF。** 早期版本把 `OFF` 声明在前面，而 `FillRect` 等 5 个函数开头用

```c
if(PixelStat < ON || PixelStat > OFF) return ERROR;
```

做范围校验，结果所有绘制调用都返回 `ERROR`，屏幕永久全黑且不报错。该枚举顺序是硬约束，后续若再调整，应把校验改成

```c
if(PixelStat != ON && PixelStat != OFF) return ERROR;
```

## 字库体系

```c
typedef struct { const uint8_t *data; uint16_t width; uint16_t height; uint16_t dataSize; } tImage;
typedef struct { long int code; const tImage *image; ... } tChar;
typedef struct { int length; const tChar *chars; } tFont;
```

`tImage` 同时用于字模和图片，两者是同一种数据，`DrawWord` 只是「查表 + 交给 `DrawImage`」。

### 位流解码

字库是**连续位流、列优先、每列 `Height` 位、流内高位在前**，统一用一条公式解码：

```c
uint32_t BitPos = (uint32_t)ColumnIndex * Height + RowIndex;
uint8_t  Data   = pData[BitPos >> 3];
uint8_t  Bit    = (Data >> (7 - (BitPos & 0x07))) & 0x01;
```

**不能按「整字节页」理解。** 只有高度是 8 的倍数（8、16、24、32）的点阵才恰好等价于整字节页；12 号字高 12，会跨字节，用页公式解码必然花屏。

### 当前字符集

| 字库 | 字符数 | 每字字节 | 内容 |
|------|--------|----------|------|
| `FontSize16En` | 21 | 16 | 见文件，**当前启用** |
| `FontSize16Cn` | 7 | 32 | 见文件，**当前启用** |
| `FontSize12En` | 23 | 9 | 空格 `%` `.` `0-9` `:` `C` `H` `L` `O` `R` `m` `p` `u` `x`（未启用） |
| `FontSize12Cn` | 8 | 18 | 度 光 浓 壤 湿 土 温 照（未启用） |
| `FontSize8En` | 17 | 4 | 见文件（未启用） |
| `FontSize8Cn` | 3 | 8 | 度 湿 温（未启用） |
| `FontSize24*` | — | — | 只有 `.xml`，没有生成的 `.c` |

字库是手工取模的，字符集很窄，写显示文案前必须逐字核对。例如 `FontSize12En` **没有** `,` `-` `f` `l` `g` `k` `T` `E` `S` `K`。缺字时 `DrawSentence` 会跳过该字继续画后面的字，屏幕上表现为缺几个字，而不是整行消失。

### 启用开关

`font/components_oled_font.h` 用宏控制哪几档字库参与 `GetWordImage()`：

```c
#define FONT_SIZE_8     0     /* 0 关闭，8 启用 */
#define FONT_SIZE_12    0
#define FONT_SIZE_16    16
#define FONT_SIZE_24    0
...
```

当前只启用 **16 号**（`FONT_SIZE_16 = 16`），所以 `GetWordImage()` 里只有 `case 16` 有效，别的档位全部返回 `NULL`、一个字都画不出来。切档位时要同时满足三个条件：宏非 0、对应的 `FontSizeXXxx.c` 存在、`GetWordImage()` 的 `switch` 里有对应 `case`。

注意 8 号和 12 号的 `.c` 仍在工程里参与编译，只是没人引用（链接时被 `--gc-sections` 丢掉），所以即便宏为 0 也不会报未定义。

### 图片资源

| 符号 | 尺寸 | 字节数 | 文件 |
|------|------|--------|------|
| `COMPONENTS_OLED_IMAGE_pImageDemo` | 32 × 32 | 128 | `image/demo/ImageDemo.c` |
| `COMPONENTS_OLED_IMAGE_pImageSignature` | 56 × 64 | 448 | `image/signature/ImageSignature.c` |

`tImage` 与字模共用一种数据结构，`DrawImage` 只认 `data`/`width`/`height`，不读 `dataSize`。

### GBK 编码

源文件必须是 **GBK**，编译参数：

```text
-finput-charset=GBK  -fexec-charset=GBK
```

这样字符串字面量就是 GBK 字节，可直接与字库码值对齐。用 UTF-8 保存源文件时，`"湿度"` 的首字节是 `0xE4`，与字库的 `0xCA` 拼不出正确码值，全屏无字。

字库文件里的注释含 U+2219（小圆点）这类非 GBK 字符时，会导致 `cc1: error: failure to convert GBK to UTF-8`，取模后需把这些装饰字符换成 ASCII 的 `.`。

## 取模规范（LCD Image Converter）

### 字体与图片共用同一套参数

| 参数 | 值 |
|------|-----|
| Preset | `Monochrome` |
| Bits per pixel | `1` |
| Data block size | `8 bit(s), uint8_t` |
| Threshold | `128` |
| RLE compression | 关闭 |
| **Split to rows** | **关闭** |
| Main scan direction | `left_to_right` |
| Line scan direction | `forward` |
| **Inverse** | **勾选** |

`Inverse` 与 `BitPos` 公式是配套的。字库能正常显示，就说明这套参数正确，图片必须逐项照抄，不能凭直觉改。

### 图片必须预处理成「白底黑图」

`Inverse` 勾选后：原图白 → 灭，原图黑 → 亮。

| 原图 | Inverse | 结果 |
|------|---------|------|
| 白底黑图 | 勾选 | 正确 |
| 黑底白图 | 勾选 | 全 0x00，全黑 |
| 黑底白图 | 取消 | 正确 |
| **透明背景 PNG** | 勾选 | **全 0xFF，全亮** |

透明 PNG 是最常见的坑：透明像素的 RGB 是 `(0,0,0)`，取模工具不看 alpha 通道，整图被判为纯黑，反色后全亮，屏幕上就是一个白方块。

预处理命令（ImageMagick）：

```bash
convert in.png -background white -alpha remove -alpha off -colorspace Gray -threshold 50% out.png
```

GIMP：背景色设为白 → `图像 > 拼合图像` → `图像 > 模式 > 索引`（黑/白 1 位，抖动无）→ 导出。

### 图片生成模板

用 `image/oled_image_convert_template.tmpl`，它在默认模板基础上修正了三点：

1. `dataSize` 输出 `$(out_blocks_count)`（真实字节数），而非 `$(img_data_block_size)`（恒为 8）
2. 符号名自动带 `COMPONENTS_OLED_IMAGE_` 前缀
3. 自动 `#include "components_oled_image.h"`，且全文无非 GBK 字符（小圆点 U+2219 之类）

数据段必须包在 `$(start_block_images_table)` / `$(end_block_images_table)` 之间，`$(out_image_data)` 是块内变量。

```c
static const uint8_t image_data_XXX[N] = { /* ... */ };
const tImage XXX = { image_data_XXX, W, H, N };          /* N = W * H / 8 */
const tImage * COMPONENTS_OLED_IMAGE_pXXX = &XXX;
```

### dataSize 上限

`tImage.dataSize` 必须是 `uint16_t`。若写成 `uint8_t`，超过 255 字节的图会被静默截断：

| 尺寸 | 字节数 | `uint8_t` |
|------|--------|-----------|
| 32×32 | 128 | 安全 |
| 40×40 | 200 | 安全 |
| 56×64 | 448 | 溢出 → 448 变成 192 |
| 128×64 | 1024 | 溢出 |

注意 `DrawImage` 目前不读 `dataSize`，所以溢出只报警告、跑起来没感觉，但语义已错。

### 方向自检

先取一张 8×8、只有左上角 4×4 全黑的图：

| 亮块位置 | 原因 |
|----------|------|
| 左上 | 参数正确 |
| 左下 | Line scan 反了 |
| 右上 | Main scan 反了 |
| 右下 | 两个都反了 |
| 全反相 | Inverse 勾错 |

## 资源占用

| 项 | 大小 | 备注 |
|----|------|------|
| `Gram` | 1024 B | `.bss` |
| `GramFrame` | 1025 B | `.bss`，兼作刷新比对基准 |
| `CmdFrame` | 4 B | `.bss` |
| Flash（本组件） | 约 3 KB | 不含字库与 `_printf_float` |
| `-u _printf_float` | 约 7 KB | **当前未启用**：链接参数里没有该项，`gateway.map` 中也无 `_printf_float`。需要 `%f` 时才加，否则用 `%d.%02d` 定点 |

栈需求：`FomatDrawSentence` 的 64 B 缓冲 + `vsnprintf` 内部帧约数百字节。当前 `STM32F103C8TX_FLASH.ld` 里 `_Min_Stack_Size = 0x400`（1 KB），只用 OLED 时够用；再叠加别的库函数时建议提到 `0x1000`。

## 坑点清单

| 现象 | 原因 |
|------|------|
| 全黑，I2C 每次都有 ACK | 漏发 `0x8D, 0x14` 电荷泵；或绘图函数因参数校验返回 `ERROR` 未被检查 |
| 全黑，I2C 无 ACK | 接线、供电、上拉或地址错，与软件无关 |
| 全亮 | `Refresh()` 发送了全 `0xFF`，通常是把 `memset(Gram, 0xFF)` 后忘了改回 |
| 12 号字花屏 | 按「整字节页」解码 12 高字模，必须用统一 `BitPos` 公式 |
| 缺几个字 | 串中含字库外字符，`DrawSentence` 跳过该字继续（`pImage == NULL` 分支） |
| 整行不显示 | 字库档位与 `Size` 不匹配，`GetWordImage()` 没有对应 `case`，全部返回 `UNKNOW` |
| 整屏重复第一页内容 | 分页刷新漏发 `0xB0 \| page` 或列地址未归零 |
| 图片全 0x00 / 全 0xFF | 原图是黑底白图 / 透明背景，与 `Inverse` 不匹配 |
| `-Woverflow` 警告 | `dataSize` 为 `uint8_t`，大图字节数超过 255 |
| `failure to convert GBK to UTF-8` | 源文件含非 GBK 字符（常见于取模工具输出的小圆点 U+2219） |

## 约束

- 绘图 API 只改 `Gram`；只有 `Refresh()` 走总线。
- 不使用 `HAL_Delay()`，延时用 `BSP_DELAY_Us/Ms`。
- 分辨率、地址、命令表集中在 `.c` 顶部宏，换屏只改一处。
- 显示精度由调用方决定，驱动层不做单位换算与业务判断。
- 字库字符集按需增删，改完必须同步核对业务侧所有格式化串。
- 本层不调用 `sprintf` 之外的业务逻辑，`FomatDrawSentence` 只负责格式化与落位。

## 教学次序与验证点

| 步 | 内容 | 验证 |
|----|------|------|
| 1 | I2C 收发与命令/数据控制字节 | 逻辑分析仪看到 `78 00 AE` |
| 2 | `Init()` 命令表 | 发完 `0xAF` 后屏幕全黑不乱 |
| 3 | `Gram` + `Clear` + `Refresh` | `AllLightDemo` 全亮 |
| 4 | `FillRect` 与裁剪 | 任意坐标矩形位置正确、出界不越界 |
| 5 | 字库 + `BitPos` 解码 | 16 号 ASCII 正立清晰 |
| 6 | `DrawSentence` GBK 混排 | 中英混排不错位 |
| 7 | 应用层数据面板 | 数值刷新正常，缺字只缺单字不整行消失 |
| 8 | `FomatDrawSentence` | 调用点不再出现 `sprintf` |
| 9 | `DrawImage` + 取模 | 白底黑图正确显示，方向自检通过 |
| 10 | 按需刷新 | 数据不变时 `Refresh()` 立即返回 |

第 3 步是分水岭：全亮测试通过前不要调字库，否则无法区分通信问题与取模问题。
