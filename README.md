# SSX 3

<!-- xbr:badges -->
[![Release](https://img.shields.io/github/v/release/apexJCL/ssx3-recomp)](https://github.com/apexJCL/ssx3-recomp/releases/latest) ![Windows](https://img.shields.io/badge/Windows-x64-0078D6) ![macOS](https://img.shields.io/badge/macOS-Apple%20silicon-000000?logo=apple) ![Linux](https://img.shields.io/badge/Linux-testing-FCC624?logo=linux&logoColor=black) ![Steam Deck](https://img.shields.io/badge/Steam%20Deck-Proton-1A9FFF?logo=steamdeck)
<!-- /xbr:badges -->

![A rider along the chevron boards on Snow Jam, on a Mac](docs/images/hero.png)

A static recompilation of the Xbox snowboarding game *SSX 3*, built from
your own disc: it runs natively on Windows and a Mac, and on a Steam Deck
or Linux PC through Proton (a native Linux build is in testing). Not an
emulator: the game's code is recompiled into a native program (only the
Xbox audio chip is emulated).

## Highlights

- **The game's own sound mix:** its sound programs run on an emulated
  Xbox audio DSP, with their reverb and effect sends, not a plain stereo
  fold.
- **Widescreen that shows more mountain:** 16:9, 16:10 or 21:9 widen the
  view at the sides, with the HUD kept in the 4:3 middle
  ([compare](#aspect-ratio)).
- **Render scale with no fixed top:** the 3D drawn at 2560x1920 at 4x, and
  higher where your GPU allows, instead of the Xbox's 640x480
  ([compare](#render-scale)).
- **Anisotropic filtering up to 16x:** the snow stays sharp far down the
  slope ([compare](#anisotropic-filtering)).
- **Seamless 2D at high scales:** an option keeps tiled menus and the HUD
  on the Xbox's pixel grid ([compare](#2d-on-guest-grid)).
- **CRT and FSR shaders:** crt-lottes and crt-hyllian for an old TV's
  look, fsr to upscale, and chains saved as profiles of your own
  ([more](#profile)).
- **Your choice of scaling filter:** nearest, linear or integer
  ([compare](#scaling-filter)).
- **An in-game menu:** F10, Guide+A or Back+L3 opens it over the running
  game; a pad drives it all, most settings apply at once, and Save keeps
  them ([more](#the-in-game-menu)).
- **Controllers just work:** a pad is player 1, with no setup.
- **Vsync and a master volume** in the menu, and every option in a
  commented `config.toml`.
- **Saves in the install's own folder,** and the game's cache drive kept
  in RAM instead of being rewritten on your disk.

| | |
|---|---|
| ![Past the billboard on the first run of Snow Jam](docs/images/race-billboard.png) | ![Between the trees later in the same race](docs/images/race-trees.png) |

## Get started

You need your own copy of the game: there is no game data or game code in
this repository or its releases.

<!-- xbr:readme:download -->
> [!TIP]
> **Get the builder:** download the wizard for your computer from the
> [latest release](https://github.com/apexJCL/ssx3-recomp/releases/latest),
> point it at your own disc image, and it builds and installs the game for you.
>
> | Your computer | Download |
> |---|---|
> | Windows 10 or 11 (x86-64) | `ssx3-wizard-<version>-windows-x64.zip` |
> | Mac (Apple silicon) | `ssx3-wizard-<version>-macos-arm64.zip` |
> | Steam Deck or Linux PC | `ssx3-wizard-<version>-linux-x64.tar.gz` |
<!-- /xbr:readme:download -->

<!-- xbr:readme:release -->
> [!IMPORTANT]
> **Supported game version.** This port is built for one release of
> SSX 3 only:
>
> | | |
> |---|---|
> | Title | SSX 3 |
> | Title ID | `0x4541003C` |
> | Region | NTSC-U |
> | Version | 1 |
> | `default.xbe` sha256 | `2034045294146fb707837ed4c4f55470a5a8895368fdfbe2973d08dbba680097` |
>
> The wizard checks your copy on its Dump page before it builds; by hand,
> `./ssx3 fingerprint /path/to/your/disc.iso` says the same. Another
> region or version is **not supported**: it warns "another release", and
> the game may crash or misbehave. A modded copy warns too.
<!-- /xbr:readme:release -->

## How the builder works

<!-- xbr:readme:wizard -->
- Checks your computer and fetches the build tools it needs, each download
  checked against a known checksum. It sends nothing of yours.
- Checks your disc image or game folder, and says before building when it
  is another release or a modded copy.
- Builds an installer for this computer, or for another one: a Windows setup
  program, a Mac app (`.dmg`) or a Steam Deck bundle that adds the game to
  Steam.
- Lets you pick the basic options before building:
  - Render scale
  - Start fullscreen
- Makes small updates for a device that already has a build, and reuses
  most of the work when you build again.
<!-- /xbr:readme:wizard -->

Step by step, with the SmartScreen and Gatekeeper prompts, and the by-hand
route: [docs/playing.md](docs/playing.md#build-the-game).

## Status

**Released and playable.** On all three platforms the game runs from the
front end into races with a controller, with sound, and the wizard builds
it for each of them. Nobody has reported a full play-through yet: if
something stops you, [report it](#report-a-bug). The port is made from
one release, thought to be the USA one; the box above lists what is
recorded of it so far.

| You play on | Graphics | State |
|---|---|---|
| Windows 10 or 11 | Direct3D 11 | Playable: races at 60 Hz. |
| Steam Deck, Linux (Proton) | Direct3D 11 (DXVK) | Playable: the front end into a race. |
| Mac (Apple silicon) | Metal | Playable: the front end into a race. |
| Steam Deck, Linux (native, testing) | Direct3D 11 (DXVK-native, Vulkan) | Testing: built with `ssx3 package linux`, not in the wizard yet; details in [docs/playing.md](docs/playing.md#platforms). |

Known issues (all of them: [docs/playing.md](docs/playing.md#known-issues)):

- The sound stutters a little, and on the Steam Deck it crackles lightly
  over the THX logo at boot.
- A full play-through has not been reported yet.

## Saves

An installed game keeps its saves in its own `hdd/` folder. Where a game
run without its launcher keeps them, and how two games share saves:
[docs/playing.md](docs/playing.md#saves).

## Features in detail

### The in-game menu

F10 on the keyboard (Guide+A, or Back+L3 held on a pad) opens a menu over
the game while it keeps running. Its sections sit on an icon rail with a
help pane beside them, among them Render (scale, aspect, filtering),
Shaders, Audio (volume), Mods, Stats and Controls; LT and RT page between
them on a pad. Most settings apply at once; Save keeps what you changed.

![The in-game menu's Render page over a race](docs/images/menu.png)

### Mods and enhancements

Every mod is off, or at the Xbox's setting, unless the table says
otherwise. Open the in-game menu, go to the page in the table and change
the option; most apply at once, and Save keeps them for the next start.
The wizard also asks for the render scale before it builds.

| Mod | Menu page | What it does | Default |
|---|---|---|---|
| **Render scale** | Render | Draws the 3D at a whole multiple of the Xbox's 640x480, with no fixed top: sharper, slower. | 1 |
| **Aspect ratio** | Render | Widescreen: 16:9, 16:10 or 21:9 show more at the sides instead of stretching the picture (from the next start). | 4:3 |
| **Anisotropic filtering** | Render | Sharper ground and walls seen at a slant: 2, 4, 8 or 16. | 0 |
| **Overscan crop** | Render | Crops the border an old TV hid, and zooms the rest (4:3 only). | 0 |
| **2D on guest grid** | Render | Keeps 2D art on the Xbox's pixel grid at render scale 2 and up, so tiled menus and HUD show no seams. | off |
| **Scaling filter** | Render | How the picture is stretched to the window: nearest is crisp, linear smooth, integer whole multiples only. | nearest |
| **Profile** | Shaders | A shader over the picture: crt-lottes, crt-lottes-fast or crt-hyllian for an old TV's look, fsr to upscale. | Off |

#### Render scale

The Xbox drew every game at 640x480. Render scale 3 draws the 3D at
1920x1440; Render > Render scale changes it while you play.

![A detail of the rider at render scale 1, as on the Xbox, and at render scale 3: the rider's outline and the jacket's print are sharp at 3](docs/images/pair-scale.png)

#### Aspect ratio

Render > Aspect ratio > 16:9 keeps the game's height of view and shows
more at the sides; it takes effect at the next start.

![A slope at 4:3 and at 16:9, where the wider view shows more of the mountain at both sides and the HUD stays in the 4:3 middle](docs/images/pair-aspect.png)

#### Anisotropic filtering

Render > Anisotropic filtering > 16 keeps a texture sharp where it runs
away from the camera, as a road or a floor does.

![The snow running away from the camera with anisotropic filtering 0, as on the Xbox, and 16, where the streaks stay sharp further off](docs/images/pair-aniso.png)

#### Overscan crop

A still shows only a zoom. Its origin: a TV of the time hid a band around
the picture, so console games kept their HUD away from the border, and
some left junk there. Overscan crop cuts that band and fills the window
with the rest. It works at 4:3 only.

#### 2D on guest grid

Above render scale 1 the 3D gets sharper, but 2D art made of tiles (menus,
the HUD, fonts) can show thin seams where the tiles meet, because each tile
now samples between the Xbox's pixels. This keeps 2D on the Xbox's own
pixel grid, as at scale 1: no seams, blockier 2D art.

![The My Rules menu at render scale 3 with 2D on guest grid off, and on; the setting applies at start, so these are two runs](docs/images/pair-snap-2d.png)

#### Scaling filter

The Xbox drew for a TV; a window is larger, so the picture is stretched to
fit. Nearest keeps every pixel sharp, linear blends them for a softer
picture, and integer scales by whole multiples only, with a border, so
every pixel is the same size.

![A detail of the race with the nearest filter, and with linear: the rider's square pixels blend into soft edges with linear](docs/images/pair-filter.png)

#### Profile

Shaders > Profile > crt-lottes draws the picture like an old TV, with
scanlines and a shadow mask; crt-hyllian is another look, and fsr is
AMD's upscaler instead. The Shaders page tunes each one, and saves a chain
of them as a profile of your own.

## Build requirements and common gotchas

- About 15 GB free for the build, plus room for the installer.
- A Windows 10 or 11 PC, an Apple silicon Mac, or a Steam Deck or Linux PC
  (in Desktop Mode on the Deck).
- An internet connection for the first build (the tools download once).
- Your copy is the supported version (the box above).

The failures players hit most:

- **"Another release":** your disc is not the USA release this port is
  made from. The build may stop, or the game misbehave.
- **Mac: "the app is damaged" or cannot be opened:** that is Gatekeeper.
  Right-click the app and pick Open, once.
- **Steam Deck: the first launch shows only a notice for a few minutes:**
  it is downloading Proton; the notice closes when the game starts.

The rest: [docs/playing.md](docs/playing.md#troubleshooting).

## Report a bug

[Open a bug report](https://github.com/apexJCL/ssx3-recomp/issues/new?template=bug_report.yml):
the form asks for what I need (your game version, the build version, where
you play, your settings and the logs). Never attach game files, a disc
image, a save or a built bundle. Problems with the wizard or the `./ssx3`
commands themselves go to
[xboxrecomp-cli's issues](https://github.com/apexJCL/xboxrecomp-cli/issues).

## More documentation

| Document | For |
|---|---|
| [docs/playing.md](docs/playing.md) | building by hand, installing, the options, the in-game menu, known issues, troubleshooting |
| [docs/developers.md](docs/developers.md) | how the port works, building from source, the toolchain and its pins, contributing |
| [CHANGELOG.md](CHANGELOG.md) | what changed for players in each release |

**Sister project.**
[BLiNX 2: Masters of Time & Space](https://github.com/apexJCL/blinx2-recomp)
is recompiled with the same toolkit and build wizard, and is the furthest
along.

## Legal

This repository contains **no game data and no game code**: no game files,
assets or saves, and no lifted (recompiled) game code. `src/recomp/gen/` is
generated on your machine by the pipeline and is never committed.

To build it you need your own legally obtained copy of SSX 3. *SSX 3* is a
trademark of Electronic Arts; this project is not affiliated with or
endorsed by them. A bundle made by `ssx3 package` contains your copy of the game and code
generated from it: it is for your own machines only, and is not yours to
redistribute.

### License and credits

MIT, see [LICENSE](LICENSE). Parts of `src/main.c`, `src/recomp_manual.c`
and `CMakeLists.txt` started from xboxrecomp's MIT-licensed new-game
templates; the license file carries that notice too. The toolkit that the
build links in statically carries LGPL-2.1 APU code extracted from xemu: if
you distribute a built binary, read [NOTICE](NOTICE) first.

Built on [xboxrecomp](https://github.com/sp00nznet/xboxrecomp) by sp00nz,
through the [apexJCL/xboxrecomp](https://github.com/apexJCL/xboxrecomp)
fork, and on [xboxrecomp-cli](https://github.com/apexJCL/xboxrecomp-cli).
