@import func conv_to_obj from "utilities.mk";
@import func conv_to_include_flags from "utilities.mk";
@import func conv_to_lib_path_flags from "utilities.mk";
@import func conv_to_lib_flags from "utilities.mk";

const string demo_src_path = "src/player";
const string app_name = "CrystalPlayer";
const list<string> libs = {"CrystalStd", "CrystalPlugins"};

func build_demo(bool header_updated) -> void {
	echo("构建demo。");
	// 获取文件
	list<string> c_files = find_files("*.c", {demo_src_path});
	// 文件名转换
	list<string> obj_files = conv_to_obj(c_files);
	list<string> include_flags = conv_to_include_flags(@{path.include});
	list<string> lib_path_flags = conv_to_lib_path_flags(@{path.lib_path});
	list<string> lib_flags = conv_to_lib_flags(libs);
	// obj文件编译
	int count = len(obj_files);
	int i = 0;
	bool update = false;
	// 更新判定
	while (i < count)
	{
		// 增量编译判定
		if (!header_updated && file_exists(obj_files[i]) && !file_newer(c_files[i], obj_files[i]))
			echo("%s无更新，跳过。", c_files[i]);
		else
		{
			update = true;
			command(
				@{toolchain.cc},
				@{build_c_flags} + {"-c", c_files[i], "-o", obj_files[i]}
				+ include_flags
			);
			echo("%s -> %s", c_files[i], obj_files[i]);
		}
		i += 1;
	}
	if (update)
	{
		// 可执行程序编译
		command(
			@{toolchain.cc},
			@{build_c_flags} + {"-o", @{path.bin} + app_name + @{app_suffix}}
			+ obj_files + lib_path_flags + lib_flags
		);
		echo("生成可执行文件 -> %s。", @{path.bin} + app_name + @{app_suffix});
	}
	else
		echo("跳过生成可执行文件 -> %s，无更新。", @{path.bin} + app_name + @{app_suffix});
}
