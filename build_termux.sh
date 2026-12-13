#!/bin/bash
set -e

BUILD_MODE="debug"
case "${1:-}" in
    ""|"debug")
        BUILD_MODE="debug"
        ;;
    "release")
        BUILD_MODE="release"
        ;;
    *)
        echo "用法: bash build_termux.sh [debug|release]" >&2
        exit 1
        ;;
esac

TERMUX_PREFIX="${PREFIX:-/data/data/com.termux/files/usr}"
CCMAKE_BIN=""
if [ -x "./CCMake/android_arm64_termux_bin/ccmake" ]; then
    CCMAKE_BIN="./CCMake/android_arm64_termux_bin/ccmake"
elif [ -x "./CCMake/android_arm64_bin/ccmake" ]; then
    CCMAKE_BIN="./CCMake/android_arm64_bin/ccmake"
elif command -v ccmake >/dev/null 2>&1; then
    CCMAKE_BIN="$(command -v ccmake)"
else
    echo "未找到 Termux 版 ccmake，请将编译好的 ccmake 放入 CCMake/android_arm64_termux_bin/ccmake。" >&2
    exit 1
fi

MODE_FILE="out/.build_mode_android_arm64_termux"
LAST_MODE=""
if [ -f "$MODE_FILE" ]; then
    LAST_MODE="$(cat "$MODE_FILE")"
fi
if [ "$LAST_MODE" != "$BUILD_MODE" ]; then
    rm -rf out/obj/android_arm64_termux out/android_arm64_termux_bin
fi

"$CCMAKE_BIN" \
    -c CCMake/build_files/android_arm64_termux.mc \
    -f CCMake/build_files/build.mk \
    -D "build_mode=${BUILD_MODE}" \
       "toolchain.cc=${TERMUX_PREFIX}/bin/clang" \
       "toolchain.ld=${TERMUX_PREFIX}/bin/ld.lld" \
       "toolchain.ar=${TERMUX_PREFIX}/bin/llvm-ar"

mkdir -p out
printf '%s' "$BUILD_MODE" > "$MODE_FILE"
