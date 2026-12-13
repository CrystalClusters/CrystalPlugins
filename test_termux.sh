#!/bin/bash

test_exe="out/android_arm64_termux_bin/CrystalPluginsTest"
if [ ! -f "$test_exe" ]; then
    echo "未找到 Termux 测试程序，请先运行 build_termux.sh。" >&2
    exit 1
fi

cd "out/android_arm64_termux_bin" || exit 1
"./CrystalPluginsTest" "$@"
