// 专用于64位x86架构Windows平台的配置

@include "public.mc";

"target_name": "windows_amd64";
"app_suffix": ".exe";

// 文字使用GBK字符编码
"build_c_flags": ["-fPIC", "-fexec-charset=GBK"];
"system_libs": ["-lws2_32", "-liphlpapi"];

"path": {
    "bin": "out/windows_amd64_bin/";
    "lib_path": [
        "depends/CrystalStd-v1.1.0/windows_amd64_bin",
        "out/windows_amd64_bin"
    ];
};

"toolchain": {
    "cc": "toolchain/mingw64/bin/gcc.exe";
    "ld": "toolchain/mingw64/bin/ld.exe";
    "ar": "toolchain/mingw64/bin/ar.exe";
};