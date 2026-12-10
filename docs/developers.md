# Developing SSX 3

How the port is built and how to work on it. Players want the
[README](../README.md) and [playing.md](playing.md).

## How the port works

The game's x86 code is lifted to C by the
[xboxrecomp](https://github.com/apexJCL/xboxrecomp) toolkit and compiled
together with a replacement Xbox kernel, GPU (NV2A) and audio (APU) runtime,
driven by [xboxrecomp-cli](https://github.com/apexJCL/xboxrecomp-cli). No
CPU emulator, no disc in a drive: one command builds a private, installable
bundle from your disc dump.

The game keeps the toolkit's KickOff lockstep: `src/env/recomp_env_game.h`
gives `RECOMP_DEBUG=run_ahead` the default `0` (the toolkit's is `64`),
since run-ahead slows the menu to about 45 fps.
`RECOMP_DEBUG=run_ahead=64` is the A/B.

## Build from source

```sh
./ssx3 setup      # once: .venv, llvm-mingw, the toolkit (each download sha256-pinned)
./ssx3 all        # analyze (parse, disasm, funcid, abi), recomp, build
./ssx3 doctor     # what this machine has, and what is next
```

Windows: `ssx3` (the `ssx3.cmd` wrapper) or `py -3 ssx3.py`, from a
short checkout path such as `C:\g\ssx3`, with
`git config --global core.longpaths true`.

The build is `build-win/ssx3_recomp.exe`, cross-compiled with llvm-mingw
on any host, or `build/ssx3_recomp` with Apple clang on a Mac (Metal).
`src/recomp_manual.c` takes hand-written overrides,
`config/seed_functions.json` the function starts the disassembler missed,
and `./ssx3 analyze` then `./ssx3 recomp` regenerate `src/recomp/gen/`
(never edit it by hand). The CLI's `docs/porting.md` has the loop;
`game.toml` has every setting, documented in the CLI's `docs/manifest.md`.

## The toolchain and its pins

| Component | Pinned at | Where |
|---|---|---|
| xboxrecomp-cli (`xbr`) | tag `v0.28.0`, commit `08c99a3` | `game.toml` `[cli]` |
| xboxrecomp toolkit (fork) | tag `blinx2-v0.17.5`, commit `f3ed095`, branch `blinx2/portability` | `game.toml` `[toolkit]` |
| llvm-mingw | `20260922` | `game.toml` `[toolchain]` |

`./ssx3 doctor` reports what is in use and whether it is the pin.

## Contributing

Changes are tracked with [OpenSpec](https://github.com/Fission-AI/OpenSpec)
under `openspec/changes/<name>/` (proposal, design, tasks, spec deltas).
Opt-in features default off and never change stock behaviour; generated code
is never hand-edited; environment variables go through the table.
Toolkit changes go to
[apexJCL/xboxrecomp](https://github.com/apexJCL/xboxrecomp), branch
`blinx2/portability`; CLI changes to
[apexJCL/xboxrecomp-cli](https://github.com/apexJCL/xboxrecomp-cli). The
checks (`uv run pytest scripts`, `uv run ruff check .`, `uv run ruff format
--check .`) run on every push.

## Documentation

| Document | For |
|---|---|
| [playing.md](playing.md) | building by hand, installing, options, troubleshooting |
| [CHANGELOG.md](../CHANGELOG.md) | what changed for players in each release |
