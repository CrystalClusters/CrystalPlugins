#!/bin/bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$SCRIPT_DIR"

VERIFY_LINK=0
CUSTOM_VERSION=""

usage() {
    cat <<'EOF'
用法: bash release.sh [选项] [版本号]

Linux 专用全平台一键交叉编译与发行归档脚本（基于 CCMake 与便携 toolchain/）。
仅向 release/CrystalPlugins-<版本>/ 归档下游开发所需产物（头文件、各平台静态库与协议文档），不含测试文件。

选项:
  --verify-link   发行前额外对各平台执行完整链接校验（含 .plg 与宿主链接检查）
  -h, --help      显示帮助信息

示例:
  bash release.sh
  bash release.sh --verify-link
  bash release.sh v1.0.1
EOF
}

while [ $# -gt 0 ]; do
    case "$1" in
        --verify-link)
            VERIFY_LINK=1
            shift
            ;;
        -h|--help)
            usage
            exit 0
            ;;
        -*)
            echo "未知选项: $1" >&2
            usage >&2
            exit 1
            ;;
        *)
            CUSTOM_VERSION="$1"
            shift
            ;;
    esac
done

detect_version() {
    local header="include/crystal_plugins.h"
    local major minor build
    major="$(awk '/^#define[[:space:]]+CC_PLG_V_MAJOR[[:space:]]+/ {print $3}' "$header")"
    minor="$(awk '/^#define[[:space:]]+CC_PLG_V_MINOR[[:space:]]+/ {print $3}' "$header")"
    build="$(awk '/^#define[[:space:]]+CC_PLG_V_BUILD[[:space:]]+/ {print $3}' "$header")"
    if [ -z "$major" ] || [ -z "$minor" ] || [ -z "$build" ]; then
        echo "无法从 $header 解析版本号" >&2
        exit 1
    fi
    printf 'v%s.%s.%s' "$major" "$minor" "$build"
}

VERSION="${CUSTOM_VERSION:-$(detect_version)}"
RELEASE_DIR="release/CrystalPlugins-${VERSION}"
CCMAKE_BIN="./CCMake/linux_amd64_bin/ccmake"

if [ ! -x "$CCMAKE_BIN" ]; then
    echo "错误: 未找到可执行文件 $CCMAKE_BIN" >&2
    exit 1
fi

# 若便携目录发生过迁移，自动修正 Buildroot Linux 工具链内部 sysroot 路径
if [ -x "toolchain/x86-64-glibc-stable/relocate-sdk.sh" ]; then
    ./toolchain/x86-64-glibc-stable/relocate-sdk.sh >/dev/null 2>&1 || true
fi

TARGETS=(
    "linux_amd64"
    "windows_amd64"
    "android_arm64"
    "android_arm32"
    "android_x86_64"
    "android_arm64_termux"
)

echo "=========================================="
echo " CrystalPlugins 多平台一站式发行构建"
echo " 版本: ${VERSION}"
echo " 输出: ${RELEASE_DIR}"
echo " 平台: ${TARGETS[*]}"
echo "=========================================="

# 确保每次发版均为干净的 release 全量编译结果
rm -rf out/cross release/CrystalPlugins-*

for target in "${TARGETS[@]}"; do
    mc_file="CCMake/build_files/cross/${target}.mc"
    echo ""
    echo ">>> [${target}] 交叉编译与发行归档..."
    if [ "$VERIFY_LINK" -eq 1 ]; then
        "$CCMAKE_BIN" \
            -c "$mc_file" \
            -f "CCMake/build_files/build.mk" \
            -D "build_mode=release"
    fi
    "$CCMAKE_BIN" \
        -c "$mc_file" \
        -f "CCMake/build_files/release.mk" \
        -D "build_mode=release" "release_dir=${RELEASE_DIR}"

    if [ ! -f "${RELEASE_DIR}/${target}_bin/libCrystalPlugins.a" ]; then
        echo "错误: [${target}] 发行产物生成失败（缺少 libCrystalPlugins.a）" >&2
        exit 1
    fi
done

echo ""
echo "=========================================="
echo " 发行包构建完成: ${RELEASE_DIR}"
echo "=========================================="
find "$RELEASE_DIR" -type f | sort | while read -r f; do
    size="$(wc -c < "$f" | tr -d ' ')"
    printf "  %-62s (%s bytes)\n" "$f" "$size"
done
