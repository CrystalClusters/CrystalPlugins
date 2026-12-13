@import func conv_to_obj from "utilities.mk";
@import func conv_to_include_flags from "utilities.mk";
@import func conv_to_lib_path_flags from "utilities.mk";
@import func get_build_flags from "utilities.mk";
@import func get_system_libs from "utilities.mk";
@import func get_shared_ld_flags from "utilities.mk";
@import func find_std_lib from "utilities.mk";

const string demo_host_src = "src/demo/demo.c";
const string demo_plugin_src = "src/demo/demo_plugin.c";
const string app_name = "CrystalDemo";

func build_demo_plugin(bool header_updated) -> void {
    string output = @{path.bin} + "demo_plugin.plg";
    if (!header_updated &&
        file_exists(output) &&
        !file_newer(demo_plugin_src, output)
    )
    {
        echo("演示插件无更新，跳过。");
        return;
    }

    list<string> include_flags = conv_to_include_flags(
        @{path.include} + {"src/demo"}
    );
    command(
        @{toolchain.cc},
        get_build_flags() +
        get_shared_ld_flags() +
        {"-shared", demo_plugin_src, "-o", output} +
        include_flags
    );
    echo("生成演示插件 -> %s。", output);
}

func build_demo(bool header_updated) -> void {
    echo("构建demo。");
    build_demo_plugin(header_updated);

    list<string> c_files = {demo_host_src};
    list<string> obj_files = conv_to_obj(c_files);
    list<string> include_flags = conv_to_include_flags(
        @{path.include} + {"src/demo"}
    );
    list<string> lib_path_flags = conv_to_lib_path_flags(@{path.lib_path});
    list<string> c_flags = get_build_flags();
    string core_lib = @{path.bin} + "libCrystalPlugins.a";
    string std_lib = find_std_lib();
    string output = @{path.bin} + app_name + @{app_suffix};
    bool update =
        header_updated ||
        !file_exists(output) ||
        file_newer(core_lib, output) ||
        file_newer(std_lib, output);

    if (!header_updated &&
        file_exists(obj_files[0]) &&
        !file_newer(c_files[0], obj_files[0])
    )
        echo("%s无更新，跳过。", c_files[0]);
    else
    {
        update = true;
        command(
            @{toolchain.cc},
            c_flags + {"-c", c_files[0], "-o", obj_files[0]}
            + include_flags
        );
        echo("%s -> %s", c_files[0], obj_files[0]);
    }

    if (update)
    {
        command(
            @{toolchain.cc},
            c_flags + {"-o", output} +
            obj_files + lib_path_flags +
            {
                "-lCrystalPlugins",
                "-Wl,--whole-archive",
                "-lCrystalStd",
                "-Wl,--no-whole-archive"
            } +
            get_system_libs()
        );
        echo("生成可执行文件 -> %s。", output);
    }
    else
        echo("跳过生成可执行文件 -> %s，无更新。", output);
}
