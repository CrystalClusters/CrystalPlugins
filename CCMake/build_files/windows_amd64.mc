// 专用于64位x86架构Windows平台的配置

@include "public.mc";

"path": {
    "bin": "out/windows_amd64_bin/";
};

"toolchain": {
    "cc": "toolchain/mingw64/bin/gcc.exe";
    "ld": "toolchain/mingw64/bin/ld.exe";
    "ar": "toolchain/mingw64/bin/ar.exe";
};