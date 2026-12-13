@import func build_core from "build_core.mk";
@import func build_demo from "build_demo.mk";
@import func build_test from "test/build_test.mk";
@import func conv_to_obj from "utilities.mk";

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
    print("构建模式：%s\n", @{build_mode});
    print("编译缓冲目录：%s。\n", @{path.obj});
    print("二进制输出目录：%s。\n", @{path.bin});
    return true;
}

func folder_create() -> void {
    mkdir(@{path.obj});
    mkdir(@{path.bin});
}

func check_header_updated() -> bool {
    list<string> header_files = find_files(
        "*.h",
        @{path.include} + {"src"}
    );
    list<string> c_files = find_files("*.c", {"src/core"})
        + find_files("*.c", {"src/demo"})
        + find_files("*.c", {"src/test/runner", "src/test/cases", "src/test/support"});
    list<string> obj_files = conv_to_obj(c_files);
    for (string header in header_files)
    {
        for (string obj in obj_files)
        {
            if (file_exists(obj) && file_newer(header, obj))
                return true;
        }
    }
    return false;
}

func main() -> void {
    // 输出当前项目配置
    if (!check_config()) return;
    // 创建文件夹
    folder_create();
    // 任一有效头文件比目标文件新时，全部源文件重新编译
    bool header_updated = check_header_updated();
    if (header_updated)
        echo("检测到头文件更新，重新编译全部源文件。");
    // 编译插件内核
    build_core(header_updated);
    // 编译协议测试
    build_test(header_updated);
    // 编译演示
    build_demo(header_updated);
}
