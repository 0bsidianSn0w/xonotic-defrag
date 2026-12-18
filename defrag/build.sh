#!/bin/bash
# Builds bin/xonotic-defrag with link-time and (if profile data exists) profile-guided optimisation.
#   build.sh            normal optimised build, uses pgo/ if present
#   build.sh instrument build that records a profile into pgo/ when run (see train.sh)
# No flag here may change floating point results: movement prediction has to match the server.
#  -mno-avx / -ffp-contract=off  no FMA or AVX code that rounds differently in QC physics
#  -fno-strict-aliasing          the engine type-puns a lot, LTO would expose that
set -e
root=$(cd "$(dirname "$0")/.." && pwd)
cd "$root"
out=bin/xonotic-defrag
flags="-mno-avx -mtune=native -ffp-contract=off -fno-strict-aliasing -flto=auto -fno-semantic-interposition"
if [ "$1" = instrument ]; then
	rm -rf pgo; mkdir pgo
	out=bin/xonotic-defrag-instrumented
	flags="$flags -fprofile-generate -fprofile-update=prefer-atomic -fprofile-dir=$root/pgo"
elif [ -d pgo ]; then
	flags="$flags -fprofile-use -fprofile-partial-training -fprofile-correction -Wno-missing-profile -Wno-coverage-mismatch -fprofile-dir=$root/pgo"
else
	echo "no pgo/ directory: building without profile data (run defrag/train.sh first for the fastest build)"
fi
# Rust parts (xonotic-rs, the repository this engine is a submodule of). Without them the
# engine is plain C and interprets QuakeC as before. XRS_DIR= (empty) forces a pure C build.
xrs=${XRS_DIR-$root/..}
lib_xrs=
# One static library (crates/xrs, which includes qcjit): XRS_QC enables native QuakeC, XRS_RUST compiles out
# the C subsystems the library replaces (their C stays as the fallback and as the reference for its tests).
if [ -n "$xrs" ] && [ -f "$xrs/crates/xrs/Cargo.toml" ]; then
	(cd "$xrs" && nice cargo build --release -p xrs) > build-rust.log 2>&1 || { tail -30 build-rust.log; exit 1; }
	flags="$flags -DXRS_QC -DXRS_RUST"
	lib_xrs="$(cd "$xrs" && pwd)/target/release/libxrs.a -lpthread -ldl -lm"
fi
rm -rf build-obj
nice make -j"$(nproc)" CPUOPTIMIZATIONS="$flags" LIB_XRS="$lib_xrs" ${STRIP:+STRIP=$STRIP} sdl-release > build.log 2>&1 || { tail -30 build.log; exit 1; }
mkdir -p bin
mv darkplaces-sdl "$out"
rm -rf build-obj
ls -la "$out"
