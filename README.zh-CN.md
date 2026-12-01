<div align="center">
  <img src="icon.jpg" width="120" alt="Orpheus Icon" />

  <h1>Orpheus</h1>

  <p>
    <strong>[English](README.md) | [简体中文](README.zh-CN.md)</strong>
  </p>

  <p>
    <strong>纯开源现代 Click Wheel 掌机无损音乐播放器 &amp; 后台音频套件（<code>v1.3.0</code>）</strong>
  </p>

  <p>
    <em>iPod 触控转盘 × Material You 三套主题 × 六轴旋屏 × 简洁直线进度条 × 原生 HTTPS 双语歌词 × 无感后台听歌 &amp; 游戏内浮层</em>
  </p>

  <p>
    <a href="https://github.com/Leon-Ning-san/SirenMusicPlayer/releases/latest">
      <img src="https://img.shields.io/github/v/release/Leon-Ning-san/SirenMusicPlayer?style=flat-square&color=2E67F6&label=Release" alt="Latest Release" />
    </a>
    <img src="https://img.shields.io/badge/Target-Switch_Homebrew_.nro_+_sysmodule_+_ovl-0F5E4C?style=flat-square" alt="Switch Homebrew" />
    <img src="https://img.shields.io/badge/Toolchain-devkitA64_%7C_libnx_%7C_C_%2F_C%2B%2B20-1C4EC9?style=flat-square" alt="Toolchain" />
    <img src="https://img.shields.io/badge/SDK-100%25_Clean--Room_Open--Source-2B453E?style=flat-square" alt="Clean Room" />
    <a href="LICENSE">
      <img src="https://img.shields.io/github/license/Leon-Ning-san/SirenMusicPlayer?style=flat-square" alt="MIT License" />
    </a>
  </p>

  <p>
    <a href="#界面预览">界面预览</a> ·
    <a href="#核心特性">核心特性</a> ·
    <a href="#安装与使用">安装与使用</a> ·
    <a href="#歌词与在线匹配">歌词与在线匹配</a> ·
    <a href="#后台听歌与游戏内浮层">后台听歌与浮层</a> ·
    <a href="#按键与触控速查">操作速查</a> ·
    <a href="#常见问题-faq">常见问题</a> ·
    <a href="docs/USAGE_GUIDE.zh-CN.md">完整详细手册</a>
  </p>
</div>

---

> [!NOTE]
> **独立开源与合规声明**（详见 [DISCLAIMER.zh-CN.md](DISCLAIMER.zh-CN.md) / [DISCLAIMER.md](DISCLAIMER.md)）
> - **Orpheus** 是一个基于 `devkitA64`、`libnx`、`dr_libs`、`stb` 与 `libtesla` 从零编写的个人技术研究与开源自制软件项目，**不包含任何官方闭源 SDK、专有固件代码、密钥或系统绕过/修改机制**。
> - 本项目与任何硬件及游戏机制造商均**无任何官方关联、授权或背书**；软件本身**不内置、不提供、不分发任何受版权保护的音频资源**，仅用于播放用户个人合法持有的本地音频文件。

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
  - 环形触控转盘支持顺滑滚动曲库与调节音量，同时兼顾全实体手柄盲操。
  - 迷你播控条、列表底部与沉浸播放页统一采用**简洁直线进度条**与柔和淡入淡出转场。
- **原生 `libnx` `audout` 独立直出音频引擎（`v1.3.0`）**
  - 前台 `.nro` 音频输出彻底移除 SDL2，改用高优先级（`0x2B`）**原生 `libnx` `audout` 独立音频线程**与 `4 × 4096` 页对齐环形缓冲，完全不受 UI 封面解码或字体渲染阻塞影响。
  - 修复重采样缓冲尾部丢帧问题；暂停、挂起或按 `+` 退出时毫秒级释放 `audout` 会话，消除退出卡死与音频杂音爆音。
- **六轴重力自动旋屏 + 三套手工主题**
  - 竖握自动切换 **720×1280**，横握恢复 **1280×720**（也可按 `Y` 手动锁定/切换）。
  - 内置 **冰霜白（Frost Silver）**、**钛空黑（Titanium Dark）**、**青瓷绿（Dynamic Sage）**，按 `ZR` 一键切换并持久化保存。
- **纯 CPU 线性帧缓冲直出 · 零着色器卡顿**
  - 纯 C 软光栅直接渲染到线性 `RGBA8888` 帧缓冲，抗锯齿圆角、封面缩略图与内嵌字体全本地完成。
- **本地无损解码与多源双语歌词**
  - 支持 **FLAC（含 24-bit）、WAV、AIFF / AIFC、MP3、OGG (Vorbis)**。
  - 支持外挂 `.lrc` / 时间轴 `.txt`、MP3 ID3v2 / FLAC / OGG / WAV / M4A / APEv2 内嵌歌词、离线缓存（`sdmc:/Orpheus/lyrics_cache/`）及掌机原生异步 HTTPS 在线匹配（LRCLIB），支持 UTF-8 / UTF-16 / GBK 与双行双语显示。
- **超轻量后台听歌模块（`sys-orpheus`）+ 游戏内 Tesla 浮层（`OrpheusOverlay.ovl`）**
  - `sys-orpheus` 使用 **256 KiB 静态堆**（总内存占用约 **0.70 MiB**，64 位 39-bit NPDM），适配现代 Atmosphère（含 HOS 19/20/21+）。
  - 升级两段式 `svcWaitSynchronization` + `svcReplyAndReceive` CMIF IPC 循环、`HOS 12+` `sm:tipc` 预检、播放期 `FsPriority_Realtime` 实时读盘优先级、`pscm` 休眠保护（睡前暂停并释放 `audout` 再应答）以及 `gpio` 3.5mm 耳机拔出自动暂停。
  - 空闲/暂停/休眠时完全释放 `audout`，不占用游戏音频通道；按 `HOME` 或 `+` 退出 `Orpheus.nro` 时自动移交歌单与进度，回前台自动接管。
  - `OrpheusOverlay.ovl` 在首次打开且后台队列为空时自动扫描 SD 曲库，游戏内无需先开主程序也能直接播放。

---

## 安装与使用

> 完整图文路径、扫描目录与排障步骤请参阅：[**docs/USAGE_GUIDE.zh-CN.md**](docs/USAGE_GUIDE.zh-CN.md)。

### 1. 下载版本（`v1.3.0`）

前往 [**GitHub Releases (v1.3.0)**](https://github.com/Leon-Ning-san/SirenMusicPlayer/releases/latest) 下载：

| 安装包 | 包含内容 | 适用场景 |
| :--- | :--- | :--- |
| **`Orpheus-v1.3.0-Homebrew-Full.zip`**（**推荐**） | `Orpheus.nro` 主程序 + `sys-orpheus` 后台模块 + `OrpheusOverlay.ovl` 浮层 | **按 HOME 回桌面或玩游戏时后台持续听歌**，同时享有完整前台封面与双语歌词 |
| **`Orpheus-v1.3.0-Switch.nro`** | 仅 `Orpheus.nro` 主程序 | 仅前台听歌与看双语歌词（不安装系统模块，切出后系统会挂起前台程序） |

### 2. 部署到 SD 卡

#### 方案 A：完整包安装（支持后台听歌 + 游戏内切歌）

1. 将 **`Orpheus-v1.3.0-Homebrew-Full.zip`** 直接解压并合并到 **SD 卡根目录**（提示合并文件夹时选合并/覆盖）。
2. 确认以下文件位置正确：
   ```text
   sdmc:/
   ├── atmosphere/
   │   └── contents/
   │       └── 4200000000051234/
   │           ├── exefs.nsp          # sys-orpheus 后台音频模块
   │           ├── toolbox.json       # Toolbox / Ultrahand 开关配置
   │           └── flags/
   │               └── boot2.flag     # 开机自动加载标记（删掉即改为手动开关）
   └── switch/
       ├── Orpheus/
       │   └── Orpheus.nro            # 主播放器程序
       └── .overlays/
           └── OrpheusOverlay.ovl     # Tesla / Ultrahand 游戏内快捷浮层
   ```
3. **彻底重启主机进入 Atmosphère**（让 `sys-orpheus` 生效），将音乐放入 `sdmc:/music/`，在 Homebrew Menu 打开 **Orpheus** 即可。

#### 方案 B：仅装主程序 `.nro`

1. 将 `Orpheus-v1.3.0-Switch.nro` 重命名为 `Orpheus.nro`，放到 `sdmc:/switch/Orpheus/Orpheus.nro`。
2. 无需重启，在 Homebrew Menu 直接打开使用。

---

## 歌词与在线匹配

切歌时严格按以下顺序查找歌词：
1. 本地同目录及常见公共目录的外挂 `.lrc` / 带时间轴 `.txt`（如 `sdmc:/music/lyrics/`、`sdmc:/Orpheus/lyrics/` 等）；
2. 音频内嵌歌词（ID3v2 `USLT`/`SYLT`/`TXXX`、FLAC/OGG Vorbis、WAV RIFF、M4A `©lyr`、APEv2）；
3. 本地在线缓存：`sdmc:/Orpheus/lyrics_cache/`；
4. 联网状态下由独立线程通过 `libnx` 原生 HTTPS 请求 `lrclib.net` 并自动缓存到本地。

---

## 后台听歌与游戏内浮层

- **在 `Orpheus.nro` 内**：点击右上角 **`后台:开`** / **`后台听歌`**：
  - `A`：立刻切入后台继续听并退出主程序；
  - `Y`：开启/关闭按 `HOME` / `+` 时自动接力后台；
  - `X`：立即停止 `sys-orpheus` 后台播放。
- **游戏内浮层（`OrpheusOverlay.ovl`）**：按 `L + ↓ + 右摇杆按下` 呼出 Tesla / Ultrahand → 选择 **`Orpheus`**：
  - 播放/暂停、快进退 ±10 秒（`L`/`R`）、上下曲、音量调整（任意界面按 `ZL`/`ZR`）、循环模式切换、选曲列表、扫描曲库与停止后台播放。

---

## 按键与触控速查

| 按键 | 曲库列表页 | 沉浸播放 / 歌词页 |
| :--- | :--- | :--- |
| **`↑` / `↓` 或 左摇杆** | 上下选择曲目 | 十字键调节音量（±5%） |
| **右摇杆 `↑` / `↓`** | 调节音量（±5%） | 调节音量（±5%） |
| **左摇杆 `←` / `→`** | — | 快退 -10 秒 / 快进 +10 秒 |
| **`A`** | 播放 / 暂停选中歌曲 | 播放 / 暂停 |
| **`L` / `R` 或 `←` / `→`** | 上一曲 / 下一曲 | 上一曲 / 下一曲 |
| **`X`** | 进入沉浸播放与全屏双语歌词 | 返回曲库列表 |
| **`Y`** | 切换横屏 / 竖屏 | 切换横屏 / 竖屏 |
| **`ZL` / `ZR`** | 收藏红心 / 切换主题 | 收藏红心 / 切换主题 |
| **`-`** | 呼出软键盘搜索曲库 | 搜索曲库 |
| **`+` / `HOME`** | 退出或自动移交 `sys-orpheus` 后台 | 同左 |

---

## 从源码构建

依赖公开开源工具链 [devkitPro `devkitA64`](https://devkitpro.org/) + `libnx`：

```bash
export DEVKITPRO=/opt/devkitpro
export PATH="$DEVKITPRO/tools/bin:$DEVKITPRO/devkitA64/bin:$PATH"

# 1. 主播放器 (.nro)
make clean && make -j$(nproc)

# 2. 后台音频模块 (sys-orpheus -> sysmodule/sys-orpheus.nsp)
make -C sysmodule clean && make -C sysmodule -j$(nproc)

# 3. Tesla 浮层 (需先放置 libtesla 到 overlay/libs/libtesla)
make -C overlay clean && make -C overlay -j$(nproc)
```

---

## 常见问题 FAQ

<details>
<summary><b>1. 升级前如何彻底删除以前装过的旧版插件？</b></summary>

1. 用读卡器或 Hekate UMS（`Tools → USB Tools → SD Card`）连电脑；
2. 删除 `sdmc:/atmosphere/contents/4200000000051234/` 以及 `sdmc:/switch/.overlays/` 下的旧浮层文件（如 `SireneOverlay.ovl` 或旧版 `OrpheusOverlay.ovl`）；
3. 解压覆盖新版 `Orpheus-v1.3.0-Homebrew-Full.zip` 后**完整重启 Switch**。

</details>

<details>
<summary><b>2. 按 HOME 回桌面后音乐停了怎么办？</b></summary>

- 请确认安装的是 **`Orpheus-v1.3.0-Homebrew-Full.zip`**（仅安装 `.nro` 无法后台播放）；
- 确认存在 `sdmc:/atmosphere/contents/4200000000051234/exefs.nsp` 与 `flags/boot2.flag` 并**已重启**；
- 确认主程序右上角显示为 **`后台:开`**。

</details>

<details>
<summary><b>3. 休眠与拔出有线耳机时如何表现？</b></summary>

- `sys-orpheus` 接入 `pscm` 电源状态管理，主机入睡前自动暂停并安全释放 `audout`，防止唤醒后音频异常；
- 拔出 3.5mm 有线耳机时（`gpio` 引脚 `0x15` `Low -> High` 跳变）会自动暂停后台播放。

</details>
