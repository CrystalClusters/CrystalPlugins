func print_config() -> void {
    print("编译缓冲目录：%s\n", @{path.obj});
    print("二进制输出目录：%s\n", @{path.bin});
    print("编译器：%s\n", @{toolchain.cc});
    print("链接器：%s\n", @{toolchain.ld});
    print("归档器：%s\n", @{toolchain.ar});
}

func folder_create() -> void {
    mkdir("out/obj");
    mkdir("out/bin");
}

func main() -> void {
    // 输出当前项目配置
    print_config();
    // 检查创建文件夹
    folder_create();
    // 检索项目文件
    // 
    command(@{toolchain.cc}, {"-v"});
}