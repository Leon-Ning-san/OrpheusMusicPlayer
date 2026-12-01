# Orpheus 接入修复版 TriPlayer 详细使用与排障手册（`v1.3.0`）

**[English](USAGE_GUIDE.md) | [简体中文](USAGE_GUIDE.zh-CN.md)**

---

## 1. 组件构成

`v1.3.0` 将 **Orpheus**（`Orpheus.nro`）直接接入修复过 Bug 的 **TriPlayer**（`sys-triplayer` + `ovl-TriPlayer.ovl`，IPC 服务 `"tri"`，TID `4200000000000FFF`）：

| 组件 | 存储卡路径 | 作用说明 |
| :--- | :--- | :--- |
| **`Orpheus.nro`** | `sdmc:/switch/Orpheus/Orpheus.nro` | 主播放器：Click Wheel 转盘、直线进度条、专辑封面、双语歌词、原生 HTTPS 在线搜词与原生 `audout` 独立音频线程 |
| **`sys-triplayer`** | `sdmc:/atmosphere/contents/4200000000000FFF/exefs.nsp` | 修复版 TriPlayer 后台模块（按需申请 `audout`、512 KiB 静态堆、`pscm` 休眠保护、`gpio` 耳机拔出暂停、支持路径队列与旧版数据库双模式） |
| **`ovl-TriPlayer.ovl`** | `sdmc:/switch/.overlays/ovl-TriPlayer.ovl` | 修复版 TriPlayer Tesla 浮层（基于 `WerWolv/libTesla`，无需 `data.sqlite3` 即可工作、空队列自动扫描 `sdmc:/music`、`L`/`R` 快进退 ±10s、`ZL`/`ZR` 调音） |

---

## 2. 清理旧插件与安装步骤

1. 通过读卡器或 Hekate UMS 连接 SD 卡，先清理以下旧文件防止冲突：
   - `sdmc:/atmosphere/contents/4200000000051234/`（之前装过的旧 `sys-sirene` / `sys-orpheus`）
   - `sdmc:/atmosphere/contents/4200000000000FFF/`（之前装过的未修复版 TriPlayer）
   - `sdmc:/switch/.overlays/` 下旧的 `SireneOverlay.ovl` / `OrpheusOverlay.ovl` / 旧 `ovl-TriPlayer.ovl`
2. 将 `Orpheus-v1.3.0-Switch.nro` 重命名为 `Orpheus.nro` 放到 `sdmc:/switch/Orpheus/Orpheus.nro`。
3. 将 **`TriPlayer-Fixed-v1.3.0-Switch.zip`** 解压合并到 **SD 卡根目录**。
4. **完整重启 Switch 进入 Atmosphère**。

---

## 3. 支持格式与扫描目录

- **支持格式**：`FLAC`（含 24-bit）、`WAV`、`AIFF` / `AIFC`、`MP3`、`OGG (Vorbis)`
- **推荐目录**：`sdmc:/music/`（`Orpheus.nro` 最多扫描 8192 首，`sys-triplayer` 后台队列最多 512 首）。

---

## 4. 前后台接力流程

1. 在 `Orpheus.nro` 选歌播放。
2. 按 `HOME` / `+`，或点右上角 **`后台:开`** → **`立刻切入后台继续听 [A]`**：
   - `Orpheus.nro` 先释放前台 `audout`，再将歌单、精准秒数进度、音量和循环/随机模式同步移交给 `sys-triplayer` 后台播放。
3. 在游戏或桌面按 `L + ↓ + 右摇杆按下` 打开 Tesla → **`TriPlayer`**，即可暂停、切歌、按 `L`/`R` 快进退 10 秒或按 `ZL`/`ZR` 调音量。
4. 随时重新进入 `Orpheus.nro`，可自动从后台接管回来恢复双语歌词显示。
