@import func conv_to_obj from "utilities.mk";
@import func conv_to_include_flags from "utilities.mk";
@import func conv_to_lib_path_flags from "utilities.mk";
@import func conv_to_lib_flags from "utilities.mk";

const string demo_src_path = "src/player";
const string app_name = "CrystalPlayer";
const list<string> libs = {"CrystalStd"};

func build_demo() -> void {
	echo("构建demo");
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
	while (i < count)
	{
		command(
			@{toolchain.cc},
			{"-c", "-fPIC", c_files[i], "-o", obj_files[i]}
			+ include_flags
		);
		echo("%s -> %s", c_files[i], obj_files[i]);
		i += 1;
	}
	// 启动器编译
	command(
		@{toolchain.cc},
		{"-o", @{path.bin} + app_name + @{app_suffix}}
		+ obj_files + lib_path_flags + lib_flags
	);
	echo("生成可执行文件 -> %s", @{path.bin} + app_name + @{app_suffix});
}