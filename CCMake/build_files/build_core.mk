@import func conv_to_obj from "utilities.mk";
@import func conv_to_include_flags from "utilities.mk";
@import func conv_to_lib_path_flags from "utilities.mk";
@import func conv_to_lib_flags from "utilities.mk";

const string core_src_path = "src/core";
const string app_name = "CrystalPlayer";
const list<string> libs = {"CrystalPlugins"};

func build_core() -> void {
	echo("构建core。");
	// 获取文件
	list<string> c_files = find_files("*.c", {core_src_path});
	// 文件名转换
	list<string> obj_files = conv_to_obj(c_files);
	list<string> include_flags = conv_to_include_flags(@{path.include});
	list<string> lib_path_flags = conv_to_lib_path_flags(@{path.lib_path});
	list<string> lib_flags = conv_to_lib_flags(libs);
}