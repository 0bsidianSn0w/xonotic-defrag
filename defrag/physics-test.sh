#!/bin/bash
# Plays the same deterministic 4 minute bot match as Xonotic's own CI and compares the hash of everything
# that happened. Any change to physics or game logic, down to rounding, gives a different hash.
#   physics-test.sh [engine]
# The expected hash belongs to the installed game data, after a data update take the new one from
# EXPECT in https://gitlab.com/xonotic/xonotic-data.pk3dir/-/blob/master/.gitlab-ci.yml
root=$(cd "$(dirname "$0")/.." && pwd)
EXPECT=${EXPECT:-cc6cea068237302dc401a12c9c724c8abe4d10b1594cfb9a703a4bf7c948016e492efa4256fadc93e8771b2a8c2e9f407b87801399d2f6d042fd01ec142e50a5}
tmp=$(mktemp -d); trap 'rm -rf "$tmp"' EXIT
hash=$(unshare -rn "${1:-$root/bin/xonotic-defrag}" -dedicated -xonotic -basedir /usr/share/xonotic -noconfig -userdir "$tmp" +sys_stdout_blocks 1 +exec serverbench.cfg 2>&1 \
	| grep -a '^:' | grep -av '^:gamestart:' | grep -av '^:anticheat:' | sha512sum | cut -d' ' -f1)
if [ "$hash" = "$EXPECT" ]; then echo "OK: physics identical to upstream"; else echo "MISMATCH"; echo " expected $EXPECT"; echo " actual   $hash"; exit 1; fi
