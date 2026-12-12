@import func conv_to_obj from "utilities.mk";
@import func conv_to_include_flags from "utilities.mk";

const string core_src_path = "src/core";
const string core_lib_name = "CrystalPlugins";

func build_core(bool header_updated) -> void {
	echo("构建core。");
	// 获取文件
	list<string> c_files = find_files("*.c", {core_src_path});
	// 文件名转换
	list<string> obj_files = conv_to_obj(c_files);
	list<string> include_flags = conv_to_include_flags(@{path.include});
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
	// 静态库文件
	string lib_file = @{path.bin} + "lib" + core_lib_name + ".a";
	if (update)
	{
		// 静态库归档
		command(
			@{toolchain.ar},
			{"rcs", lib_file} + obj_files
		);
		echo("生成静态库 -> %s。", lib_file);
	}
	else
		echo("跳过生成静态库 -> %s，无更新。", lib_file);
}
