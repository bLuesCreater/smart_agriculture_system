# 修复 Logic 2（Saleae）在 GNOME Dock 显示齿轮图标

## 摘要

Logic 2 运行后，Ubuntu Dock（GNOME Shell 50.1，Wayland 会话）里出现的窗口图标是系统默认的“齿轮”，而不是 Logic 自己的图标。

根因沿用 2026-11-17 同类问题（STM32CubeMX / STM32CubeIDE 齿轮图标）的判断思路：**图标资源本身没问题，是“运行中的窗口”没能关联到启动器（.desktop）**，于是 GNOME 用兜底图标。区别在于，上次有效的 `StartupWMClass=logic` 现在失效了，原因是 Logic 已改为 **Wayland 原生运行**，GNOME 只能拿到 `app_id`，而 `app_id` 来自 Electron 的 `productName`（`Logic`，大写 L），与现有配置的大小写不一致。

## 现状分析（已核实的事实）

| 项 | 实测结果 |
|---|---|
| 会话 | `XDG_SESSION_TYPE=wayland`，`XDG_CURRENT_DESKTOP=ubuntu:GNOME`，GNOME Shell 50.1 / mutter 50.1 |
| 运行实例 | `/tmp/.mount_Logic-nlmIOO/usr/lib/logic/Logic.bin --no-sandbox`，渲染进程带 `--ozone-platform=wayland`（Wayland 原生，非 XWayland） |
| 启动器 | `~/.local/share/applications/logic.desktop`（小写文件名），含 `Icon=logic`、`StartupWMClass=logic` |
| 图标资源 | `~/.local/share/icons/hicolor/{128x128,256x256,512x512}/apps/logic.png`（实际均为 1024×1024 PNG），本地 hicolor 已有 `index.theme`，`icon-theme.cache` 存在 |
| 图标能否解析 | 用 GTK `IconTheme.lookup_icon("logic")` 实测：Yaru / hicolor / Adwaita 三个主题均能返回 `.../hicolor/128x128/apps/logic.png`；`lookup_icon("Logic")` 返回 `None` → **图标侧没有问题，且图标名区分大小写** |
| 应用真实标识 | AppImage 内置桌面文件名为 `Logic.desktop`（大写 L，无 Icon 行）；`app.asar` 内 `package.json` 为 `"name": "Logic"`、`"productName": "Logic"` |
| desktop 文件合法性 | `desktop-file-validate` 无报错；`/usr/share/applications` 下没有重复的 logic 条目 |
| Dock 收藏 | `favorite-apps` 中没有 Logic（属于“运行中但未固定”的应用项，因此更依赖 app_id 关联） |

**结论**：Wayland 下窗口的 `app_id` 为 `Logic`（Electron productName），而桌面文件名是 `logic.desktop`、`StartupWMClass=logic` —— 两者大小写都不匹配，GNOME 无法把窗口并入启动器条目，于是显示齿轮兜底图标。11-17 那次能修好，是因为当时走的是 XWayland，`WM_CLASS=("logic","Logic")` 的 instance 名恰好等于 `logic`。

参考经验（项目记忆）：`StartupWMClass` 必须与运行时窗口标识精确匹配；图标需在 hicolor 标准目录且有 `index.theme`；改完要刷新缓存，已固定的图标需取消再重新固定。

## 方案

统一把“标识”改成 `Logic`（与上游 AppImage 自带的 `Logic.desktop`、Electron `productName` 保持一致），而不是把应用名改小写。

### 1. 备份现有启动器

```bash
cp ~/.local/share/applications/logic.desktop ~/.local/share/applications/logic.desktop.bak
```

### 2. 重写启动器并改名为 `Logic.desktop`

删除 `~/.local/share/applications/logic.desktop`，新建 `~/.local/share/applications/Logic.desktop`：

```ini
[Desktop Entry]
Version=1.5
Type=Application
Name=Logic
Comment=Saleae Logic 2 Logic Analyzer
Exec=/home/blues/Applications/Logic-2.4.48-linux-x64.AppImage %U
Icon=logic
Terminal=false
Categories=Development;Engineering;Electronics;
MimeType=application/x-logic;
StartupWMClass=Logic
X-AppImage-Version=2.4.48
X-AppImage-Arch=x86_64
```

要点：
- 文件名 → `Logic.desktop`，使 `app_id + ".desktop"` 能精确命中（这是 GNOME 关联 Wayland 窗口的主要路径）。
- `StartupWMClass=Logic`（大写 L），作为第二条匹配路径；Wayland 下 GNOME 用 `app_id` 去比对它。
- `Icon=logic` 保持小写，因为实际图标文件名是 `logic.png`（`Logic` 查不到，已实测）。
- 只保留一个桌面条目，避免 Dock/应用列表出现两个 Logic。

### 3. 刷新缓存（不改动任何图标文件）

```bash
update-desktop-database ~/.local/share/applications
gtk-update-icon-cache -f -t ~/.local/share/icons/hicolor
```

图标文件保持现状即可：实测能被正确解析，1024×1024 放在 128/256/512 目录只是尺寸标注不规范，不影响显示，本次不动它（不做无关改动）。

### 4. 生效

当前有一个 Logic 实例正在运行（日志显示刚做过采集）。**不主动 kill 它**，由用户自己退出 Logic 再重新打开验证；若用户同意，也可由我执行重启。

## 假设与决策

- **决策**：以“改标识大小写”为主要修法，而不是新增 `--class=logic` 启动参数或强制回退 XWayland —— 前两者都会改变应用运行方式，属于副作用更大的兜底手段。
- **假设**：Wayland 下 Electron 的 `app_id` 等于 `productName`（`Logic`）。证据是：若 `app_id` 为 `logic`，现有 `StartupWMClass=logic` 本应生效，但实际显示齿轮；且 `package.json` 的 `name`/`productName` 均为 `Logic`。
- **备选（若不成立）**：见下方“若仍未修复”。
- 本次改动全部在 `$HOME` 下的用户级配置，不动 `/usr/share`，不需要 sudo。

## 若仍未修复（按顺序兜底）

1. **抓真实 `app_id`**（最权威）：先退出 Logic，然后
   ```bash
   WAYLAND_DEBUG=1 ~/Applications/Logic-2.4.48-linux-x64.AppImage 2>&1 | grep -m3 set_app_id
   ```
   按输出值把 `StartupWMClass` 与桌面文件名改成一致后重试。
2. **强制指定窗口标识**：在 `Exec` 里加 `--class=Logic`（Chromium/Electron 会用它设置 WM_CLASS 与 Wayland app_id），再 `StartupWMClass=Logic`。
3. **回退 XWayland**：`Exec=... --ozone-platform=x11 %U`，此时窗口有真实 `WM_CLASS`，可用 `xprop WM_CLASS` 验证，并把 `StartupWMClass` 设为 instance 名（小写 `logic`，与 11-17 的旧配置一致）。
4. 若 Logic 之前被固定到 Dock：先取消固定再重新固定，刷新窗口↔启动器关联。

## 验证步骤

1. `desktop-file-validate ~/.local/share/applications/Logic.desktop` 无输出（无错误）。
2. `ls ~/.local/share/applications | grep -i logic` 只剩 `Logic.desktop`（+ 备份文件）。
3. 用户退出并重开 Logic 后，Dock 中运行项显示 Logic 图形图标，不再是齿轮；`Alt+Tab`/顶部栏应用名显示为 “Logic”。
4. 右键运行项 → “新建窗口/固定”等菜单项可用（说明已识别为应用而非匿名窗口）。
5. 若第 3 步仍为齿轮，转入上面的兜底流程，并按实测 `app_id` 修正。

## 回滚

```bash
rm ~/.local/share/applications/Logic.desktop
mv ~/.local/share/applications/logic.desktop.bak ~/.local/share/applications/logic.desktop
update-desktop-database ~/.local/share/applications
```
