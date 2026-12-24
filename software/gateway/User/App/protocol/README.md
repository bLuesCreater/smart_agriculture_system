# App protocol

无状态的协议换算函数集合：输入原始字节，输出物理量或字值。不持有状态、不碰硬件、不依赖 HAL。

## 接口

```c
uint8_t APP_PROTOCOL_GbkRaw2Word(const uint8_t * pRaw, uint16_t * pWord);
```

| 输入首字节 | 行为 | 返回 |
|------------|------|------|
| `< 0x80` | 单字节（ASCII）字符，`*pWord` = 该字节 | 1 |
| `>= 0x80` | 双字节 GBK，`*pWord` = (高字节 << 8) \| 低字节 | 2 |

返回值是**消耗的字节数**，调用方按返回值推进指针。

## 使用方

[Components/oled/components_oled.c](../../Components/oled/components_oled.c) 的 `COMPONENTS_OLED_DrawSentence()` 用它把 GBK 字符串拆成单字，再查字库。

## 注意

- 不校验 GBK 合法性，也不判断传入的是不是 `'\0'`：传空字符会返回 1、`*pWord` = 0，结束判断由调用方做（`DrawSentence` 在循环条件里判 `*pRaw != '\0'`）。
- `pRaw` 指向双字节字符时至少要保证还有第 2 个字节可读，本函数不做边界检查。
- `pWord` 为 `NULL` 会直接崩，由调用方保证非空。

## 待办

- 文件头注释仍写着旧名 `common_protocol.c` / `common_protocol.h`（改名时漏了），需要修正。
- 后续温度、湿度、CO2 等帧的校验与换算也放这里，保持纯函数、无全局变量。
