@import func conv_to_obj from "../utilities.mk";
@import func conv_to_include_flags from "../utilities.mk";
@import func conv_to_lib_path_flags from "../utilities.mk";
@import func get_build_flags from "../utilities.mk";
@import func get_system_libs from "../utilities.mk";
@import func get_shared_ld_flags from "../utilities.mk";
@import func find_std_lib from "../utilities.mk";

const string protocol_test_source = "src/test/plugins/protocol_plugin.c";
const string protocol_test_plugin_dir = @{path.bin} + "test_plugins/";
const string protocol_test_name = "CrystalPluginsTest";

func build_protocol_plugin(
    string name,
    list<string> defines,
    bool header_updated
) -> void
{
    string output = protocol_test_plugin_dir + name + ".plg";
    if (!header_updated &&
        file_exists(output) &&
        !file_newer(protocol_test_source, output)
    )
    {
        echo("测试插件%s无更新，跳过。", name);
        return;
    }

    list<string> include_flags = conv_to_include_flags(
        @{path.include} + {"src/test/support"}
    );
    command(
        @{toolchain.cc},
        get_build_flags() +
        get_shared_ld_flags() +
        {"-shared", protocol_test_source, "-o", output} +
        defines + include_flags
    );
    echo("生成测试插件 -> %s", output);
}

func build_protocol_test_runner(bool header_updated) -> void
{
    list<string> source_roots = {
        "src/test/runner",
        "src/test/cases",
        "src/test/support"
    };
    list<string> c_files = find_files("*.c", source_roots);
    list<string> obj_files = conv_to_obj(c_files);
    list<string> include_flags = conv_to_include_flags(
        @{path.include} + {
            "src/test/runner",
            "src/test/support"
        }
    );
    list<string> lib_path_flags = conv_to_lib_path_flags(@{path.lib_path});
    list<string> c_flags = get_build_flags();
    string core_lib = @{path.bin} + "libCrystalPlugins.a";
    string std_lib = find_std_lib();
    string output = @{path.bin} + protocol_test_name + @{app_suffix};
    bool update =
        header_updated ||
        !file_exists(output) ||
        file_newer(core_lib, output) ||
        file_newer(std_lib, output);

    int i = 0;
    while (i < len(obj_files))
    {
        if (!header_updated &&
            file_exists(obj_files[i]) &&
            !file_newer(c_files[i], obj_files[i])
        )
        {
            echo("%s无更新，跳过。", c_files[i]);
            i += 1;
            continue;
        }

        update = true;
        command(
            @{toolchain.cc},
            c_flags +
            {"-c", c_files[i], "-o", obj_files[i]} +
            include_flags
        );
        echo("%s -> %s", c_files[i], obj_files[i]);
        i += 1;
    }

    if (!update)
    {
        echo("跳过生成测试程序 -> %s，无更新。", output);
        return;
    }

    command(
        @{toolchain.cc},
        c_flags +
        {"-o", output} +
        obj_files + lib_path_flags +
        {
            "-lCrystalPlugins",
            "-Wl,--whole-archive",
            "-lCrystalStd",
            "-Wl,--no-whole-archive"
        } +
        get_system_libs()
    );
    echo("生成测试程序 -> %s", output);
}

func build_test(bool header_updated) -> void
{
    echo("构建协议测试。");
    mkdir(protocol_test_plugin_dir);

    build_protocol_plugin(
        "lifecycle_v1", {"-DTEST_PLUGIN_VERSION=1"}, header_updated
    );
    build_protocol_plugin(
        "lifecycle_v2", {"-DTEST_PLUGIN_VERSION=2"}, header_updated
    );
    build_protocol_plugin(
        "future_v9", {"-DTEST_PLUGIN_VERSION=9"}, header_updated
    );
    build_protocol_plugin(
        "restricted",
        {"-DTEST_PLUGIN_VERSION=3", "-DTEST_GROUP_PROP=1"},
        header_updated
    );
    build_protocol_plugin(
        "no_move",
        {"-DTEST_PLUGIN_VERSION=4", "-DTEST_HAS_MOVE=0"},
        header_updated
    );
    build_protocol_plugin(
        "move_fail",
        {"-DTEST_PLUGIN_VERSION=5", "-DTEST_MOVE_FAIL=1"},
        header_updated
    );
    build_protocol_plugin(
        "missing_clear",
        {"-DTEST_PLUGIN_VERSION=6", "-DTEST_HAS_CLEAR=0"},
        header_updated
    );
    build_protocol_plugin(
        "invalid_api",
        {"-DTEST_PLUGIN_VERSION=7", "-DTEST_INVALID_API=1"},
        header_updated
    );
    build_protocol_plugin(
        "dependent",
        {"-DTEST_PLUGIN_VERSION=8", "-DTEST_DEPENDENT=1"},
        header_updated
    );

    build_protocol_test_runner(header_updated);
}
