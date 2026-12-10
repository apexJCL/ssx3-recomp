# Playing SSX 3

The player's reference: what you need, building by hand, installing each
bundle, the options and the in-game menu, and what to do when something
goes wrong. The [README](../README.md) has the short route; the
developers' side is in [developers.md](developers.md).

## What you need

| Item | Why |
|---|---|
| Your own, legally obtained copy of SSX 3: a disc image (`.iso`) or the extracted folder with `default.xbe` | The game's code and assets come from it. This project does not provide or link to them, and refuses other titles. |
| A build machine: a Mac (Apple silicon), a Linux PC or a Windows PC, with about 15 GB free | The bundle is built from your dump on your machine. A Mac can build every target; Linux builds the Windows, SteamOS and native Linux bundles, Windows the Windows and SteamOS ones. The native Linux bundle needs Docker for its first build (the Steam Runtime sysroot). |
| The build wizard, or [uv](https://docs.astral.sh/uv/getting-started/installation/), git and Python 3.9 or newer | The wizard fetches what it needs itself. By hand, `./ssx3` fetches everything else (CMake, Ninja, the compiler, the toolkit), each download checked against a pinned sha256. |
| A controller, or the keyboard | A pad is player 1. |

## Platforms

| You play on | Bundle | Graphics | Audio | Status |
|---|---|---|---|---|
| Steam Deck, Linux (Proton) | `steamos` (the Windows build, run under Proton through `umu-run`) | Direct3D 11 (DXVK) | XAudio2 (FAudio) | Playable: the front end into a race. |
| Steam Deck, or an x86-64 Linux with glibc 2.31+ and Vulkan (testing) | `linux` (the native build, no Proton) | Direct3D 11 over Vulkan (DXVK-native) | SDL3 | Testing; boots to the title and the attract demo; not in the wizard yet. Shader presets work as on Windows, except that in Steam's Game Mode they draw at the game's 640x480 and gamescope scales the result, so CRT presets show moiré there; `RECOMP_PRESENT_SURFACE=window` in `config/launch.env` draws them at the window's size instead. The keyboard is off by default, as on Windows; `RECOMP_KEYBOARD=1` in `config/launch.env` turns it on. |
| Mac (Apple silicon) | `macos` (`.dmg`) | Metal | SDL3 (CoreAudio) | Playable: the front end into a race. |
| Windows 10 or 11 | `windows` (a setup program) | Direct3D 11 | XAudio2 | Playable: races at 60 Hz. |

The game draws at 640x480 and 4:3, as on the Xbox; a wide window or screen
is pillarboxed, never stretched. The render scale draws it sharper, and a
wide aspect ratio shows more at the sides (see [Options](#options)).

## Build the game

**The short route: the build wizard.** From the first release on, each
[release](https://github.com/apexJCL/ssx3-recomp/releases) has a small
program for Windows, macOS and Linux (Steam Deck included): download yours,
point it at your disc image, pick the options, and it builds and installs
the game for you. It runs the same commands as below, and offers a small
update build for a device that already has one. Windows SmartScreen and
macOS Gatekeeper warn about it (it is not signed): on Windows, More info >
Run anyway; on macOS, right-click > Open once.

**By hand.** Get this project, then go into its folder (in Terminal on macOS
and Linux, or in PowerShell on Windows):

```sh
git clone https://github.com/apexJCL/ssx3-recomp.git
cd ssx3-recomp
./ssx3 /path/to/your/disc.iso
```

In PowerShell that is `.\ssx3 C:\path\to\disc.iso`. On Windows, keep the
path short (`C:\g\ssx3`) and run `git config --global core.longpaths true`
once before the clone.

It checks that the disc is SSX 3, puts its files in
`game_files/` in this folder (git ignores it), fetches the toolchain, lifts
the game and builds a bundle for this computer: macos on a Mac, steamos on Linux, windows on Windows.
The first run takes a while; later runs only rebuild what changed. The
bundle lands in `dist/`.

```sh
./ssx3 package windows|steamos|macos|linux   # the same, for another target
./ssx3 doctor      # what this machine has, what it can package, and what to install first
```

Copy the bundle to the machine you play on and install it there:

| Target | Install | Saves, settings and logs |
|---|---|---|
| **Steam Deck / Linux** (`dist/Ssx3-<v>-steamos.tar`) | In Desktop Mode: `tar -xf Ssx3-<v>-steamos.tar`, `cd Ssx3-<v>-steamos`, `./install.sh --steam` (Steam open: it adds "Ssx3" as a non-Steam game). A stock Deck has no `umu-run`; the installer offers to download it, or run `./install.sh --fetch-umu`. The first launch downloads the Steam Linux Runtime and GE-Proton, which takes a few minutes. Later versions: `./install.sh`; `./install.sh rollback` goes back one. | `~/Games/Ssx3/{hdd,config,logs}` |
| **macOS** (`dist/Ssx3-<v>.dmg`) | Open the `.dmg` and drag `Ssx3.app` to Applications (replace the old one to update). The app is signed ad hoc, not notarized: on another Mac, right-click > Open once, or `xattr -dr com.apple.quarantine /Applications/Ssx3.app`. | `~/Library/Application Support/Ssx3/{hdd,config,logs}` |
| **Windows** (`dist/Ssx3-<v>-windows/`) | Keep the folder together and run `Ssx3-<v>-setup.exe`. It installs for your user only, with a Start Menu entry. SmartScreen will warn (unsigned, built on your machine): More info > Run anyway. | `%LOCALAPPDATA%\Ssx3\{hdd,config,logs}` |
| **Native Linux, testing** (`dist/Ssx3-<v>-linux.tar`) | `tar -xf Ssx3-<v>-linux.tar`, `cd Ssx3-<v>-linux`, `./launch.sh`. It runs where you unpack it, with no Proton; `lib/` holds DXVK, vkd3d-shader (LGPL-2.1; its source is named in `LICENSES/BUNDLED-LIBRARIES.md`), SDL3, libepoxy and OpenSSL 1.1. For Game Mode, add `launch.sh` as a non-Steam game with no compatibility tool forced. Shader presets work as on Windows (`librashader.so` beside the game, its licence and source link in `shaders/`). The keyboard is off by default, as on Windows; `RECOMP_KEYBOARD=1` in `config/launch.env` turns it on. The steamos bundle stays the one to play with until this one is the default. | the unpacked folder's `{hdd,config,logs}`, or `$SSX3_ROOT` |

Saves (`hdd/`), settings (`config/`) and logs (`logs/`) live outside the
program files and survive every update, rollback and uninstall.

**Updating to a new release.** Run the new release's wizard on the same build folder, or by hand `git pull` and then `./ssx3` in this folder.

**A bundle is private.** It contains your copy of the game and code generated
from it. Keep it on your own machines; never share, upload or publish it.

### Saves

An installed game keeps its saves in its own `hdd/` folder (its launcher sets
`RECOMP_HDD_DIR`). Run without the launcher, the game uses the toolkit's
hard disk, one per title: `%LOCALAPPDATA%\xboxrecomp\<title id>` on Windows
(inside the Wine prefix under Proton), `~/.local/share/xboxrecomp/<title id>`
(`$XDG_DATA_HOME`) elsewhere. Its first run copies this game's saves once
from the shared `xboxrecomp` folder that older builds used, and leaves that
folder as it was. Each game then sees only its own disk, so another game's
saves (a prequel's, which a sequel may look for to unlock a bonus) are
hidden unless both games get the same `RECOMP_HDD_DIR`.

## Options

The game reads its options from `config/config.toml` in the data folder
above. `config.default.toml` (beside the executable,
`packaging/config.default.toml` here) lists every key at its default; copy
a line into your `config.toml` to change it, for example `scale = 2` under
`[render]` to draw at 1280x960. The wizard writes the options you pick
there. Defaults that differ from the Xbox:

- `storage.ram_cache = true`: the game's cache partition lives in memory
  (up to 750 MB of RAM) instead of being rewritten on your disk.
  `ram_cache = false` under `[storage]` puts the files back on the disk.
- `present.surface = "auto"`: in SteamOS Game Mode the game hands gamescope
  the frame to scale instead of a window (`"window"` restores that).

### The in-game menu

F10, Guide+A or Back+L3 held 0.4 s (and, on macOS, an Elite controller's
P1) opens a menu over the game to change these options while it runs,
rebind the host actions and turn mods on or off; Save keeps only what you
changed in `config/config.toml`. The game keeps running behind it and sees
no input. F3 toggles a stats strip (fps, frame ms, pacing, scale, backend)
in the window's top right corner. On a Steam Deck, SteamOS keeps Guide+A
for itself: use Back+L3, or bind R4 to F10 once in Steam Input (the game's
controller settings > Back Grip Buttons > R4 > Keyboard > F10).
`[menu] enabled = false` turns the menu off.

## Known issues

- The sound stutters a little, and on the Steam Deck it crackles lightly
  over the THX logo at boot.
- A full play-through has not been reported yet.

## Troubleshooting

- **The wizard or `./ssx3` says "another release".** Your disc is
  another region or revision than the USA release. The build may fail or the game
  misbehave; see the README's supported version box.
- **macOS: "the app is damaged" or cannot be opened.** Gatekeeper: right-click
  the app and pick Open, once, or `xattr -dr com.apple.quarantine /Applications/Ssx3.app`.
- **Steam Deck: the first launch shows only a notice for a few minutes.**
  It is downloading the Steam Linux Runtime and GE-Proton; the game starts
  when that is done.
- **Windows: SmartScreen warns about the wizard or the setup program.**
  It is not signed: More info > Run anyway.

## Reporting a bug

[Open a bug report](https://github.com/apexJCL/ssx3-recomp/issues/new?template=bug_report.yml) on this repository: the form asks for everything below.
Say which platform and bundle version you run (the version is in the
bundle's name and in `logs/`), what you did, and attach the newest
`logs/game-*.log` and `logs/xbox_kernel.log` from the data folder. Never
attach your game files, a save or the bundle itself. Problems with the wizard or the
`./ssx3` commands themselves go to
[xboxrecomp-cli's issues](https://github.com/apexJCL/xboxrecomp-cli/issues).
