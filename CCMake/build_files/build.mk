@import func build_core from "build_core.mk";
@import func build_demo from "build_demo.mk";

func check_config() -> bool {
    if (file_exists(@{toolchain.cc}))
        print("编译器：%s\n", @{toolchain.cc});
    else
    {
        error("未找到：%s，请检查toolchain文件夹是否完整。", @{toolchain.cc});
        return false;
    }
    if (file_exists(@{toolchain.ld}))
        print("链接器：%s\n", @{toolchain.ld});
    else
    {
        error("未找到：%s，请检查toolchain文件夹是否完整。", @{toolchain.ld});
        return false;
    }
    if (file_exists(@{toolchain.ar}))
        print("归档器：%s\n", @{toolchain.ar});
    else
    {
        error("未找到：%s，请检查toolchain文件夹是否完整。", @{toolchain.ar});
        return false;
    }
    print("编译缓冲目录：%s。\n", @{path.obj});
    print("二进制输出目录：%s。\n", @{path.bin});
    return true;
}

func folder_create() -> void {
    mkdir(@{path.obj});
    mkdir(@{path.bin});
}

func main() -> void {
    // 输出当前项目配置
    if (!check_config()) return;
    // 创建文件夹
    folder_create();
    // 编译插件内核
    build_core();
    // 编译演示
    build_demo();
}