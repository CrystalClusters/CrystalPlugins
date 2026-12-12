#!/bin/bash

test_exe="out/linux_amd64_bin/CrystalPluginsTest"
if [ ! -f "$test_exe" ]; then
    echo "未找到测试程序，请先运行 build.sh。" >&2
    exit 1
fi

cd "out/linux_amd64_bin" || exit 1
"./CrystalPluginsTest" "$@"
