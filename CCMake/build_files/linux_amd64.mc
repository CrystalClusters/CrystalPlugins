// 专用于64位x86架构Linux平台的配置

@include "public.mc";

"target_name": "linux_amd64";

"path": {
    "bin": "out/linux_amd64_bin/";
    "lib_path": [
        "depends/CrystalStd-v1.1.0/linux_amd64_bin",
        "out/linux_amd64_bin"
    ];
};

"toolchain": {
    "cc": "toolchain/x86-64-glibc-stable/bin/x86_64-linux-gcc";
    "ld": "toolchain/x86-64-glibc-stable/bin/x86_64-linux-ld";
    "ar": "toolchain/x86-64-glibc-stable/bin/x86_64-linux-ar";
};
