<div align="center">
  <img src="icon.jpg" width="120" alt="Orpheus Icon" />

  <h1>Orpheus</h1>

  <p>
    <strong>[English](README.md) | [简体中文](README.zh-CN.md)</strong>
  </p>

  <p>
    <strong>Clean-Room Open-Source Handheld Click Wheel Music Player & Background Audio Suite (<code>v1.3.0</code>)</strong>
  </p>

  <p>
    <em>Tactile Click Wheel × Material You Themes × Six-Axis Auto Rotation × Straight Progress Bar × Native HTTPS Bilingual Lyrics × Background Playback &amp; In-Game Overlay</em>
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
    <a href="#previews">Previews</a> ·
    <a href="#key-features">Key Features</a> ·
    <a href="#installation">Installation</a> ·
    <a href="#lyrics-and-online-matching">Lyrics</a> ·
    <a href="#background-playback-and-overlay">Background &amp; Overlay</a> ·
    <a href="#controls">Controls</a> ·
    <a href="#faq">FAQ</a> ·
    <a href="docs/USAGE_GUIDE.md">Full Manual</a>
  </p>
</div>

---

> [!NOTE]
> **Independent Clean-Room Notice** ([DISCLAIMER.md](DISCLAIMER.md))
> - **Orpheus** is an independent open-source study project written from scratch using `devkitA64`, `libnx`, `dr_libs`, `stb`, and `libtesla`. It contains **no proprietary vendor SDKs, keys, firmware modifications, or circumvention mechanisms**.
> - This project has **no affiliation, endorsement, or association** with any hardware or console vendor, and bundles **no copyrighted media files**.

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
  - Smooth circular touch wheel for gliding through tracks or adjusting volume, paired with full physical gamepad navigation.
  - Clean **straight linear progress bar** across the mini player, list bar, and immersive player view with fade transitions.
- **Direct `libnx` `audout` Dedicated Output Thread (`v1.3.0`)**
  - Replaced foreground SDL2 audio output with a dedicated high-priority (`0x2B`) `libnx` `audout` output thread using `4 × 4096` page-aligned ring buffers decoupled from CPU UI rendering.
  - Eliminates crackling/underruns during cover decoding, releases `audout` cleanly on pause/suspend/exit (`+`), and ensures instant exit without hanging.
- **Six-Axis Auto Rotation + Three Themes**
  - Automatic `720×1280` portrait / `1280×720` landscape switching via six-axis sensor (or manual toggle with `Y`).
  - Instant switching between **Frost Silver**, **Titanium Dark**, and **Dynamic Sage** (`ZR` or touch button).
- **Zero-Shader Pure C Software Rasterizer**
  - Renders directly into the linear `RGBA8888` framebuffer with antialiased rounded geometry, cached album thumbnails, and embedded CJK/Latin typography.
- **Lossless Local Playback &amp; Multi-Source Bilingual Lyrics**
  - Supports **FLAC (up to 24-bit), WAV, AIFF / AIFC, MP3, and OGG (Vorbis)** via open-source decoders (`dr_mp3`, `dr_flac`, `dr_wav`, `stb_vorbis`, pure-C AIFF).
  - Loads sidecar `.lrc` / timestamped `.txt`, embedded ID3v2 / FLAC / OGG / WAV / M4A / APEv2 tags, offline SD cache (`sdmc:/Orpheus/lyrics_cache/`), and native asynchronous HTTPS lyrics lookup via LRCLIB with UTF-8 / UTF-16 / GBK detection and dual-line bilingual display.
- **Ultra-Light Background Playback (`sys-orpheus`) &amp; Tesla Overlay (`OrpheusOverlay.ovl`)**
  - Compact `sys-orpheus` sysmodule (`256 KiB` static heap, `~0.70 MiB` static image + heap footprint, 64-bit 39-bit NPDM) built for modern Atmosphère (`HOS 19/20/21+`).
  - Uses a two-stage `svcWaitSynchronization` + `svcReplyAndReceive` CMIF IPC loop and `HOS 12+` `sm:tipc` service probe, dynamic `FsPriority_Realtime` disk priority during active playback, `pscm` sleep-state pause/ack protection, and `gpio` 3.5mm jack unplug auto-pause.
  - Releases `audout` completely whenever paused, stopped, or asleep so games keep full audio resources without conflict.
  - Press `HOME` or `+` in `Orpheus.nro` to hand off queue, exact timestamp, loop mode, and volume automatically; reopen `Orpheus.nro` to resume in foreground.
  - In `OrpheusOverlay.ovl`, opening with an empty background queue automatically scans your SD music directories for instant in-game playback.

---

## Installation

> For full directory lists, control charts, and troubleshooting, read the complete manual: [**docs/USAGE_GUIDE.md**](docs/USAGE_GUIDE.md).

### 1. Download Release (`v1.3.0`)

Download from [**GitHub Releases (v1.3.0)**](https://github.com/Leon-Ning-san/SirenMusicPlayer/releases/latest):

| Package | Contents | Use Case |
| :--- | :--- | :--- |
| **`Orpheus-v1.3.0-Homebrew-Full.zip`** (**Recommended**) | `Orpheus.nro` + `sys-orpheus` sysmodule + `OrpheusOverlay.ovl` | **Full experience**: foreground Click Wheel/lyrics + seamless background playback in games and on HOME screen |
| **`Orpheus-v1.3.0-Switch.nro`** | Standalone `Orpheus.nro` | **Foreground only**: play local lossless music with lyrics without installing any sysmodule (suspends on HOME) |

### 2. Deploy to SD Card

#### Option A: Full Suite (Background Playback + In-Game Overlay)

1. Extract **`Orpheus-v1.3.0-Homebrew-Full.zip`** directly to the **root of your SD card** (merge `atmosphere/` and `switch/` folders if prompted).
2. Verify the SD card layout:
   ```text
   sdmc:/
   ├── atmosphere/
   │   └── contents/
   │       └── 4200000000051234/
   │           ├── exefs.nsp          # sys-orpheus background audio module
   │           ├── toolbox.json       # Toolbox / Ultrahand toggle metadata
   │           └── flags/
   │               └── boot2.flag     # Auto-start at boot (delete to launch manually)
   └── switch/
       ├── Orpheus/
       │   └── Orpheus.nro            # Main player app
       └── .overlays/
           └── OrpheusOverlay.ovl     # Tesla / Ultrahand in-game overlay
   ```
3. **Reboot your console into Atmosphère** so `sys-orpheus` loads on boot (or toggle it in Hekate Toolbox / Ultrahand).
4. Place audio files in `sdmc:/music/` and launch **Orpheus** from Homebrew Menu.

#### Option B: Foreground `.nro` Only

1. Rename `Orpheus-v1.3.0-Switch.nro` to `Orpheus.nro` and place it at `sdmc:/switch/Orpheus/Orpheus.nro`.
2. Launch directly from Homebrew Menu (no reboot required).

---

## Lyrics and Online Matching

Orpheus searches lyrics in strict priority order:
1. Sidecar `.lrc` / timestamped `.txt` in the track folder, `lyrics/` / `Lyrics/` / `lrc/`, `sdmc:/music/lyrics/`, `sdmc:/lyrics/`, `sdmc:/Orpheus/lyrics/`, etc.
2. Embedded lyrics inside audio tags (`ID3v2 USLT/SYLT/TXXX`, FLAC/OGG Vorbis comments, RIFF WAV, M4A `©lyr`, APEv2).
3. Offline cache at `sdmc:/Orpheus/lyrics_cache/`.
4. Background native `libnx` HTTPS query to `lrclib.net` (when Wi-Fi is connected), automatically cached to SD for offline reuse.

---

## Background Playback and Overlay

- **In `Orpheus.nro`**: The top-right **`后台:开`** / **`后台听歌`** pill opens the Background Audio panel:
  - `A`: Hand off current track/queue to `sys-orpheus` immediately and exit to HOME.
  - `Y`: Toggle automatic `HOME` / `+` handoff.
  - `X`: Stop `sys-orpheus` background playback immediately.
- **In-Game Tesla Overlay (`OrpheusOverlay.ovl`)**: Press `L + D-Pad Down + R3` (default Tesla combo) -> select **Orpheus**:
  - Play/Pause, Seek (`L` -10s / `R` +10s), Next/Prev, Volume (`ZL`/`ZR` anywhere), Loop Mode (`Loop All` / `Loop One` / `Shuffle`), Queue Browser, Scan SD Music, and Stop Background Audio.

---

## Controls

| Input | Library View | Now Playing / Lyrics View |
| :--- | :--- | :--- |
| **`↑` / `↓` / Left Stick** | Scroll tracks | Volume ±5% (D-Pad) |
| **Right Stick `↑` / `↓`** | Volume ±5% | Volume ±5% |
| **Left Stick `←` / `→`** | — | Seek -10s / +10s |
| **`A`** | Play / Pause selected track | Play / Pause |
| **`L` / `R` or `←` / `→`** | Previous / Next track | Previous / Next track |
| **`X`** | Open Now Playing / Lyrics | Back to Library |
| **`Y`** | Toggle Portrait / Landscape | Toggle Portrait / Landscape |
| **`ZL` / `ZR`** | Favorite / Cycle Theme | Favorite / Cycle Theme |
| **`-`** | Search Library (OS Keyboard) | Search Library |
| **`+` / `HOME`** | Exit / Auto Handoff to `sys-orpheus` | Exit / Auto Handoff |

---

## Building from Source

Requires [devkitPro `devkitA64`](https://devkitpro.org/) + `libnx`:

```bash
export DEVKITPRO=/opt/devkitpro
export PATH="$DEVKITPRO/tools/bin:$DEVKITPRO/devkitA64/bin:$PATH"

# 1. Main Player (.nro)
make clean && make -j$(nproc)

# 2. Background Audio Sysmodule (sys-orpheus -> sysmodule/sys-orpheus.nsp)
make -C sysmodule clean && make -C sysmodule -j$(nproc)

# 3. Tesla Overlay (requires libtesla in overlay/libs/libtesla)
make -C overlay clean && make -C overlay -j$(nproc)
```

---

## FAQ

<details>
<summary><b>1. How do I cleanly uninstall an older plugin version before updating?</b></summary>

1. Connect your SD card via reader or Hekate UMS (`Tools → USB Tools → SD Card`).
2. Delete `sdmc:/atmosphere/contents/4200000000051234/` and any old overlay file in `sdmc:/switch/.overlays/` (`SireneOverlay.ovl` or `OrpheusOverlay.ovl`).
3. Extract `Orpheus-v1.3.0-Homebrew-Full.zip` to the SD root and **perform a full Reboot** (not Sleep) so memory reloads cleanly.

</details>

<details>
<summary><b>2. Why does background audio stop on HOME?</b></summary>

- Make sure you installed **`Orpheus-v1.3.0-Homebrew-Full.zip`** (not just the standalone `.nro`).
- Check that `sdmc:/atmosphere/contents/4200000000051234/exefs.nsp` and `flags/boot2.flag` exist, then **reboot**.
- Confirm the top-right status badge inside `Orpheus.nro` says **`后台:开`**.

</details>

<details>
<summary><b>3. What about sleep mode or unplugging wired headphones?</b></summary>

- `sys-orpheus` monitors `pscm` power-state requests and cleanly pauses & releases `audout` before entering sleep, preventing post-wake audio corruption.
- Removing 3.5mm headphones (`gpio` pad `0x15` `Low -> High` transition) automatically pauses background playback.

</details>
