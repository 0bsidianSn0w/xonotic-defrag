# Xonotic DeFrag engine

DarkPlaces, the Xonotic engine, tuned for playing XDF/DeFrag on public servers: more and steadier
fps, less input lag. Protocol and physics are unchanged, there is no movement automation of any kind.

Start it with `defrag/xonotic-defrag` (uses the game data in `/usr/share/xonotic` and your normal profile).

## What is different from upstream

| Change | File |
|---|---|
| Culls world surfaces 8 at a time, with SSE frustum tests | `gl_rsurf.c` |
| No longer copies the 188 KB scene struct four times a frame | `gl_rmain.c` |
| Text/HUD mesh reset clears only the hash slots it used | `model_shared.c` |
| Prefetches entities before `addentities` visits them | `clvm_cmds.c` |
| `gl_maxframelatency`: limits frames queued on the GPU before input is sampled | `gl_backend.c`, `vid_*.c` |
| `sys_sleepspin`: exact `cl_maxfps` limiter | `sys_shared.c` |
| `cl_nettimesyncboundmode 0` works again (upstream issue 435) | `cl_parse.c` |
| Upstream merge requests 166, 167, 169, 170, 171 (crash/memory safety, loading screen, flipped turning) | |
| Link-time and profile-guided optimisation | `defrag/build.sh` |

## Settings the launcher applies

`r_viewfbo 0`, `gl_maxframelatency 3`, `cl_movecliptokeyboard 1`, `sys_sleepspin 1`.

For very even input sampling set `cl_maxfps` a little below the fps you always reach (500 is a good
start on a Ryzen 4650U). `cl_maxfps 0` gives the highest fps instead.

Xonotic saves `r_viewfbo`, `gl_maxframelatency` and `sys_sleepspin` to `config.cfg`. The launcher keeps
your original once as `~/.xonotic/data/config.cfg.before-defrag`.

## Building

    defrag/train.sh my-run.dem other-run.dem   # record a profile from demos, then build
    defrag/build.sh                            # rebuild, uses the recorded profile
    defrag/physics-test.sh                     # physics still identical to upstream?

Always run `physics-test.sh` after changing code or compiler flags. Never add `-march=native`, AVX,
FMA or `-ffast-math`: they round differently, so prediction no longer matches the server.

## Updating from upstream

    git fetch origin && git merge origin/master
