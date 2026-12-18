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
os=$(uname -s); arch=$(uname -m)
case "$os" in MINGW*|MSYS*|CYGWIN*) os=Windows ;; esac
jobs=$(getconf _NPROCESSORS_ONLN 2>/dev/null || nproc 2>/dev/null || echo 4)
exe=; [ "$os" = Windows ] && exe=.exe
out=bin/xonotic-defrag$exe
cc=${CC:-cc}
# float flags on every target; x86 also keeps AVX (and so FMA) out
flags="-ffp-contract=off -fno-strict-aliasing"
case "$arch" in x86_64|amd64|i?86) flags="$flags -mno-avx" ;; esac
# PORTABLE=1: tune for no particular CPU (release builds for other machines)
[ -z "$PORTABLE" ] && [ "$os" != Darwin ] && flags="$flags -mtune=native"
if "$cc" --version 2>/dev/null | grep -qi clang; then gcc=; flags="$flags -flto=thin"; else gcc=1; flags="$flags -flto=auto -fno-semantic-interposition"; fi
# MinGW: setjmp/longjmp without SEH unwinding, so a Host_Error longjmp passes Rust frames as it does elsewhere
[ "$os" = Windows ] && flags="$flags -D__USE_MINGW_SETJMP_NON_SEH"
if [ "$1" = instrument ]; then
	[ -n "$gcc" ] || { echo "profile-guided builds need gcc"; exit 1; }
	rm -rf pgo; mkdir pgo
	out=bin/xonotic-defrag-instrumented$exe
	flags="$flags -fprofile-generate -fprofile-update=prefer-atomic -fprofile-dir=$root/pgo"
elif [ -d pgo ] && [ -n "$gcc" ]; then
	flags="$flags -fprofile-use -fprofile-partial-training -fprofile-correction -Wno-missing-profile -Wno-coverage-mismatch -fprofile-dir=$root/pgo"
else
	echo "no pgo/ directory (or not gcc): building without profile data (defrag/train.sh records one)"
fi
# Rust parts (xonotic-rs, the repository this engine is a submodule of). Without them the
# engine is plain C and interprets QuakeC as before. XRS_DIR= (empty) forces a pure C build.
xrs=${XRS_DIR-$root/..}
lib_xrs=
# One static library (crates/xrs, which includes qcjit): XRS_RUST compiles out the C subsystems the library
# replaces (their C stays as the fallback and as the reference for its tests), XRS_QC runs QuakeC as native code
# (x86-64 Linux, BSD and macOS only; elsewhere QuakeC is interpreted as before).
if [ -n "$xrs" ] && [ -f "$xrs/crates/xrs/Cargo.toml" ]; then
	target=; dir=release
	[ "$os" = Windows ] && { target=x86_64-pc-windows-gnu; dir=$target/release; }
	(cd "$xrs" && nice cargo build --release -p xrs ${target:+--target $target}) > build-rust.log 2>&1 || { tail -30 build-rust.log; exit 1; }
	# the system libraries Rust's standard library needs on this target, as rustc reports them
	libs=$(cd "$xrs" && cargo rustc --color never --release -p xrs --lib ${target:+--target $target} -- --print native-static-libs 2>&1 | sed -n 's/.*native-static-libs: //p' | tail -1 | tr -d '\033' | sed 's/\[[0-9;]*m//g')
	flags="$flags -DXRS_RUST"
	# XRS_NOQC=1: the Rust ports without native QuakeC (what Windows and arm64 get)
	[ -z "$XRS_NOQC" ] && case "$os-$arch" in Windows-*) ;; *-x86_64|*-amd64) flags="$flags -DXRS_QC" ;; esac
	lib_xrs="$(cd "$xrs" && pwd)/target/$dir/libxrs.a $libs"
fi
rm -rf build-obj
nice make -j"$jobs" CPUOPTIMIZATIONS="$flags" LIB_XRS="$lib_xrs" ${STRIP:+STRIP=$STRIP} sdl-release > build.log 2>&1 || { tail -30 build.log; exit 1; }
mkdir -p bin
mv darkplaces-sdl$exe "$out"
rm -rf build-obj
ls -la "$out"
