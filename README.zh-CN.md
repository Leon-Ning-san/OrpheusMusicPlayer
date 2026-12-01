<div align="center">
  <img src="icon.jpg" width="120" alt="Orpheus Icon" />

  <h1>Orpheus</h1>

  <p>
    <strong><a href="README.md">English</a> | <a href="README.zh-CN.md">简体中文</a></strong>
  </p>

  <p>
    <strong>纯开源现代 Click Wheel 掌机无损音乐播放器 · 接入修复版 TriPlayer 后台音频（<code>v1.3.0</code>）</strong>
  </p>

  <p>
    <em>iPod 触控转盘 × Material You 三套主题 × 六轴旋屏 × 简洁直线进度条 × 原生 HTTPS 双语歌词 × 修复版 TriPlayer 后台听歌</em>
  </p>

  <p>
    <a href="https://github.com/Leon-Ning-san/OrpheusMusicPlayer/releases/latest">
      <img src="https://img.shields.io/github/v/release/Leon-Ning-san/OrpheusMusicPlayer?style=flat-square&color=2E67F6&label=Release" alt="Latest Release" />
    </a>
    <img src="https://img.shields.io/badge/Target-Switch_Homebrew_.nro_+_Fixed_TriPlayer-0F5E4C?style=flat-square" alt="Switch Homebrew" />
    <img src="https://img.shields.io/badge/Toolchain-devkitA64_%7C_libnx_%7C_C_%2F_C%2B%2B20-1C4EC9?style=flat-square" alt="Toolchain" />
    <img src="https://img.shields.io/badge/SDK-100%25_Clean--Room_Open--Source-2B453E?style=flat-square" alt="Clean Room" />
    <a href="LICENSE">
      <img src="https://img.shields.io/github/license/Leon-Ning-san/OrpheusMusicPlayer?style=flat-square" alt="MIT License" />
    </a>
  </p>

  <p>
    <a href="#界面预览">界面预览</a> ·
    <a href="#核心特性">核心特性</a> ·
    <a href="#已修复的-triplayer-问题">TriPlayer 修复项</a> ·
    <a href="#安装与使用">安装与使用</a> ·
    <a href="#歌词与在线匹配">歌词匹配</a> ·
    <a href="#后台听歌与游戏内浮层">后台与浮层</a> ·
    <a href="#按键与触控速查">操作速查</a> ·
    <a href="docs/USAGE_GUIDE.zh-CN.md">完整详细手册</a>
  </p>
</div>

---

> [!NOTE]
> **独立开源与合规声明**（详见 [DISCLAIMER.zh-CN.md](DISCLAIMER.zh-CN.md) · [triplayer/LICENSE](triplayer/LICENSE)）
> - **Orpheus** 基于公开开源工具链 `devkitA64`、`libnx`、`dr_libs`、`stb`、`SQLite` 与 `libtesla` 从零编写，并直接接入经 Bug 修复后的 MIT 开源 **TriPlayer**（`sys-triplayer` + `ovl-TriPlayer.ovl`）实现后台播放。
> - 本项目**不含任何闭源官方 SDK、密钥、系统破解或版权音频资源**，与任何硬件厂商无官方关联。

---

## 界面预览

### 竖屏掌机 iPod 模式（`720×1280` · 旋转机身或按 `Y` 键切换）

| 冰霜白 · 竖屏曲库与触控转盘 | 冰霜白 · 竖屏沉浸歌词界面 |
| :---: | :---: |
| <img src="previews/list_port.png" width="320" alt="竖屏曲库界面" /> | <img src="previews/player_port.png" width="320" alt="竖屏播放界面" /> |

### 横屏双栏模式（`1280×720` · 三套精调主题实时切换）

| 钛空黑 · 沉浸播放与双语歌词 | 青瓷绿 · 曲库与 Click Wheel |
| :---: | :---: |
| ![横屏钛空黑播放界面](previews/player_land.png) | ![横屏青瓷绿曲库界面](previews/list_sage.png) |

| 冰霜白 · 横屏默认曲库 |
| :---: |
| ![横屏冰霜白曲库界面](previews/list_land.png) |

---

## 核心特性

- **经典 Click Wheel × 现代 Material You 交互**
  - 环形触控转盘滑选曲目与调音，配合全实体手柄操控；全界面统一为**简洁直线进度条**与柔和过渡动画。
- **原生 `libnx` `audout` 独立直出音频线程（`v1.3.0`）**
  - 前台 `.nro` 彻底移除 SDL2 音频输出，改用高优先级（`0x2B`）原生 `audout` 与 `4 × 4096` 页对齐缓冲，消除软渲染卡顿导致的杂音与 `+` 退出卡死。
- **直接接入修复版 `sys-triplayer` 实现无缝后台听歌**
  - 在 `Orpheus.nro` 听歌时按 `HOME`、`+` 或点击「后台听歌」，自动释放前台 `audout` 并通过 `"tri"` IPC 将歌单、当前曲目、精确进度、音量与模式移交 **`sys-triplayer`**（TID `4200000000000FFF`）。
  - 游戏中呼出 **`ovl-TriPlayer.ovl`** 随时切歌/暂停/快进退；返回 `Orpheus.nro` 自动接管回前台同步歌词。
- **无损解码与多源双语歌词**
  - 前台与后台均支持 **FLAC（含 24-bit）、WAV、AIFF / AIFC、MP3、OGG (Vorbis)**。
  - 支持外挂 `.lrc` / `.txt`、内嵌标签、SD 卡离线缓存（`sdmc:/Orpheus/lyrics_cache/`）与原生 HTTPS（LRCLIB）在线搜词。

---

## 已修复的 TriPlayer 问题

`v1.3.0` 已移除了原有的自定义后台打包，改为直接接入并修复了 **`tallbl0nde/TriPlayer`** 的多项核心 Bug：

- **修复进游戏崩溃音频驱动与内存占用过高（Issue `#70`, `#31`, `#39`, `#80`）**：将原版长期占用系统音频渲染器的 `audren` 彻底替换为**按需申请的 `libnx` `audout`（4 × 4096 页对齐缓冲）**，在暂停/停止/休眠时立即释放 `audout` 与高优先读盘权限；同时将静态堆从 `2 MiB` 压降至 **`512 KiB`**（`0x80000`）。
- **修复现代系统构建与 HOS 19/20/21+ 开机兼容性（Issue `#81`, `#69`）**：修复 `sys-triplayer.json`（改用 `program_id`、39-bit `address_space_type: 3`、关闭 `force_debug`）；移除外部 `minIni`、`mpg123`、`freetype`、`libpng` 依赖，改用无外部库解码器 + `stb_image`。
- **修复安装插件后部分场景 `R` 键失灵（Issue `#77`）**：移除后台系统模块中错误的 `padConfigureInput` 接管逻辑，默认禁用易引发冲突的全局按键拦截。
- **修复浮层打开崩溃、空歌单无法播放及无进度拖动（Issue `#71`, `#79`, `#48`, `#50`）**：基于新版 `masagrator/libtesla` 重编 `ovl-TriPlayer.ovl`，解除对 `/switch/TriPlayer/data.sqlite3` 的强制依赖，打开空队列时自动扫描 `sdmc:/music`，修复进度条除零 NaN 问题，新增 `L`/`R` ±10 秒快进退与 `ZL`/`ZR` 调音，并修复 `Quit` 退出后台时的 IPC 等待卡死。

---

## 安装与使用

> 完整步骤与排障说明请看 [**docs/USAGE_GUIDE.zh-CN.md**](docs/USAGE_GUIDE.zh-CN.md)。

### 1. 下载文件（`v1.3.0`）

前往 [**GitHub Releases (v1.3.0)**](https://github.com/Leon-Ning-san/OrpheusMusicPlayer/releases/latest)：

| 文件名 | 内容说明 | 用途 |
| :--- | :--- | :--- |
| **`Orpheus-v1.3.0-Switch.nro`** | 主播放器程序（`Orpheus.nro`） | 前台转盘、封面、双语歌词及自动接力 TriPlayer |
| **`TriPlayer-Fixed-v1.3.0-Switch.zip`** | 修复版 `sys-triplayer`（`4200000000000FFF`）+ `ovl-TriPlayer.ovl` | 仅在需要切 `HOME` / 玩游戏时后台听歌才需安装 |

### 2. 部署到 SD 卡

1. 将 `Orpheus-v1.3.0-Switch.nro` 重命名为 `Orpheus.nro`，复制到：
   ```text
   sdmc:/switch/Orpheus/Orpheus.nro
   ```
2. *（若需后台听歌）* 将 **`TriPlayer-Fixed-v1.3.0-Switch.zip`** 直接解压并合并到 **SD 卡根目录**：
   ```text
   sdmc:/
   ├── atmosphere/contents/4200000000000FFF/
   │   ├── exefs.nsp
   │   ├── toolbox.json
   │   └── flags/boot2.flag
   └── switch/.overlays/
       └── ovl-TriPlayer.ovl
   ```
3. **完全重启 Switch 进入 Atmosphère**（若之前装过旧版 `sys-sirene` `4200000000051234` 或未修复版 TriPlayer，请先删干净旧目录再重启）。
4. 音乐放到 `sdmc:/music/`，在 Homebrew Menu 启动 **Orpheus** 即可。

---

## 歌词匹配

严格按以下顺序查找歌词：
1. 本地外挂 `.lrc` / 同目录带时间轴 `.txt`（同目录、`lyrics/`、`sdmc:/music/lyrics/`、`sdmc:/Orpheus/lyrics/` 等）；
2. 音频内嵌歌词（ID3v2、FLAC/OGG Vorbis、WAV、M4A、APEv2）；
3. 离线缓存：`sdmc:/Orpheus/lyrics_cache/`；
4. 联网时独立线程原生 HTTPS 查询 `lrclib.net`。

---

## 后台听歌与游戏内浮层

- **在 `Orpheus.nro` 中**：点击右上角 **`后台:开`** / **`后台听歌`**：
  - `A`：立即移交当前歌单与进度给 `sys-triplayer` 并退出主程序；
  - `Y`：开关 `HOME` / `+` 自动后台接力；
  - `X`：立即停止 `sys-triplayer` 后台播放。
- **游戏内浮层（`ovl-TriPlayer.ovl`）**：按 `L + ↓ + 右摇杆按下` 呼出 Tesla → **`TriPlayer`**：
  - 播放/暂停、上下曲、`L`/`R`（快退/快进 10 秒）、`ZL`/`ZR`（音量 ±5%）、循环/随机切换及 `Stop Sysmodule`。

---

## 按键与触控速查

| 按键 | 曲库列表页 | 沉浸播放 / 歌词页 |
| :--- | :--- | :--- |
| **`↑` / `↓` 或 左摇杆** | 上下选歌 | 十字键调节音量（±5%） |
| **右摇杆 `↑` / `↓`** | 音量 ±5% | 音量 ±5% |
| **左摇杆 `←` / `→`** | — | 快退 -10 秒 / 快进 +10 秒 |
| **`A`** | 播放 / 暂停 | 播放 / 暂停 |
| **`L` / `R` 或 `←` / `→`** | 上一曲 / 下一曲 | 上一曲 / 下一曲 |
| **`X`** | 进入播放与全屏双语歌词 | 返回曲库 |
| **`Y`** | 切换竖屏 / 横屏 | 切换横竖屏 |
| **`ZL` / `ZR`** | 收藏红心 / 切换主题 | 收藏红心 / 切换主题 |
| **`-`** | 软键盘搜歌 | 搜索曲库 |
| **`+` / `HOME`** | 退出 / 自动移交 `sys-triplayer` | 同左 |

---

## 从源码构建

```bash
export DEVKITPRO=/opt/devkitpro
export PATH="$DEVKITPRO/tools/bin:$DEVKITPRO/devkitA64/bin:$PATH"

# 1. Orpheus 主程序
make clean && make -j$(nproc)

# 2. 修复版 TriPlayer 后台模块与浮层（需将 libtesla 置于 triplayer/Overlay/libs/libTesla）
make -C triplayer/Common/libs/SQLite -j$(nproc)
make -C triplayer/Sysmodule clean && make -C triplayer/Sysmodule -j$(nproc)
make -C triplayer/Overlay clean && make -C triplayer/Overlay -j$(nproc)
```
