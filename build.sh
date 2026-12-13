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
        echo "用法: bash build.sh [debug|release]" >&2
        exit 1
        ;;
esac

LAST_MODE=""
if [ -f "out/.build_mode" ]; then
    LAST_MODE="$(cat out/.build_mode)"
fi
if [ "$LAST_MODE" != "$BUILD_MODE" ]; then
    rm -rf out/obj out/linux_amd64_bin
fi

./CCMake/linux_amd64_bin/ccmake \
    -c CCMake/build_files/linux_amd64.mc \
    -f CCMake/build_files/build.mk \
    -D "build_mode=${BUILD_MODE}"

mkdir -p out
printf '%s' "$BUILD_MODE" > out/.build_mode
