@import func conv_to_obj from "utilities.mk";
@import func conv_to_include_flags from "utilities.mk";
@import func get_build_flags from "utilities.mk";

const string core_src_path = "src/core";
const string core_lib_name = "CrystalPlugins";

func build_core(bool header_updated) -> void {
    echo("构建core。");
    list<string> c_files = find_files("*.c", {core_src_path});
    list<string> obj_files = conv_to_obj(c_files);
    list<string> include_flags = conv_to_include_flags(@{path.include});
    list<string> c_flags = get_build_flags();
    int count = len(obj_files);
    int i = 0;
    bool update = false;
    while (i < count)
    {
        if (!header_updated && file_exists(obj_files[i]) && !file_newer(c_files[i], obj_files[i]))
            echo("%s无更新，跳过。", c_files[i]);
        else
        {
            update = true;
            command(
                @{toolchain.cc},
                c_flags + {"-c", c_files[i], "-o", obj_files[i]}
                + include_flags
            );
            echo("%s -> %s", c_files[i], obj_files[i]);
        }
        i += 1;
    }
    string lib_file = @{path.bin} + "lib" + core_lib_name + ".a";
    if (update || !file_exists(lib_file))
    {
        command(
            @{toolchain.ar},
            {"rcs", lib_file} + obj_files
        );
        echo("生成静态库 -> %s。", lib_file);
    }
    else
        echo("跳过生成静态库 -> %s，无更新。", lib_file);
}
