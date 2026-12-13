// Linux 宿主机交叉编译 Android x86_64 (NDK APP / 模拟器) 平台配置

@include "../public.mc";

"target_name": "android_x86_64";
"shared_ld_flags": ["-Wl,-z,max-page-size=16384"];
"system_libs": ["-ldl", "-lm", "-llog"];

"path": {
    "obj": "out/cross/obj/android_x86_64/";
    "bin": "out/cross/android_x86_64_bin/";
    "lib_path": [
        "depends/CrystalStd-v1.1.1/android_x86_64_bin",
        "out/cross/android_x86_64_bin"
    ];
};

"toolchain": {
    "cc": "toolchain/android-ndk-llvm/bin/x86_64-linux-android24-clang";
    "ld": "toolchain/android-ndk-llvm/bin/ld.lld";
    "ar": "toolchain/android-ndk-llvm/bin/llvm-ar";
};
