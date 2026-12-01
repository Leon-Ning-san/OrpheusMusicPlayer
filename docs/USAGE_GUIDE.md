# Orpheus Homebrew Usage & Troubleshooting Guide (`v1.3.0`)

**[English](USAGE_GUIDE.md) | [简体中文](USAGE_GUIDE.zh-CN.md)**

> [!NOTE]
> This manual applies strictly to the open-source homebrew release **Orpheus (`v1.3.0`)** built with `devkitA64` and `libnx`. See [DISCLAIMER.md](../DISCLAIMER.md) for legal and research scope.

---

## Table of Contents

1. [Components & Architecture](#1-components--architecture)
2. [Installation & Upgrading](#2-installation--upgrading)
3. [Audio Formats & Scan Directories](#3-audio-formats--scan-directories)
4. [Lyrics & Native Online Matching](#4-lyrics--native-online-matching)
5. [Background Playback & In-Game Overlay](#5-background-playback--in-game-overlay)
6. [Controls, Touch Wheel & Portrait Mode](#6-controls-touch-wheel--portrait-mode)
7. [Built-In Diagnostics Panel](#7-built-in-diagnostics-panel)
8. [FAQ & Troubleshooting](#8-faq--troubleshooting)

---

## 1. Components & Architecture

The full **Orpheus** bundle (`Orpheus-v1.3.0-Homebrew-Full.zip`) consists of three cooperating open-source components:

| Component | SD Card Path | Role | Required? |
| :--- | :--- | :--- | :--- |
| **`Orpheus.nro`** | `sdmc:/switch/Orpheus/Orpheus.nro` | Main player: Click Wheel UI, straight linear progress bar, album art, bilingual lyrics, native HTTPS lyric lookup, favorites, OS keyboard search, and dedicated high-priority `libnx` `audout` output thread | **Yes** |
| **`sys-orpheus`** | `sdmc:/atmosphere/contents/4200000000051234/exefs.nsp` | Ultra-light background audio sysmodule (`256 KiB` static heap, `~0.70 MiB` static footprint, `FsPriority_Realtime` disk streaming, `pscm` sleep handler, `gpio` headphone-unplug pause, `4 × 4096` `audout` buffers) | Required for background audio |
| **`OrpheusOverlay.ovl`** | `sdmc:/switch/.overlays/OrpheusOverlay.ovl` | Tesla / Ultrahand in-game overlay for pause/play, skip, seek ±10s, volume, loop modes, queue selection, and auto-scan when queue is empty | Recommended with `sys-orpheus` |

---

## 2. Installation & Upgrading

### 2.1 Full Installation (Recommended)

1. Download **`Orpheus-v1.3.0-Homebrew-Full.zip`** from [**GitHub Releases**](https://github.com/Leon-Ning-san/SirenMusicPlayer/releases/latest).
2. Connect your SD card via reader or Hekate UMS (`Tools → USB Tools → SD Card`).
3. Extract and merge `atmosphere/` and `switch/` into your SD card root.
4. Confirm these files are present:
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
5. Perform a **full console reboot** into Atmosphère.

### 2.2 Standalone `.nro` Only

1. Download **`Orpheus-v1.3.0-Switch.nro`**, rename it to `Orpheus.nro`, and place it at `sdmc:/switch/Orpheus/Orpheus.nro`.
2. Launch directly from Homebrew Menu (no reboot required).

### 2.3 Upgrading or Removing Older Plugins

1. Before upgrading from an older version or another background audio plugin, delete `sdmc:/atmosphere/contents/4200000000051234/` and any previous overlay `.ovl` under `sdmc:/switch/.overlays/`.
2. Copy the new `Orpheus-v1.3.0-Homebrew-Full.zip` files to the SD root and perform a **full reboot** (do not just use Sleep).
3. Settings (`settings.cfg`), favorites (`favorites.cfg`), and online lyric cache (`lyrics_cache/`) are stored under `sdmc:/Orpheus/` (with automatic read fallback from legacy `sdmc:/Sirene/`).

---

## 3. Audio Formats & Scan Directories

### 3.1 Supported Formats

- **Lossless**: `FLAC` (16-bit / 24-bit), `WAV`, `AIFF` / `AIFC`
- **Lossy**: `MP3`, `OGG (Vorbis)`

### 3.2 Automatic Scan Directories

Place your music under **`sdmc:/music/`** (nested folders supported).

- **`sys-orpheus` scans 18 directories** (recursive up to depth 4, up to **512** tracks in background queue):
  - `sdmc:/music`, `sdmc:/Music`, `sdmc:/MUSIC`, `sdmc:/Musics`
  - `sdmc:/Songs`, `sdmc:/Audio`, `sdmc:/Playlist`, `sdmc:/Downloads`
  - `sdmc:/MP3`, `sdmc:/FLAC`
  - `sdmc:/音乐`, `sdmc:/歌曲`, `sdmc:/CloudMusic`, `sdmc:/QQMusic`
  - `sdmc:/switch/music`, `sdmc:/switch/Orpheus`, `sdmc:/switch/Sirene`, `sdmc:/switch/Siren`
- **`Orpheus.nro`** prioritizes those roots and falls back to scanning non-system SD directories (up to **8192** tracks).

---

## 4. Lyrics & Native Online Matching

Priority order when loading a track:
1. Local sidecar `.lrc` / timestamped `.txt` (same directory, `lyrics/`, `Lyrics/`, `lrc/`, parent `lyrics/`, `sdmc:/music/lyrics/`, `sdmc:/lyrics/`, `sdmc:/Orpheus/lyrics/`, etc.).
2. Embedded tags (`ID3v2 USLT/SYLT/TXXX`, FLAC/OGG Vorbis comments, WAV RIFF ID3, M4A `©lyr`, APEv2).
3. Local offline cache in `sdmc:/Orpheus/lyrics_cache/`.
4. Asynchronous native `libnx` HTTPS query (`socket` + `ssl`) to `https://lrclib.net` when online, automatically saved to `sdmc:/Orpheus/lyrics_cache/`.

Supports UTF-8, UTF-16LE/BE, GBK/GB18030 auto-detection and dual-line bilingual timestamps.

---

## 5. Background Playback & In-Game Overlay

### 5.1 Background Panel in `Orpheus.nro`

Tap the top-right **`后台:开`** / **`后台听歌`** pill:
- **`A`**: Hand off queue, current track, exact position, volume, and loop mode to `sys-orpheus` immediately and exit.
- **`Y`**: Toggle automatic handoff when pressing `HOME` or `+`.
- **`X`**: Stop `sys-orpheus` background audio playback immediately.

### 5.2 Overlay Menu (`OrpheusOverlay.ovl`)

Open Tesla (`L + Down + R3`) -> **Orpheus**:
- Automatically scans `sdmc:/music` if `queue_count == 0` when opened.
- Controls: `Play / Pause`, `Seek (L -10s / R +10s)`, `Next Track`, `Previous Track`, `Volume` (also `ZL` / `ZR` anywhere in overlay), `Loop Mode` (`Loop All` / `Loop One` / `Shuffle`), `Track List`, `Scan sdmc:/music`, and `Stop Background Audio`.

### 5.3 Hardware Power & Audio Compatibility

- **Zero Game Audio Conflict**: `sys-orpheus` uses only `audout` and stops/exits its `audout` session whenever paused, stopped, or idle.
- **Sleep Protection**: `sys-orpheus` registers with `pscm` (`PscPmModuleId_Audio` dependency) to pause and close `audout` cleanly before entering Sleep Mode and acknowledge the transition safely.
- **Headphone Unplug Auto-Pause**: `sys-orpheus` monitors GPIO pad `0x15`; unplugging 3.5mm wired headphones while playing pauses playback automatically.

---

## 6. Controls, Touch Wheel & Portrait Mode

| Input | Library View | Now Playing / Lyrics View |
| :--- | :--- | :--- |
| **`↑` / `↓` / Left Stick** | Move selection | D-Pad `↑` / `↓`: Volume ±5% |
| **Right Stick `↑` / `↓`** | Volume ±5% | Volume ±5% |
| **Left Stick `←` / `→`** | — | Seek -10s / +10s |
| **`A`** | Play / Pause | Play / Pause |
| **`L` / `R` or `←` / `→`** | Prev / Next | Prev / Next |
| **`X`** | Open Now Playing / Lyrics | Back to Library |
| **`Y`** | Toggle `720×1280` / `1280×720` | Toggle Portrait / Landscape |
| **`ZL` / `ZR`** | Favorite / Cycle Theme | Favorite / Cycle Theme |
| **`-`** | Search Library | Search Library |
| **`+` / `HOME`** | Exit / Auto Handoff | Exit / Auto Handoff |

---

## 7. Built-In Diagnostics Panel

Open **`自检`** in the bottom bar to inspect:
- Active audio driver (`libnx audout`), queued bytes, ring frames, decoded chunk count, sample rate, and channel count;
- `sys-orpheus` connection status;
- Active lyrics source or last online lookup status.

---

## 8. FAQ & Troubleshooting

- **Background stops on HOME**: Verify `Orpheus-v1.3.0-Homebrew-Full.zip` was extracted to SD root, `exefs.nsp` & `flags/boot2.flag` exist under `sdmc:/atmosphere/contents/4200000000051234/`, and you performed a **full reboot**.
- **Overlay shows `sys-orpheus is not running`**: Enable TID `4200000000051234` in Hekate Toolbox / Ultrahand and reboot.
- **Clear cached lyrics for a song**: Remove matching files under `sdmc:/Orpheus/lyrics_cache/` or place a local `.lrc` file next to the track.
