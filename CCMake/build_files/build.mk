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

func fund_c_files() -> list<string> {
    return find_files("*.c", {"src"});
}

func main() -> void {
    // 输出当前项目配置
    print_config();
    // 检查创建文件夹
    folder_create();
    // 检索项目文件
    list<string> c_files = fund_c_files();
    // 文件名转换
    list<string> obj_files = {};
    info("C源文件：\n");
    for (string s in c_files)
    {
        string convert = patsubst("%.c", "%.o", s);
        convert = subst("/", "_", convert);
        obj_files += @{path.obj} + convert;
        info("%s\n", s);
    }
    info("obj文件：\n");
    for (string s in obj_files)
    {
        info("%s\n", s);
    }
    // 头文件检索目录
    list<string> include_flags = {};
    for (string i in @{path.include})
    {
        include_flags += "-I";
        include_flags += i;
    }
    // 库检索目录
    list<string> lib_path_flags = {};
    for (string L in @{path.lib_path})
    {
        lib_path_flags += "-L";
        lib_path_flags += L;
    }
    // 链接库
    list<string> libs_flags = {};
    for (string l in @{libs})
    {
        libs_flags += "-l";
        libs_flags += l;
    }
    // obj文件编译
    int count = len(obj_files);
    int i = 0;
    while (i < count)
    {
        command(@{toolchain.cc}, {"-c", "-fPIC", c_files[i], "-o", obj_files[i]} + include_flags);
        i += 1;
    }
    // 生成结果
    command(@{toolchain.cc}, {"-o", @{path.bin} + "demo"} + obj_files + lib_path_flags + libs_flags);
}