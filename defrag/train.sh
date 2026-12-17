#!/bin/bash
# Records a compiler profile from demos, then builds the final engine with it.
#   train.sh demo.dem...   demos should show you actually moving, not spectating
# Runs headless without a GPU and in a throwaway profile, your own settings are not touched.
set -e
root=$(cd "$(dirname "$0")/.." && pwd)
[ $# -gt 0 ] || { sed -n 2,4p "$0"; exit 1; }
tmp=$(mktemp -d); trap 'rm -rf "$tmp"' EXIT
mkdir -p "$tmp/data"
i=0; for d in "$@"; do i=$((i+1)); cp "$d" "$tmp/data/train$i.dem"; done
for f in ~/.xonotic/data/*.pk3 ~/.xonotic/data/dlcache; do [ -e "$f" ] && ln -s "$f" "$tmp/data/"; done
"$root/defrag/build.sh" instrument
for n in $(seq $i); do
	SDL_VIDEODRIVER=offscreen SDL_AUDIODRIVER=dummy GALLIUM_NOOP=1 vblank_mode=0 \
		unshare -rn "$root/bin/xonotic-defrag-instrumented" -xonotic -basedir /usr/share/xonotic -userdir "$tmp" -nosound \
		+vid_fullscreen 0 +vid_width 1920 +vid_height 1080 +cl_minfps 0 +cl_allow_uid2name 1 -benchmark "train$n" 2>&1 | grep -a "fps" || true
done
rm "$root/bin/xonotic-defrag-instrumented"
"$root/defrag/build.sh"
