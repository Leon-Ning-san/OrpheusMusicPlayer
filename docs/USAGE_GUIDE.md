# Orpheus Usage & TriPlayer Integration Guide (`v1.3.0`)

**[English](USAGE_GUIDE.md) | [简体中文](USAGE_GUIDE.zh-CN.md)**

---

## 1. Architecture Overview

`v1.3.0` connects **Orpheus** (`Orpheus.nro`) directly to our bugfixed build of **TriPlayer** (`sys-triplayer` + `ovl-TriPlayer.ovl`) via TriPlayer's `"tri"` IPC service (`TID 4200000000000FFF`):

| Component | SD Card Path | Role |
| :--- | :--- | :--- |
| **`Orpheus.nro`** | `sdmc:/switch/Orpheus/Orpheus.nro` | Foreground Click Wheel player, straight progress bar, cover art, bilingual lyrics, native HTTPS lyric matching, direct `libnx` `audout` engine |
| **`sys-triplayer`** | `sdmc:/atmosphere/contents/4200000000000FFF/exefs.nsp` | Bugfixed TriPlayer background sysmodule (`audout` on demand, `512 KiB` heap, `pscm` sleep handler, `gpio` headphone unplug pause, direct path queue + SQLite DB compatibility) |
| **`ovl-TriPlayer.ovl`** | `sdmc:/switch/.overlays/ovl-TriPlayer.ovl` | Bugfixed TriPlayer Tesla overlay (`masagrator/libtesla`, works without `data.sqlite3`, auto-scans `sdmc:/music`, `L`/`R` ±10s seek, `ZL`/`ZR` volume) |

---

## 2. Installing & Cleaning Older Plugins

1. Connect your SD card via reader or Hekate UMS (`Tools → USB Tools → SD Card`).
2. Delete any old background plugin folders before installing:
   - `sdmc:/atmosphere/contents/4200000000051234/` *(old `sys-sirene` / `sys-orpheus` if previously installed)*
   - `sdmc:/atmosphere/contents/4200000000000FFF/` *(previous unpatched TriPlayer if installed)*
   - `sdmc:/switch/.overlays/SireneOverlay.ovl` / `OrpheusOverlay.ovl` / old `ovl-TriPlayer.ovl`
3. Copy `Orpheus-v1.3.0-Switch.nro` to `sdmc:/switch/Orpheus/Orpheus.nro`.
4. Extract **`TriPlayer-Fixed-v1.3.0-Switch.zip`** to your **SD card root**.
5. Perform a **full Console Reboot** into Atmosphère.

---

## 3. Supported Formats & Music Folders

- **Formats**: `FLAC` (16/24-bit), `WAV`, `AIFF` / `AIFC`, `MP3`, `OGG (Vorbis)`
- **Recommended path**: `sdmc:/music/` (subfolders supported up to 4 levels deep for `sys-triplayer` auto-scan; `Orpheus.nro` supports up to 8192 tracks).

---

## 4. Handoff & Background Workflow

1. Play any song in `Orpheus.nro`.
2. Press `HOME` or `+` (when `后台:开` is active), or tap **`后台:开`** → **`立刻切入后台继续听 [A]`**:
   - `Orpheus.nro` releases foreground `audout` and pushes your queue + exact second position + volume + repeat/shuffle mode to `sys-triplayer`.
3. In games or on HOME screen, press `L + Down + R3` → **TriPlayer** (`ovl-TriPlayer.ovl`) to play/pause, skip, seek (`L`/`R`), adjust volume (`ZL`/`ZR`), or stop the sysmodule.
4. Reopen `Orpheus.nro` anytime to take playback back into the foreground with synced lyrics.
