/*
 * recomp_env_game.h - SSX 3's defaults for the fork toolkit's environment
 * table (xboxrecomp src/platform/recomp_env.h includes this file when
 * RECOMP_ENV_HAVE_GAME_KEYS is defined; CMakeLists.txt sets it on the
 * recomp_env target when the toolkit has one).
 *
 * Defaults are D(ID, "value"), used when neither the key nor its old variable
 * is set in the environment.
 *   RUN_AHEAD   0: the old KickOff-flush lockstep. With the toolkit's default
 *               run-ahead (64) the menu paces at 43-45 fps against 55 in the
 *               lockstep on native Windows D3D11: the walker
 *               stalls about 15 ms a flip on D3D's notify NOPs (stall_ms
 *               8900 per 600 flips, walker cpu 71-81% against 5-11%), and
 *               the golden's menu-hdd and menu-main go INCOMPLETE. Follow-up:
 *               the tracker item; RECOMP_DEBUG=run_ahead=64 is the A/B.
 */
#ifndef RECOMP_ENV_GAME_H
#define RECOMP_ENV_GAME_H

/* No keys of this game's own. */
#define RECOMP_ENV_GAME_KEYS(X)

/* The public pin may predate the run-ahead default; there it is off already. */
#ifdef RECOMP_ENV_HAVE_RUN_AHEAD_DEFAULT
#define RECOMP_ENV_GAME_DEFAULTS(D) D(RUN_AHEAD, "0")
#else
#define RECOMP_ENV_GAME_DEFAULTS(D)
#endif

#endif /* RECOMP_ENV_GAME_H */
