// Linux 宿主机交叉编译 Android arm32 (armeabi-v7a, NDK APP) 平台配置

@include "../public.mc";

"target_name": "android_arm32";
"system_libs": ["-ldl", "-lm", "-llog"];

"path": {
    "obj": "out/cross/obj/android_arm32/";
    "bin": "out/cross/android_arm32_bin/";
    "lib_path": [
        "depends/CrystalStd-v1.1.1/android_arm32_bin",
        "out/cross/android_arm32_bin"
    ];
};

"toolchain": {
    "cc": "toolchain/android-ndk-llvm/bin/armv7a-linux-androideabi24-clang";
    "ld": "toolchain/android-ndk-llvm/bin/ld.lld";
    "ar": "toolchain/android-ndk-llvm/bin/llvm-ar";
};
