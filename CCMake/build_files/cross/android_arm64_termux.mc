// Linux 宿主机交叉编译 Android arm64 (Termux 终端兼容后缀) 平台配置

@include "../public.mc";

"target_name": "android_arm64_termux";
"build_c_flags": ["-fPIC", "-DCC_TERMUX"];
"shared_ld_flags": ["-Wl,-z,max-page-size=16384"];
"system_libs": ["-ldl", "-lm"];

"path": {
    "obj": "out/cross/obj/android_arm64_termux/";
    "bin": "out/cross/android_arm64_termux_bin/";
    "lib_path": [
        "depends/CrystalStd-v1.1.0/android_arm64_termux_bin",
        "depends/CrystalStd-v1.1.0/android_arm64_bin",
        "out/cross/android_arm64_termux_bin"
    ];
};

"toolchain": {
    "cc": "toolchain/android-ndk-llvm/bin/aarch64-linux-android24-clang";
    "ld": "toolchain/android-ndk-llvm/bin/ld.lld";
    "ar": "toolchain/android-ndk-llvm/bin/llvm-ar";
};
