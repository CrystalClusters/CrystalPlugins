@import func build_core from "build_core.mk";
@import func build_demo from "build_demo.mk";

func print_config() -> void {
    print("编译缓冲目录：%s\n", @{path.obj});
    print("二进制输出目录：%s\n", @{path.bin});
    print("编译器：%s\n", @{toolchain.cc});
    print("链接器：%s\n", @{toolchain.ld});
    print("归档器：%s\n", @{toolchain.ar});
}

func folder_create() -> void {
    mkdir(@{path.obj});
    mkdir(@{path.bin});
}

func main() -> void {
    // 输出当前项目配置
    print_config();
    // 创建文件夹
    folder_create();
    // 编译插件内核
    build_core();
    // 编译演示
    build_demo();
}