# Environment variables

The runtime reads every variable through one table, `RECOMP_ENV_KEYS` in the
toolkit's `src/platform/recomp_env.h`, once at startup; the toolkit's own keys
are documented there (`RECOMP_TRACE=help` or `RECOMP_DEBUG=help` prints the
whole table). This page lists what this game changes in
`src/env/recomp_env_game.h`, which the toolkit table pulls in when the
`recomp_env` target defines `RECOMP_ENV_HAVE_GAME_KEYS` (CMakeLists.txt sets
it).

## Keys of this game's own

None.

## Toolkit defaults this game changes

`RECOMP_ENV_GAME_DEFAULTS` in `src/env/recomp_env_game.h` sets these toolkit
keys when neither the variable nor its old spelling is set; setting the
variable still wins. A toolkit from before the default leaves the key at its
own value, which there is the same.

| Name | Default here | Why |
|---|---|---|
| `RECOMP_DEBUG=run_ahead` | `0` | the KickOff-flush lockstep. With the toolkit's default run-ahead (64) the menu paces at 43-45 fps against 55 in the lockstep on native Windows D3D11: the walker stalls about 15 ms a flip on D3D's notify NOPs, and the golden's menu-hdd and menu-main go INCOMPLETE (follow-up the tracker item). `RECOMP_DEBUG=run_ahead=64` is the A/B |
