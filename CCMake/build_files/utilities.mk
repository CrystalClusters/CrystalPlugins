func conv_to_obj(list<string> c_files) -> list<string> {
    list<string> obj_files = {};
    for (string s in c_files)
    {
        string convert = patsubst("%.c", "%.o", s);
        convert = subst("/", "_", convert);
        obj_files += @{path.obj} + convert;
    }
    return obj_files;
}

func conv_to_include_flags(list<string> includes) -> list<string> {
    list<string> include_flags = {};
    for (string i in includes)
    {
        include_flags += "-I";
        include_flags += i;
    }
    return include_flags;
}

func conv_to_lib_path_flags(list<string> lib_paths) -> list<string> {
    list<string> lib_path_flags = {};
    for (string L in lib_paths)
    {
        lib_path_flags += "-L";
        lib_path_flags += L;
    }
    return lib_path_flags;
}

func conv_to_lib_flags(list<string> libs) -> list<string> {
    list<string> lib_flags = {};
    for (string l in libs)
    {
        lib_flags += "-l";
        lib_flags += l;
    }
    return lib_flags;
}

func get_build_flags() -> list<string> {
    list<string> mode_flags = {"-O0", "-g3", "-Wall", "-Wextra"};
    if (@{build_mode} == "release")
        mode_flags = {"-O2", "-DNDEBUG", "-DCC_RELEASE", "-Wall", "-Wextra", "-Werror"};
    return @{build_c_flags} + mode_flags;
}

func get_system_libs() -> list<string> {
    return @{system_libs};
}

func get_shared_ld_flags() -> list<string> {
    return @{shared_ld_flags};
}

func find_std_lib() -> string {
    for (string dir in @{path.lib_path})
    {
        string candidate = dir + "/libCrystalStd.a";
        if (file_exists(candidate))
            return candidate;
    }
    return @{path.lib_path[0]} + "/libCrystalStd.a";
}
