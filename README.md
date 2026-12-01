<div align="center">
  <img src="icon.jpg" width="120" alt="Sirène Icon" />

  <h1>Sirène</h1>

  <p>
    <strong>把掌机变成一台现代 Click Wheel 音乐播放器 · Clean-Room Open-Source Homebrew (<code>.nro</code>)</strong>
  </p>

  <p>
    <em>iPod Click Wheel 触控转盘 × Material You 三套主题 × 六轴横竖屏旋屏 × 本地/内嵌/原生 HTTPS 双语歌词 × 无感后台听歌 & 游戏内浮层</em>
  </p>

  <p>
    <a href="https://github.com/Leon-Ning-san/SirenMusicPlayer/releases/latest">
      <img src="https://img.shields.io/github/v/release/Leon-Ning-san/SirenMusicPlayer?style=flat-square&color=2E67F6&label=Release" alt="Latest Release" />
    </a>
    <img src="https://img.shields.io/badge/Target-Homebrew_.nro_+_sysmodule_+_ovl-0F5E4C?style=flat-square" alt="Homebrew NRO" />
    <img src="https://img.shields.io/badge/Toolchain-devkitA64_%7C_C_%2F_C%2B%2B17-1C4EC9?style=flat-square" alt="Toolchain" />
    <img src="https://img.shields.io/badge/SDK-100%25_Open--Source_Clean--Room-2B453E?style=flat-square" alt="Clean Room" />
    <a href="LICENSE">
      <img src="https://img.shields.io/github/license/Leon-Ning-san/SirenMusicPlayer?style=flat-square" alt="MIT License" />
    </a>
  </p>

  <p>
    <a href="#界面预览">界面预览</a> ·
    <a href="#核心特性">核心特性</a> ·
    <a href="#安装与使用教程">安装与使用教程</a> ·
    <a href="#歌词显示与在线匹配">歌词与在线匹配</a> ·
    <a href="#后台听歌与游戏内浮层">后台听歌插件</a> ·
    <a href="#按键与触控速查">操作速查</a> ·
    <a href="#常见问题-faq">常见问题</a> ·
    <a href="docs/USAGE_GUIDE.md">📖 完整详细手册</a>
  </p>
</div>

---

> [!NOTE]
> **独立开源与合规声明 / Independent Clean-Room Notice**
> - **Sirène** 是一个纯个人技术研究与开源自制软件项目，基于 `devkitA64`、`libnx`、`dr_libs`、`stb` 等公开开源工具链从零编写，**不包含任何官方闭源 SDK、专有固件代码、密钥或系统绕过/修改机制**。
> - 本项目与任何硬件及游戏机制造商均**无任何官方关联、授权或背书**；软件本身**不内置、不提供、不分发任何受版权保护的音频内容**，仅用于播放用户个人合法持有的本地音频文件。完整说明见 [DISCLAIMER.md](DISCLAIMER.md)。

---

## 界面预览

### 竖屏掌机 iPod 模式（720×1280 · 旋转机身或按 `Y` 键一键切换）

| 冰霜白 · 竖屏曲库与触控转盘 | 冰霜白 · 竖屏沉浸歌词与波浪进度条 |
| :---: | :---: |
| <img src="previews/list_port.png" width="320" alt="竖屏曲库界面" /> | <img src="previews/player_port.png" width="320" alt="竖屏播放界面" /> |

### 横屏双栏模式（1280×720 · 三套精调主题实时切换）

| 钛空黑 · 沉浸播放与双语歌词 | 青瓷绿 · 曲库与 Click Wheel |
| :---: | :---: |
| ![横屏钛空黑播放界面](previews/player_land.png) | ![横屏青瓷绿曲库界面](previews/list_sage.png) |

| 冰霜白 · 横屏默认曲库 |
| :---: |
| ![横屏冰霜白曲库界面](previews/list_land.png) |

---

## 核心特性

- **经典 Click Wheel × 现代 Material You 交互**
  - 完整复刻经典掌上音乐播放器的环形触控转盘：**滑转盘即可顺滑滚动曲库或调节音量**，兼顾单手全触控与实体手柄盲操。
  - 播放状态内置 **Material 3 波浪进度条**（播放时律动起伏，暂停时平滑收直）与淡入淡出转场动画。
- **六轴重力感应自动旋屏 + 一键横竖屏切换**
  - 原生接入六轴姿态传感，竖握机身自动切换为 **720×1280 竖屏 iPod 比例**，横握恢复 **1280×720 双栏布局**；也可随时按 `Y` 键或触控按钮手动锁定/切换。
- **三套手工精调配色主题**
  - 内置 **冰霜白（Frost Silver）**、**钛空黑（Titanium Dark）**、**青瓷绿（Dynamic Sage）**，按 `ZR` 或触控按钮无缝切换并持久化保存。
- **纯 CPU 线性帧缓冲直出 · 零着色器卡顿**
  - 纯 C 软光栅直接渲染到 `libnx` 线性 RGBA8888 帧缓冲，抗锯齿圆角、封面缩略图与内嵌中日英字体（Noto Sans SC）全本地完成，启动快、功耗低、无外部资源依赖。
- **本地无损解码与多源双语歌词（含掌机原生 HTTPS 在线匹配）**
  - 纯开源解码后端（`dr_mp3` / `dr_flac` / `dr_wav` / `stb_vorbis` / 自研纯 C AIFF 解码器），支持 **FLAC（含 24-bit）、WAV、AIFF / AIFC、MP3、OGG**。
  - 支持 **外挂 `.lrc` / 时间轴 `.txt`**、**MP3 ID3v2 / FLAC / OGG / WAV / M4A / APEv2 内嵌歌词**，并新增 **掌机原生 `libnx` HTTPS 在线歌词匹配（LRCLIB）与 SD 卡离线缓存**，自动识别 UTF-8 / UTF-16 / GBK 编码并双语两行同步高亮显示。
- **无感后台听歌（`sys-sirene`）+ 游戏内 Tesla 浮层（`.ovl`）**
  - 安装完整包后，在 `Sirène.nro` 听歌时**直接按 `HOME` 键回桌面 / 启动游戏，或按 `+` 退出，均会自动将歌单、精确进度与音量移交后台继续播放**；切回 `Sirène.nro` 自动无缝接管前台恢复双语歌词。
  - 顶栏新增 **`后台:开 / 后台听歌`** 专属控制面板；游戏中随时呼出 Tesla / Ultrahand 浮层切歌、快进退 ±10 秒、调音量、切循环模式与选曲。
- **完整本地曲库管理与自检诊断**
  - 自动扫描 SD 卡音乐目录（上限 8192 首），内置 **红心收藏（`ZL`）**、**原生软键盘关键词搜索（`-`）**、**列表循环 / 单曲循环 / 随机播放** 以及 **一键「自检」诊断面板**。

---

## 安装与使用教程

> 📘 想查看更详细的图文路径说明、全部扫描目录列表、命名优化建议与排障步骤？请参阅完整手册：[**docs/USAGE_GUIDE.md**](docs/USAGE_GUIDE.md)。

### 1. 选择适合你的安装包

前往 [**GitHub Releases 最新版本**](https://github.com/Leon-Ning-san/SirenMusicPlayer/releases/latest) 下载对应压缩包或单文件：

| 下载文件 | 包含内容 | 适用场景 |
| :--- | :--- | :--- |
| **`Sirene-v1.3.0-Homebrew-Full.zip`**（**推荐**） | `Sirene.nro` 主程序 + `sys-sirene` 后台音频模块 + `SireneOverlay.ovl` 游戏内浮层 | **想要切回桌面或游玩游戏时后台持续听歌**，同时享有完整前台封面与歌词体验 |
| **`Sirene-v1.3.0-Switch.nro`** | 仅 `Sirène` 主程序 `.nro` | 只需前台听歌与看双语歌词（不安装系统模块，按 `HOME` 切出后系统会暂停前台程序） |

---

### 2. 部署到存储卡（SD 卡）

#### 方案 A：完整安装（推荐 · 支持后台听歌 + 游戏内切歌）

1. 将下载的 **`Sirene-v1.3.0-Homebrew-Full.zip`** **直接解压并合并到 SD 卡根目录**（遇到同名目录选择“合并”即可，不会覆盖已有系统文件）。
2. 确认 SD 卡内文件位置如下：
   ```text
   sdmc:/
   ├── atmosphere/
   │   └── contents/
   │       └── 4200000000051234/
   │           ├── exefs.nsp          # sys-sirene 超轻量后台音频模块（256 KiB 静态堆，总占用 < 0.7 MiB）
   │           ├── toolbox.json       # 支持在 Toolbox / Ultrahand 中一键开关
   │           └── flags/
   │               └── boot2.flag     # 开机自动启动标记（删掉即改为手动启停）
   └── switch/
       ├── Sirene/
       │   └── Sirene.nro             # Sirène 主播放器（原生 libnx audout 直出 + 无缝接力后台）
       └── .overlays/
           └── SireneOverlay.ovl      # Tesla / Ultrahand 游戏内快捷浮层
   ```
3. **重启主机进入 Atmosphère 自制系统**（让 `sys-sirene` 模块随开机加载生效；也可通过 Hekate Toolbox / Ultrahand 手动启用 `sys-sirene`）。
4. 从 Homebrew Menu 启动 **Sirène**。若顶栏右上角显示 **`后台:开`**，说明后台听歌插件已成功连接！

#### 方案 B：仅装主程序 `.nro`（前台听歌 + 双语歌词）

1. 将 `Sirene-v1.3.0-Switch.nro` 重命名为 `Sirene.nro`，放入：
   ```text
   sdmc:/switch/Sirene/Sirene.nro
   ```
   （也可直接放在 `sdmc:/switch/Sirene.nro`）
2. 无需重启，直接在 Homebrew Menu 中启动即可使用（同样支持本地/内嵌/在线双语歌词，仅不支持切出程序后的后台播放）。

---

### 3. 放入音乐文件

将你个人合法持有的音频文件拷贝到 SD 卡音乐目录（**最推荐 `sdmc:/music/`**）：

```text
sdmc:/music/
├── 周杰伦 - 晴天.flac
├── 周杰伦 - 晴天.lrc              # 可选：同名外挂歌词（无外挂时也会自动读内嵌或联网匹配）
└── OST/
    └── 01. River Flows in You.mp3
```

- **支持格式**：`.flac`（含 24-bit）、`.mp3`、`.wav`、`.ogg`、`.aiff` / `.aifc`。
- **自动扫描目录**：主程序和后台插件都会自动识别 `sdmc:/music`、`sdmc:/Music`、`sdmc:/音乐`、`sdmc:/歌曲`、`sdmc:/FLAC`、`sdmc:/MP3`、`sdmc:/CloudMusic`、`sdmc:/QQMusic`、`sdmc:/Songs`、`sdmc:/Audio`、`sdmc:/switch/Sirene` 等 17 个常见目录；主程序还会兜底递归扫描 SD 卡非系统目录（上限 8192 首）。
- **数据存储位置**：设置项、红心收藏与在线歌词缓存均保存在 `sdmc:/Sirene/`（`settings.cfg`、`favorites.cfg`、`lyrics_cache/`）。

---

## 歌词显示与在线匹配

`Sirène.nro` 在播放任意曲目时，按以下**四级优先级**自动加载歌词，并支持**中英/中日双语合并两行同步高亮**：

1. **本地外挂歌词（最高优先级）**
   - 自动检索歌曲同目录、子目录 `lyrics/`、`Lyrics/`、`lrc/`、上级 `lyrics/`，以及 `sdmc:/music/lyrics`、`sdmc:/lyrics`、`sdmc:/switch/Sirene/lyrics`、`sdmc:/Sirene/lyrics` 等目录。
   - 支持同名 `.lrc`、去掉曲目序号前缀、`"歌手 - 歌名"` / `"歌名 - 歌手"` 自动拆词匹配、模糊标题匹配，以及同目录带时间轴的 `.txt` 文件。
2. **音频内嵌歌词**
   - 自动解析 **MP3（ID3v2 `USLT` / `SYLT` / `TXXX` / `COMM`，兼容 UTF-16 与非标准头）**、**FLAC / OGG Vorbis 注释**、**WAV RIFF ID3**、**M4A `©lyr`** 及 **APEv2** 标签；自动识别 UTF-8 / UTF-16LE / UTF-16BE / GBK 编码，不乱码。
3. **SD 卡在线歌词离线缓存**
   - 此前联网匹配成功的歌词会自动保存在 `sdmc:/Sirene/lyrics_cache/`，**之后断网/飞行模式也能秒开歌词**。
4. **掌机原生 HTTPS 在线自动匹配（LRCLIB）**
   - 当本地无外挂且无内嵌歌词时，若掌机已连网，`Sirène.nro` 会自动在后台线程通过系统原生 `libnx` SSL（`socket` + `ssl`）访问公开歌词库 `lrclib.net`，优先获取带时间轴的滚动歌词并自动写入 SD 缓存。
   - 匹配过程中界面会提示 `正在联网匹配歌词 (LRCLIB)…`；离线或开启飞行模式时会静默跳过，完全不卡顿播放。

> 💡 **提高在线歌词命中率小技巧**：尽量让音频带有规范的标题/歌手标签，或将文件命名为 `歌手 - 歌名.flac`（如 `YOASOBI - 夜に駆ける.flac`），Sirène 会自动拆分歌手与歌名并剥离 `(Live)` / `[FLAC]` 等后缀重试匹配。

---

## 后台听歌与游戏内浮层

### 为什么需要安装 `sys-sirene`？
掌机系统默认会在按下 `HOME` 键或启动游戏时挂起独立 `.nro` 前台程序。安装完整包中的超轻量后台服务 **`sys-sirene`（TID `4200000000051234`）** 后，音频解码与输出由仅占 **320 KiB 静态堆（总内存 < 0.7 MiB，适配 HOS 19/20/21+ 紧凑系统内存池）** 的后台模块接管，**暂停或停止时会完全释放 `audout` 音频通道，与游戏音频零冲突**，且支持休眠唤醒、插拔底座自动恢复。

### 三种切入后台听歌的方式

1. **直接按 `HOME` 键或 `+` 退出（最顺滑 · 默认开启）**
   - 只要顶栏显示 **`后台:开`**，正在听歌时直接按 **`HOME` 键返回桌面或打开任意游戏**（或按 `+` 退出播放器），`Sirène.nro` 会自动通过 `appletHook` 把当前播放列表（最多 512 首）、曲目、精确到秒的播放进度、音量和循环模式移交 `sys-sirene`，音乐无缝延续！
2. **顶栏触控「`后台:开` / `后台听歌`」面板一键切后台**
   - 点击列表页或播放页顶栏的 **`后台:开`** 胶囊按钮，打开 **后台听歌与游戏内播放** 面板：
     - 按 **`A`** 或点击按钮：**立刻切入后台继续听**并退出前台界面；
     - 按 **`Y`** 或点击开关：随时开启/关闭 **「HOME / + 自动后台接力」**；
     - 若尚未部署插件，面板内也会直接显示 4 步安装提示并支持按 **`A` 重新检测**。
3. **列表页按 `B` 打开退出菜单**
   - 选择 **`后台继续听 [A]`** 即可切入后台并退回菜单。

> 🔄 **返回前台自动接管**：之后随时重新打开 `Sirène.nro`（或从后台切回应用），播放器会自动停止后台输出、同步你在游戏内浮层切过的歌曲/进度/音量/循环模式，并立即切回前台继续显示高清封面与滚动双语歌词！

### 游戏内控制（Tesla / Ultrahand 浮层）

前提：存储卡已安装 `ovlloader` + `Tesla Menu` 或 `Ultrahand`（主流整合包通常已自带）。

1. 在桌面或游戏中按快捷键 **`L + ↓ + 右摇杆按下`** 呼出浮层菜单，选择 **`Sirène`**。
2. 浮层内可实时查看当前歌名、播放状态、时间与进度条，并支持：
   - **`Play / Pause`**：播放 / 暂停（若当前后台队列为空，会自动扫描 SD 卡曲库开播）
   - **`Seek (L -10s / R +10s)`**：按 `L`/`←` 快退 10 秒，按 `R`/`→`/`A` 快进 10 秒
   - **`Next Track` / `Previous Track`**：下一曲 / 上一曲
   - **`Volume`**：在浮层任意界面直接按 **`ZL` / `ZR`** 减/加 5% 音量（或在音量行用 `L`/`R`/`←`/`→`/`A` 调节）
   - **`Loop Mode`**：切换 列表循环（`Loop All`）/ 单曲循环（`Loop One`）/ 随机播放（`Shuffle`）
   - **`Track List`**：直接浏览并点选后台播放队列中的歌曲（最多显示 120 首）
   - **`Scan sdmc:/music`**：无需打开主程序即可直接扫描 17 个音乐目录建立后台歌单
   - **`Stop Background Audio`**：彻底停止后台音乐并释放系统音频通道

---

## 按键与触控速查

| 操作方式 | 曲库列表页 | 沉浸播放 / 双语歌词页 |
| :--- | :--- | :--- |
| **触控转盘滑动** | 顺滑滚动歌曲列表 | 精细调节音量 |
| **十字键 `↑`/`↓` / 左摇杆上下** | 上下选择曲目 | 十字键 `↑`/`↓` 调节音量（±5%） |
| **右摇杆 `↑`/`↓`** | 随时调节音量（±5%） | 随时调节音量（±5%） |
| **左摇杆 `←`/`→`（或右摇杆 `→`）** | — | 快退 -10 秒 / 快进 +10 秒 |
| **`A` / 转盘中心** | 原地播放/暂停选中曲目（空库时重新扫描） | 播放 / 暂停 |
| **`L` / `R` 或 `←` / `→`** | 上一曲 / 下一曲 | 上一曲 / 下一曲 |
| **`X` / 顶栏歌词按钮 / 底部迷你条** | 进入沉浸播放与全屏双语歌词页 | 返回曲库列表 |
| **`Y` / 竖屏按钮** | 切换横屏（1280×720）/ 竖屏（720×1280） | 切换横屏 / 竖屏 |
| **`ZL`** | 收藏 / 取消收藏选中曲目（♥） | 收藏 / 取消收藏当前曲目（♥） |
| **`ZR` / 主题按钮** | 循环切换 冰霜白 / 钛空黑 / 青瓷绿 | 循环切换主题 |
| **`-` / 搜索按钮** | 呼出系统软键盘搜索曲库 | 呼出系统软键盘搜索曲库 |
| **顶栏「`后台:开` / `后台听歌`」** | 打开后台听歌控制与安装向导面板 | 打开后台听歌控制与安装向导面板 |
| **触控「`自检`」按钮** | 查看音频、曲库、歌词来源与 `sys-sirene` 状态 | — |
| **`B`** | 打开退出弹窗（含「后台继续听 `[A]`」） | 返回曲库列表 |
| **`+` / `HOME`** | 退出或切桌面（`后台:开` 且播放中时**自动移交后台继续听**） | 同左 |

---

## 常见问题 FAQ

<details>
<summary><b>1. 为什么我按 HOME 回桌面或进游戏后音乐就停了？</b></summary>

- 请确认你下载的是完整包 **`Sirene-v1.3.0-Homebrew-Full.zip`**（仅安装 `.nro` 无法后台播放），并已把 `atmosphere/` 和 `switch/` 解压合并到 SD 卡根目录。
- 解压后**必须重启主机**让 `sys-sirene` 模块加载生效。
- 打开 `Sirène.nro` 看顶栏是否显示 **`后台:开`**；如果显示 `后台听歌`（未连接），点开它或点 `自检` 查看状态，并确认 SD 卡存在 `atmosphere/contents/4200000000051234/exefs.nsp` 与 `flags/boot2.flag`。
- 若你使用 Toolbox / Ultrahand 关闭过后台模块，请在其中重新启用 `sys-sirene`。

</details>

<details>
<summary><b>2. 为什么某些歌曲还是不显示歌词？</b></summary>

- 先点击列表页底部 **`自检`** 查看当前歌曲的「歌词来源」状态：
  - 若处于**离线/飞行模式**，或路由器/90DNS/Hosts 屏蔽了 `lrclib.net`，在线匹配无法连接，此时请为歌曲放置同名 `.lrc`（或带时间戳 `.txt`）到歌曲同目录或 `sdmc:/music/lyrics/`。
  - 若文件名是乱码或纯数字（如 `01.flac`）且音频内没有写标题/歌手元数据，在线匹配难以命中；建议改名为 `歌手 - 歌名.flac` 或补充标签。
  - 首次在线匹配需要 1~3 秒，匹配成功后会自动缓存到 `sdmc:/Sirene/lyrics_cache/`，下次离线也可秒显示。

</details>

<details>
<summary><b>3. 游戏中怎么调出控制菜单？打开后提示 <code>sys-sirene is not running</code> 怎么办？</b></summary>

- 游戏内浮层依赖 `ovlloader` + `Tesla Menu`（或 `Ultrahand`），默认呼出快捷键为 **`L + ↓ + 右摇杆按下`**。
- 若进入 `Sirène` 浮层提示 `sys-sirene is not running`，说明后台音频模块尚未运行：请检查 `atmosphere/contents/4200000000051234/exefs.nsp` 与 `flags/boot2.flag` 是否放对位置并**重启主机**，或在 Toolbox / Ultrahand 的后台服务列表手动开启 `sys-sirene`。

</details>

<details>
<summary><b>4. 如何临时关闭后台自启，或彻底卸载 Sirène？</b></summary>

- **临时开关**：在 Hekate Toolbox / Ultrahand 中直接关闭 `sys-sirene`，或在 `Sirène.nro` 顶栏打开「后台:开」面板按 `Y` 关闭「HOME / + 自动后台接力」。
- **取消开机自启**：删除 `sdmc:/atmosphere/contents/4200000000051234/flags/boot2.flag`。
- **彻底卸载**：删除以下三处路径即可（不会影响你的音乐文件）：
  - `sdmc:/atmosphere/contents/4200000000051234/`
  - `sdmc:/switch/Sirene/` 与 `sdmc:/switch/.overlays/SireneOverlay.ovl`
  - `sdmc:/Sirene/`（配置、收藏与歌词缓存，可选删除）

</details>

> 更多排障细节与进阶说明请查看 [**完整使用与排障手册（docs/USAGE_GUIDE.md）**](docs/USAGE_GUIDE.md)。

---

## 从源码构建（`.nro` + `sys-sirene` + `.ovl`）

依赖纯开源的 [devkitPro `devkitA64`](https://devkitpro.org/) + `libnx` 工具链：

```bash
# 确保已配置 DEVKITPRO 环境变量（或使用 devkitpro/devkita64 容器镜像）
export DEVKITPRO=/opt/devkitpro
export PATH="$DEVKITPRO/tools/bin:$DEVKITPRO/devkitA64/bin:$PATH"

# 1. 主播放器 (.nro)
make clean && make -j$(nproc)

# 2. 后台音频模块 (sys-sirene -> sysmodule/sys-sirene.nsp)
make -C sysmodule clean && make -C sysmodule -j$(nproc)

# 3. 游戏内浮层 (需先将 libtesla 放入 overlay/libs/libtesla)
make -C overlay clean && make -C overlay -j$(nproc)
```

---

## 桌面端伴生版本

除主线 `.nro` 掌机播放器外，本仓库也包含一套基于同一音频与软渲染核心的 **C++17 跨平台桌面伴生版本**（Windows x64 / Linux x86_64 / macOS arm64），方便在电脑端调试 UI、测试解码或日常听歌。

<details>
<summary>展开查看桌面端特性、截图与构建方式</summary>

### 桌面端亮点（v1.3.0）
- **多平台原生物理像素渲染**：Windows（Win32 GDI DPI V2 + WinMM + Media Foundation + 任务栏悬停缩略图播控）、Linux（SDL2 HiDPI + FFmpeg）、macOS（Apple Silicon Retina `Sirène.app` + AudioToolbox）。
- **扩展格式与动效**：支持 MP3 / FLAC / WAV / OGG / AIFF / M4A / AAC / MP4 / ALAC / OPUS / WMA / CAF，内置多层流体封面背景、阻尼弹簧逐句歌词、4 柱频谱均衡与沙盒 Lua 5.4 插件 SDK（见 [docs/PLUGIN_SDK.md](docs/PLUGIN_SDK.md)）。

| 桌面深色曲库 | 桌面浅色列表 |
| :---: | :---: |
| ![桌面深色曲库](previews/desktop_land.png) | ![桌面浅色列表](previews/desktop_day.png) |

| 设置页 | 沉浸歌词页 |
| :---: | :---: |
| ![桌面设置页](previews/desktop_set.png) | ![桌面沉浸歌词](previews/desktop_full.png) |

### 桌面端源码构建
```bash
# Windows (MinGW-w64 g++ C++17)
mingw32-make -f Makefile.desktop

# Linux (g++ C++17 + libsdl2-dev + pkg-config)
make -f Makefile.desktop

# macOS (clang++ C++17 + Homebrew sdl2 + pkg-config)
make -f Makefile.desktop macos-app
```

</details>

---

## 开源许可与致谢

- 本项目源码：[MIT License](LICENSE)（请同时阅读 [DISCLAIMER.md](DISCLAIMER.md)）
- 音频解码与图像处理单头文件库：`dr_mp3` / `dr_flac` / `dr_wav` / `stb_vorbis` / `stb_image`（Public Domain / MIT）
- 开源掌机工具链：`devkitPro` / `devkitA64` / `libnx` / `libtesla`
- 在线歌词接口：[LRCLIB](https://lrclib.net/)（公开免费开放歌词库）
- 内嵌字体：[Noto Sans SC](https://fonts.google.com/noto)（SIL Open Font License）
