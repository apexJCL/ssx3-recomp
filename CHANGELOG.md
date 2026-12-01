# Changelog

What changed for players in each release of the SSX 3 static
recompilation, newest first, in the style of
[Keep a Changelog](https://keepachangelog.com/en/1.1.0/). Releases are
tagged `vYEAR.MONTH.N`, with `-rc.N` for release candidates, and each
release's section (`## [YEAR.MONTH.N] - date`) is its notes on the
[releases page](https://github.com/apexJCL/ssx3-recomp/releases); the
release workflow stops when a tag has none.
No release contains game data: you build the game from your own disc.

## [Unreleased]

## [2026.12.0] - 2026-12-01

**A toolkit update: upstream xboxrecomp v0.18.0 and the round's renderer
fixes.**

### For developers

- **Pins:** xboxrecomp-cli v0.24.0 and toolkit blinx2-v0.17.0, up from
  v0.23.0 and blinx2-v0.16.0 (2026.11.3).
- **Toolkit blinx2-v0.17.0:** upstream xboxrecomp v0.18.0 merged (its
  x86-64 MMIO forms, the `+inf` w rule, heap split and 64 KB VA
  alignment by default); mod API v11 (`input_watch`, `placement_delta`,
  `file_watch`); `RECOMP_NT_VA_ALIGN`; Hor+ post passes over the whole
  wide frame; `RECOMP_TRACE=skip`; `prof_buckets.py --top`.
- The game's own present shaders call is gone: the toolkit stages
  librashader and the presets itself.

## [2026.11.3] - 2026-11-27

**SSX 3, from the front end into a race.** The first tagged release.

### Changed
- **The cache partition lives in memory** (`storage.ram_cache = true`, the
  toolkit's new default for every game): what the game writes to its
  scratch cache drive while it plays stays in RAM, up to the console's
  750 MB, instead of being rewritten on your disk. The game sees the same
  files. `ram_cache = false` under `[storage]` in `config/config.toml`
  puts them back on the disk.

### Added
- **The real audio DSP, on by default.** The game's own sound programs now
  run on the emulated Xbox audio DSP (reverb, effect sends, the game's own
  mix) instead of a plain stereo fold. `RECOMP_APU_DSP=0` in
  `config/launch.env` brings the old sound back.
- The game boots through the front end into a race on macOS (Metal), with
  a controller, and its front end runs on Windows (Direct3D 11). A native
  Linux bundle (dxvk-native) builds and packages for SteamOS without
  Proton.
- Bundles for Windows, SteamOS and macOS (`./ssx3 package`), with your own
  disc inside; the controller works without any setting.
- The build wizard's settings for this game, ready for the first release.
- Options in `config.toml`: render scale (up to 4x), anisotropic filtering,
  the present filter and fullscreen. The game draws as stock until you set
  one; the build wizard offers render scale and fullscreen.
- Vsync (`present.vsync`) and a master volume (`audio.volume`, Audio
  page) on the in-game menu; Back+L3 held opens it as in every game.

### For developers

- **Pins:** xboxrecomp-cli v0.23.0 and toolkit blinx2-v0.16.0, up from
  v0.17.0 and blinx2-v0.10.0.
- The `[xbe] region`, `version` and `title` keys, which older CLIs
  refused, name the reference release.
- The run-ahead walker the toolkit now turns on stays off for this game.
- The menu golden passes on native Windows: the THX logo's glint is
  masked behind a logo presence check, so capture timing no longer fails
  it.
- **Toolkit blinx2-v0.16.0:** the dxvk-native D3D11 backend for Linux
  and librashader's D3D11 runtime there; the occlusion settle on the GPU;
  the checkpoint and semaphore defers, on by default; walker decode trims;
  `d3d11_prof` GPU timestamps and `host_prof`; PNG frame dumps on writer
  threads; `recomp --trace-stores`; `RECOMP_TRACE=suspend`; flags assigned
  at joins the recompiler cannot follow; the NOTICE's LGPL list and the
  patched librashader.so.
- **CLI v0.23.0:** `package` for native Linux, with the migration from a
  Proton install; `.recomp.json` for recomp.fyi; `doctor` warns on menu
  drift; `disc run` and `disc list`; `bench golden` ships hdd seeds and
  pad files to native Windows hosts; the build wizard's redesign (welcome,
  update path, help report); `enhance` packs v4 to v6 (recolour, mips,
  detile, dering, tone flattening); `report` replays menu bug reports; a
  disk-floor guard.
