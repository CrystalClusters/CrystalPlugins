// 专用于64位ARM架构Android Termux终端原生环境的配置

@include "public.mc";

"target_name": "android_arm64_termux";
"build_c_flags": ["-fPIC", "-DCC_TERMUX"];
"shared_ld_flags": ["-Wl,-z,max-page-size=16384"];
"system_libs": ["-ldl", "-lm"];

"path": {
    "obj": "out/obj/android_arm64_termux/";
    "bin": "out/android_arm64_termux_bin/";
    "lib_path": [
        "depends/CrystalStd-v1.1.0/android_arm64_termux_bin",
        "depends/CrystalStd-v1.1.0/android_arm64_bin",
        "out/android_arm64_termux_bin"
    ];
};

"toolchain": {
    "cc": "/data/data/com.termux/files/usr/bin/clang";
    "ld": "/data/data/com.termux/files/usr/bin/ld.lld";
    "ar": "/data/data/com.termux/files/usr/bin/llvm-ar";
};
