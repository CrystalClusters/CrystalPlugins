@import func build_core from "build_core.mk";
@import func conv_to_obj from "utilities.mk";

func check_release_config() -> bool {
    if (file_exists(@{toolchain.cc}))
        print("编译器：%s\n", @{toolchain.cc});
    else
    {
        error("未找到：%s，请检查toolchain文件夹是否完整。", @{toolchain.cc});
        return false;
    }
    if (file_exists(@{toolchain.ar}))
        print("归档器：%s\n", @{toolchain.ar});
    else
    {
        error("未找到：%s，请检查toolchain文件夹是否完整。", @{toolchain.ar});
        return false;
    }
    if (@{target_name} == "")
    {
        error("未指定 target_name，请检查平台 .mc 配置文件。");
        return false;
    }
    print("目标平台：%s\n", @{target_name});
    print("构建模式：%s\n", @{build_mode});
    print("发行目录：%s\n", @{release_dir});
    return true;
}

func check_core_header_updated() -> bool {
    list<string> header_files = find_files(
        "*.h",
        @{path.include} + {"src/core"}
    );
    list<string> c_files = find_files("*.c", {"src/core"});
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

func sync_file(string src, string dst) -> void {
    if (!file_exists(dst) || file_newer(src, dst))
    {
        if (file_exists(dst))
            remove(dst);
        copy(src, dst);
        echo("归档发行文件 -> %s", dst);
    }
}

func stage_release() -> void {
    string rel_root = @{release_dir};
    string rel_inc = rel_root + "/include";
    string rel_docs = rel_root + "/docs";
    string rel_bin = rel_root + "/" + @{target_name} + "_bin";

    mkdir(rel_root);
    mkdir(rel_inc);
    mkdir(rel_docs);
    mkdir(rel_bin);

    // 1. 对外公共头文件
    list<string> pub_headers = find_files("*.h", {"include"});
    for (string h in pub_headers)
    {
        sync_file(h, rel_inc + "/" + basename(h));
    }

    // 2. 当前平台插件加载器静态库
    string built_lib = @{path.bin} + "libCrystalPlugins.a";
    sync_file(built_lib, rel_bin + "/libCrystalPlugins.a");

    // 3. 开发者协议规范与许可证（不含测试产物与测试文档）
    if (file_exists("docs/水晶簇插件协议.md"))
        sync_file("docs/水晶簇插件协议.md", rel_docs + "/水晶簇插件协议.md");
    if (file_exists("LICENSE"))
        sync_file("LICENSE", rel_root + "/LICENSE");
    if (file_exists("CHANGELOG.md"))
        sync_file("CHANGELOG.md", rel_root + "/CHANGELOG.md");
}

func main() -> void {
    if (!check_release_config()) return;

    mkdir(@{path.obj});
    mkdir(@{path.bin});

    bool header_updated = check_core_header_updated();
    if (header_updated)
        echo("检测到头文件更新，重新编译内核源文件。");

    // 仅构建核心静态库并归档开发所需文件
    build_core(header_updated);
    stage_release();
}
