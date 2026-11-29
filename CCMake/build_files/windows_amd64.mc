// 专用于64位x86架构Windows平台的配置

@include "public.mc";

"app_suffix": ".exe";

"path": {
    "bin": "out/windows_amd64_bin/";
    "lib_path": [
        "depends/CrystalStd-v1.1.0/windows_amd64_bin"
    ];
};

"toolchain": {
    "cc": "toolchain/mingw64/bin/gcc.exe";
    "ld": "toolchain/mingw64/bin/ld.exe";
    "ar": "toolchain/mingw64/bin/ar.exe";
};