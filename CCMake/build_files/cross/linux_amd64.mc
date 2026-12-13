// Linux 宿主机交叉/便携编译 Linux amd64 平台配置

@include "../public.mc";

"target_name": "linux_amd64";

"path": {
    "obj": "out/cross/obj/linux_amd64/";
    "bin": "out/cross/linux_amd64_bin/";
    "lib_path": [
        "depends/CrystalStd-v1.1.1/linux_amd64_bin",
        "out/cross/linux_amd64_bin"
    ];
};

"toolchain": {
    "cc": "toolchain/x86-64-glibc-stable/bin/x86_64-linux-gcc";
    "ld": "toolchain/x86-64-glibc-stable/bin/x86_64-linux-ld";
    "ar": "toolchain/x86-64-glibc-stable/bin/x86_64-linux-ar";
};
