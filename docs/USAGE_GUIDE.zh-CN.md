# Orpheus 掌机 Homebrew 详细使用与排障手册（`v1.3.0`）

**[English](USAGE_GUIDE.md) | [简体中文](USAGE_GUIDE.zh-CN.md)**

> [!NOTE]
> 本文档适用于纯开源自制软件 **Orpheus（`v1.3.0`）**（基于 `devkitA64` / `libnx` 独立编写），使用范围与合规声明请见 [DISCLAIMER.zh-CN.md](../DISCLAIMER.zh-CN.md)（或 [DISCLAIMER.md](../DISCLAIMER.md)）。

---

## 目录

1. [组件构成与工作原理](#1-组件构成与工作原理)
2. [安装、升级与卸载旧插件](#2-安装升级与卸载旧插件)
3. [音乐格式与自动扫描目录](#3-音乐格式与自动扫描目录)
4. [歌词加载与掌机原生在线匹配](#4-歌词加载与掌机原生在线匹配)
5. [后台听歌与游戏内浮层完整用法](#5-后台听歌与游戏内浮层完整用法)
6. [按键、触控转盘与横竖屏操作](#6-按键触控转盘与横竖屏操作)
7. [内置「自检」诊断面板](#7-内置自检诊断面板)
8. [常见问题与故障排查](#8-常见问题与故障排查)

---

## 1. 组件构成与工作原理

完整套件（`Orpheus-v1.3.0-Homebrew-Full.zip`）由三个相互协作的开源组件构成：

| 组件 | 存储卡路径 | 作用说明 | 是否必装 |
| :--- | :--- | :--- | :--- |
| **`Orpheus.nro`** | `sdmc:/switch/Orpheus/Orpheus.nro` | 主播放器：Click Wheel 转盘、简洁直线进度条、专辑封面、双语滚动歌词、原生 HTTPS 在线搜词、红心收藏、软键盘搜索与原生 `libnx` `audout` 独立直出音频线程 | **必装** |
| **`sys-orpheus`** | `sdmc:/atmosphere/contents/4200000000051234/exefs.nsp` | 超轻量后台音频系统模块（`256 KiB` 静态堆，静态占用约 `0.70 MiB`；`FsPriority_Realtime` 读盘、`pscm` 休眠保护、`gpio` 耳机拔出暂停、`4 × 4096` `audout` 缓冲） | 后台听歌必装 |
| **`OrpheusOverlay.ovl`** | `sdmc:/switch/.overlays/OrpheusOverlay.ovl` | Tesla / Ultrahand 游戏内快捷浮层：播放/暂停、切歌、快进退 ±10 秒、调音量与选曲（首次打开空队列时自动扫歌） | 强烈推荐 |

---

## 2. 安装、升级与卸载旧插件

### 2.1 首次完整安装（推荐）

1. 前往 [**GitHub Releases**](https://github.com/Leon-Ning-san/SirenMusicPlayer/releases/latest) 下载 **`Orpheus-v1.3.0-Homebrew-Full.zip`**。
2. 用读卡器或 Hekate UMS（`Tools → USB Tools → SD Card`）连电脑。
3. 将压缩包内的 `atmosphere/` 和 `switch/` 解压合并到 SD 卡根目录。
4. 确认文件完整就位：
   ```text
   sdmc:/
   ├── atmosphere/contents/4200000000051234/
   │   ├── exefs.nsp
   │   ├── toolbox.json
   │   └── flags/boot2.flag
   └── switch/
       ├── Orpheus/Orpheus.nro
       └── .overlays/OrpheusOverlay.ovl
   ```
5. **彻底重启主机进入 Atmosphère**。

### 2.2 仅安装前台 `.nro`

1. 下载 **`Orpheus-v1.3.0-Switch.nro`** 并重命名为 `Orpheus.nro`，放入 `sdmc:/switch/Orpheus/Orpheus.nro`。
2. 无需重启，在 Homebrew Menu 直接打开即可。

### 2.3 从旧版本升级与删除旧插件

1. 连电脑后先删除 `sdmc:/atmosphere/contents/4200000000051234/`，以及 `sdmc:/switch/.overlays/` 下旧的浮层文件（如 `SireneOverlay.ovl` 或旧版 `OrpheusOverlay.ovl`）。
2. 若曾安装过其他后台播放器（如 `4200000000000FFF`），建议一并清理避免音频通道冲突。
3. 解压新版 `Orpheus-v1.3.0-Homebrew-Full.zip` 覆盖后**完整重启主机**。
4. 设置（`settings.cfg`）、收藏（`favorites.cfg`）与歌词缓存（`lyrics_cache/`）默认保存于 `sdmc:/Orpheus/`（若此前存在 `sdmc:/Sirene/` 会自动兼容读取）。

---

## 3. 音乐格式与自动扫描目录

### 3.1 支持格式

- **无损**：`FLAC`（16-bit / 24-bit）、`WAV`、`AIFF` / `AIFC`
- **有损**：`MP3`、`OGG (Vorbis)`

### 3.2 扫描目录清单

推荐统一放在 **`sdmc:/music/`**：

- **`sys-orpheus` 扫描 18 个常见目录**（深度上限 4 层，后台队列上限 **512 首**）：
  - `sdmc:/music`、`sdmc:/Music`、`sdmc:/MUSIC`、`sdmc:/Musics`
  - `sdmc:/Songs`、`sdmc:/Audio`、`sdmc:/Playlist`、`sdmc:/Downloads`
  - `sdmc:/MP3`、`sdmc:/FLAC`
  - `sdmc:/音乐`、`sdmc:/歌曲`、`sdmc:/CloudMusic`、`sdmc:/QQMusic`
  - `sdmc:/switch/music`、`sdmc:/switch/Orpheus`、`sdmc:/switch/Sirene`、`sdmc:/switch/Siren`
- **`Orpheus.nro`**：优先扫描上述目录，随后兜底扫描非系统 SD 目录（上限 **8192 首**）。

---

## 4. 歌词加载与掌机原生在线匹配

按严格优先级匹配：
1. 本地外挂 `.lrc` / 同目录带时间轴 `.txt`（歌曲同目录、`lyrics/`、`Lyrics/`、`lrc/`、上级 `lyrics/`、`sdmc:/music/lyrics/`、`sdmc:/lyrics/`、`sdmc:/Orpheus/lyrics/` 等）；
2. 音频内嵌歌词（ID3v2 `USLT`/`SYLT`/`TXXX`、FLAC/OGG Vorbis、WAV RIFF、M4A `©lyr`、APEv2）；
3. 本地离线缓存 `sdmc:/Orpheus/lyrics_cache/`；
4. 联网时由独立线程调用 `libnx` `socket` + `ssl` 访问 `https://lrclib.net` 并自动缓存到 SD 卡。

支持 UTF-8 / UTF-16LE / UTF-16BE / GBK 自动识别，以及同时间戳双行双语高亮显示。

---

## 5. 后台听歌与游戏内浮层完整用法

### 5.1 主程序「后台听歌」控制面板

点击右上角 **`后台:开`** / **`后台听歌`**：
- **`A`**：立刻将队列、曲目、进度、音量与模式移交 `sys-orpheus` 并退出；
- **`Y`**：切换按 `HOME` / `+` 自动后台接力；
- **`X`**：立即停止 `sys-orpheus` 后台播放。

### 5.2 游戏内浮层（`OrpheusOverlay.ovl`）

按 `L + ↓ + 右摇杆按下` 打开 Tesla → **`Orpheus`**：
- 若后台队列为空，首次打开会自动扫描 `sdmc:/music`；
- 菜单支持：`Play / Pause`、`Seek (L -10s / R +10s)`、`Next Track`、`Previous Track`、`Volume`（浮层任意位置按 `ZL`/`ZR` 亦可调节）、`Loop Mode`、`Track List`、`Scan sdmc:/music` 与 `Stop Background Audio`。

### 5.3 硬件兼容性保护

- **游戏音频零冲突**：后台仅使用 `audout`，并在暂停/停止/空闲时彻底释放输出会话；
- **休眠保护**：接入 `pscm`（依赖 `PscPmModuleId_Audio`），系统进入休眠前自动暂停、释放 `audout` 再应答，避免唤醒破音；
- **耳机拔出自动暂停**：检测 GPIO 引脚 `0x15` 拔出跳变自动暂停播放。

---

## 6. 按键、触控转盘与横竖屏操作

| 按键 | 曲库列表页 | 沉浸播放 / 歌词页 |
| :--- | :--- | :--- |
| **`↑` / `↓` 或 左摇杆** | 选择曲目 | 十字键调节音量（±5%） |
| **右摇杆 `↑` / `↓`** | 调节音量（±5%） | 调节音量（±5%） |
| **左摇杆 `←` / `→`** | — | 快退 -10 秒 / 快进 +10 秒 |
| **`A`** | 播放 / 暂停 | 播放 / 暂停 |
| **`L` / `R` 或 `←` / `→`** | 上一曲 / 下一曲 | 上一曲 / 下一曲 |
| **`X`** | 进入播放与全屏双语歌词 | 返回曲库 |
| **`Y`** | 切换 `720×1280` / `1280×720` | 切换横竖屏 |
| **`ZL` / `ZR`** | 红心收藏 / 切换主题 | 红心收藏 / 切换主题 |
| **`-`** | 搜索曲库 | 搜索曲库 |
| **`+` / `HOME`** | 退出 / 自动移交后台 | 退出 / 自动移交后台 |

---

## 7. 内置「自检」诊断面板

点击底栏 **`自检`** 可一键查看：
- 音频驱动状态（`libnx audout`）、队列字节数、环形缓冲帧数、解码块数、采样率、声道数；
- `sys-orpheus` 后台模块连接状态；
- 当前歌词来源或在线匹配诊断信息。

---

## 8. 常见问题与故障排查

- **按 HOME 切出后音乐停了**：确认已解压 `Orpheus-v1.3.0-Homebrew-Full.zip` 至 SD 卡根目录，确认 `sdmc:/atmosphere/contents/4200000000051234/exefs.nsp` 与 `flags/boot2.flag` 存在并**完整重启主机**。
- **浮层提示 `sys-orpheus is not running`**：在 Toolbox / Ultrahand 启用 TID `4200000000051234` 后重启。
- **重置单曲缓存歌词**：删除 `sdmc:/Orpheus/lyrics_cache/` 下对应缓存文件，或直接在歌曲旁放置同名 `.lrc`。
