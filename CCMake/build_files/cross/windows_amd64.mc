// Linux 宿主机交叉编译 Windows amd64 平台配置（便携 UCRT 工具链）

@include "../public.mc";

"app_suffix": ".exe";
"target_name": "windows_amd64";

// 文字使用GBK字符编码
"build_c_flags": ["-fPIC", "-fexec-charset=GBK"];
"system_libs": ["-lws2_32", "-liphlpapi"];

"path": {
    "obj": "out/cross/obj/windows_amd64/";
    "bin": "out/cross/windows_amd64_bin/";
    "lib_path": [
        "depends/CrystalStd-v1.1.0/windows_amd64_bin",
        "out/cross/windows_amd64_bin"
    ];
};

"toolchain": {
    "cc": "toolchain/mingw-gcc-cross/bin/x86_64-w64-mingw32-ucrt-gcc";
    "ld": "toolchain/mingw-gcc-cross/bin/x86_64-w64-mingw32-ucrt-ld";
    "ar": "toolchain/mingw-gcc-cross/bin/x86_64-w64-mingw32-ucrt-ar";
};
