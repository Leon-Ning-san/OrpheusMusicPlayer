<div align="center">
  <img src="icon.jpg" width="120" alt="Orpheus Icon" />

  <h1>Orpheus</h1>

  <p>
    <strong><a href="README.md">English</a> | <a href="README.zh-CN.md">简体中文</a></strong>
  </p>

  <p>
    <strong>Clean-Room Open-Source Handheld Click Wheel Music Player with Fixed TriPlayer Background Audio (<code>v1.3.0</code>)</strong>
  </p>

  <p>
    <em>Tactile Click Wheel × Material You Themes × Six-Axis Auto Rotation × Straight Progress Bar × Native HTTPS Bilingual Lyrics × Fixed TriPlayer Background Playback</em>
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
    <a href="#previews">Previews</a> ·
    <a href="#key-features">Key Features</a> ·
    <a href="#triplayer-bug-fixes-included">TriPlayer Fixes</a> ·
    <a href="#installation">Installation</a> ·
    <a href="#lyrics-and-online-matching">Lyrics</a> ·
    <a href="#background-playback-and-overlay">Background &amp; Overlay</a> ·
    <a href="#controls">Controls</a> ·
    <a href="docs/USAGE_GUIDE.md">Full Manual</a>
  </p>
</div>

---

> [!NOTE]
> **Independent Clean-Room Notice** ([DISCLAIMER.md](DISCLAIMER.md) · [triplayer/LICENSE](triplayer/LICENSE))
> - **Orpheus** is an independent open-source project written with `devkitA64`, `libnx`, `dr_libs`, `stb`, `SQLite`, and `libtesla`, integrating a bugfixed fork of MIT-licensed **TriPlayer** (`sys-triplayer` + `ovl-TriPlayer.ovl`) for background audio playback.
> - Contains **no proprietary vendor SDKs, firmware modifications, keys, or copyrighted media files**.

---

## Previews

### Portrait Handheld Mode (`720×1280` · Auto Six-Axis Rotation or `Y` Toggle)

| Frost Silver · Portrait Library &amp; Wheel | Frost Silver · Immersive Lyrics View |
| :---: | :---: |
| <img src="previews/list_port.png" width="320" alt="Portrait Library" /> | <img src="previews/player_port.png" width="320" alt="Portrait Player" /> |

### Landscape Dual-Pane Mode (`1280×720` · Three Hand-Tuned Themes)

| Titanium Dark · Now Playing &amp; Lyrics | Dynamic Sage · Library &amp; Click Wheel |
| :---: | :---: |
| ![Landscape Titanium Dark](previews/player_land.png) | ![Landscape Dynamic Sage](previews/list_sage.png) |

| Frost Silver · Default Landscape Library |
| :---: |
| ![Landscape Frost Silver](previews/list_land.png) |

---

## Key Features

- **Classic Click Wheel × Material You Design**
  - Smooth circular touch wheel for scrolling tracks or adjusting volume alongside full physical controller support.
  - Clean **straight linear progress bar** across all player views with fade transitions.
- **Direct `libnx` `audout` Foreground Thread (`v1.3.0`)**
  - Replaced SDL2 audio with a dedicated high-priority (`0x2B`) `libnx` `audout` output thread (`4 × 4096` page-aligned buffers), eliminating audio distortion during UI/cover rendering and releasing `audout` immediately on `+` exit or pause.
- **Native Seamless Handoff to Fixed `sys-triplayer` (`"tri"` IPC)**
  - Press `HOME`, `+`, or tap the top-right Background panel in `Orpheus.nro` to hand off your track queue, exact position, volume, and loop mode to **`sys-triplayer`** (`TID 4200000000000FFF`).
  - Control background music in games via **`ovl-TriPlayer.ovl`**, and reopen `Orpheus.nro` to resume in the foreground with synced bilingual lyrics.
- **Lossless Decoding &amp; Multi-Source Bilingual Lyrics**
  - Supports **FLAC (up to 24-bit), WAV, AIFF / AIFC, MP3, and OGG (Vorbis)** in both foreground `Orpheus.nro` and fixed `sys-triplayer`.
  - Loads `.lrc` / `.txt`, embedded tags (`ID3v2`, FLAC/OGG, WAV, M4A, APEv2), offline SD cache (`sdmc:/Orpheus/lyrics_cache/`), and native HTTPS lookup (`lrclib.net`).

---

## TriPlayer Bug Fixes Included

Instead of shipping a separate custom background module, `v1.3.0` integrates **TriPlayer** (`sys-triplayer` + `ovl-TriPlayer.ovl`) directly with its major upstream issues fixed:

- **Fixed Game Audio Crashes &amp; High RAM Usage (`#70`, `#31`, `#39`, `#80`)**: Replaced TriPlayer's permanently-held `audren` driver with on-demand `libnx` `audout` (`4 × 4096` buffers, closed immediately on pause/stop/sleep) and reduced static heap from `2 MiB` to `512 KiB` (`0x80000`).
- **Fixed Modern HOS / `npdmtool` Build &amp; Boot Issues (`#81`, `#69`)**: Updated `sys-triplayer.json` to `program_id`, 39-bit `address_space_type: 3`, and `force_debug: false`; replaced `minIni` and `mpg123`/`freetype`/`libpng` external portlib requirements with clean-room self-contained decoders + `stb_image`.
- **Fixed `R` Button Breaking in Games (`#77`)**: Removed sysmodule `padConfigureInput` hijack from `NX::Hid` and disabled intrusive combo polling by default.
- **Fixed Overlay Crashes, Empty Queue &amp; Seeking (`#71`, `#79`, `#48`, `#50`)**: Rebuilt `ovl-TriPlayer.ovl` with modern `masagrator/libtesla`, removed the hard failure when `/switch/TriPlayer/data.sqlite3` is absent, added automatic `sdmc:/music` scanning when opened empty, fixed `0/0` progress-bar NaN, added `L`/`R` ±10s seek + `ZL`/`ZR` volume, and fixed IPC shutdown hang on `Quit`.

---

## Installation

> For detailed instructions, read [**docs/USAGE_GUIDE.md**](docs/USAGE_GUIDE.md).

### 1. Download Release (`v1.3.0`)

From [**GitHub Releases (v1.3.0)**](https://github.com/Leon-Ning-san/OrpheusMusicPlayer/releases/latest):

| File | Contents | Purpose |
| :--- | :--- | :--- |
| **`Orpheus-v1.3.0-Switch.nro`** | Main player app (`Orpheus.nro`) | Foreground Click Wheel player + lyrics + TriPlayer IPC handoff |
| **`TriPlayer-Fixed-v1.3.0-Switch.zip`** | Fixed `sys-triplayer` (`4200000000000FFF/exefs.nsp`) + `ovl-TriPlayer.ovl` | Required only if you want background audio on HOME screen and in games |

### 2. Deploy to SD Card

1. Rename `Orpheus-v1.3.0-Switch.nro` to `Orpheus.nro` and copy it to:
   ```text
   sdmc:/switch/Orpheus/Orpheus.nro
   ```
2. *(For background playback)* Extract **`TriPlayer-Fixed-v1.3.0-Switch.zip`** to the **root of your SD card**:
   ```text
   sdmc:/
   ├── atmosphere/contents/4200000000000FFF/
   │   ├── exefs.nsp
   │   ├── toolbox.json
   │   └── flags/boot2.flag
   └── switch/.overlays/
       └── ovl-TriPlayer.ovl
   ```
3. **Perform a full Reboot** into Atmosphère so `sys-triplayer` loads cleanly.
4. Put audio files in `sdmc:/music/` and launch **Orpheus** from Homebrew Menu.

---

## Lyrics and Online Matching

Priority order:
1. Local `.lrc` / timestamped `.txt` (track folder, `lyrics/`, `sdmc:/music/lyrics/`, `sdmc:/Orpheus/lyrics/`, etc.).
2. Embedded tags (`ID3v2`, FLAC/OGG Vorbis, WAV, M4A, APEv2).
3. Offline cache at `sdmc:/Orpheus/lyrics_cache/`.
4. Background native HTTPS query to `lrclib.net`.

---

## Background Playback and Overlay

- **In `Orpheus.nro`**: Tap **`后台:开`** / **`后台听歌`** (top-right):
  - `A`: Hand off current queue &amp; timestamp to `sys-triplayer` immediately and exit.
  - `Y`: Toggle automatic handoff on `HOME` / `+`.
  - `X`: Stop `sys-triplayer` background playback.
- **In-Game Overlay (`ovl-TriPlayer.ovl`)**: Press `L + Down + R3` → **TriPlayer**:
  - Play/Pause, Previous/Next, `L`/`R` (±10s seek), `ZL`/`ZR` (volume ±5%), Repeat, Shuffle, and `Stop Sysmodule`.

---

## Controls

| Input | Library View | Now Playing / Lyrics View |
| :--- | :--- | :--- |
| **`↑` / `↓` / Left Stick** | Scroll tracks | D-Pad Volume ±5% |
| **Right Stick `↑` / `↓`** | Volume ±5% | Volume ±5% |
| **Left Stick `←` / `→`** | — | Seek -10s / +10s |
| **`A`** | Play / Pause | Play / Pause |
| **`L` / `R` or `←` / `→`** | Prev / Next | Prev / Next |
| **`X`** | Open Now Playing / Lyrics | Back to Library |
| **`Y`** | Toggle Portrait / Landscape | Toggle Portrait / Landscape |
| **`ZL` / `ZR`** | Favorite / Cycle Theme | Favorite / Cycle Theme |
| **`-`** | Search Library | Search Library |
| **`+` / `HOME`** | Exit / Auto Handoff to `sys-triplayer` | Exit / Auto Handoff |

---

## Building from Source

```bash
export DEVKITPRO=/opt/devkitpro
export PATH="$DEVKITPRO/tools/bin:$DEVKITPRO/devkitA64/bin:$PATH"

# 1. Orpheus player
make clean && make -j$(nproc)

# 2. Fixed TriPlayer Sysmodule & Overlay (requires libtesla at triplayer/Overlay/libs/libTesla)
make -C triplayer/Common/libs/SQLite -j$(nproc)
make -C triplayer/Sysmodule clean && make -C triplayer/Sysmodule -j$(nproc)
make -C triplayer/Overlay clean && make -C triplayer/Overlay -j$(nproc)
```
