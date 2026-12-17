# xonotic-defrag

Fork of DarkPlaces for playing Xonotic XDF/DeFrag on public servers. Read DEFRAG.md first.

- `origin` is upstream (gitlab.com/xonotic/darkplaces), `forgejo` is ours. Push only to `forgejo`.
- Servers send their own csprogs.dat, so only engine changes reach public servers.
- Hard rules: no movement automation, no physics or protocol changes. `defrag/physics-test.sh` must say OK.
- Game data and the stock engine come from the `xonotic-autobuild` package. Its dedicated server does not
  pass the physics hash (cause not found, its source revision is not in upstream git), upstream master does.
- Test in `unshare -rn` with a separate `-userdir`, never in `~/.xonotic`: test clients otherwise contact the
  public key server. Benchmarks: `GALLIUM_NOOP=1` (CPU only, crashes in Mesa on some maps) or the real GPU with
  `SDL_VIDEODRIVER=offscreen`. Use demos with movement, spectator demos are misleading.
- Tried without gain: entity stride padding, huge pages (+4% on one map, -24% on another), sending a packet on
  every strafe key change (a packet's keys apply to the whole interval since the last one).
- About 45% of a frame's CPU time is the serial QuakeC interpreter, which can't be split over cores. GL already
  runs in Mesa's own thread and audio in SDL's.
