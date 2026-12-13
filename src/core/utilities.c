/*
 * @Author: Renascent Adore lizaterop@gmail.com
 * @Date: 2026-12
 * @LastEditors: Renascent Adore lizaterop@gmail.com
 * @LastEditTime: 2026-12
 * @Description: 工具函数，封装部分跨平台细节
 * Copyright (c) 2026 by lizaterop@gmail.com, All Rights Reserved.
 */

#include "crystal_plugin_inner.h"

/**
 * 解析插件路径
 * 若 path 已是绝对路径，则直接规范化返回，不再拼接 argv 目录。
 */
char* _cc_plg_resolve_path_(const char *path, const char *argv)
{
    if (!path || !*path) return NULL;

    char *back;
    CCINT32 length_path = 0, length_argv = 0;
    if (argv && !ccpath_is_absolute(path))
    {
        CCINT32 i = 0;
        while (argv[i] != '\0')  //用于截取到argv字符串的最后一个斜杠
        {
            #ifdef CC_WINDOWS
            if (argv[i] == '\\' || argv[i] == '/') length_argv = i + 1;
            #else
            if (argv[i] == '/') length_argv = i + 1;
            #endif
            i++;
        }
    }
    // 获取文件路径字符串长度
    while (path[length_path] != '\0') length_path++;
    // 准备拼接字符串，申请内存
    back = ccalloc(
        NULL,
        (CCUINT64)(length_argv + length_path + 1),
        CC_DBG_REL_TAG("插件路径", NULL)
    );
    if (!back) return NULL;
    for (CCINT32 p = 0; p < length_argv; p++)
    {
        #ifdef CC_WINDOWS
        if (argv[p] == '/') back[p] = '\\';
        else back[p] = argv[p];
        #else
        back[p] = argv[p];
        #endif
    }
    for (CCINT32 p = 0; p < length_path; p++)
    {
        #ifdef CC_WINDOWS  //不同平台的斜杠不同，要差异化处理
        if (path[p] == '/') back[p + length_argv] = '\\';
        else back[p + length_argv] = path[p];
        #else
        back[p + length_argv] = path[p];
        #endif
    }
    back[length_argv + length_path] = '\0';
    return back;
}

#ifdef CC_WINDOWS
#  define CC_GET_PROC_ADDRESS(lib, name) GetProcAddress(lib, name)
#else
#  define CC_GET_PROC_ADDRESS(lib, name) dlsym(lib, name)
#endif

typedef union plugin_symbol
{
    void *address;
    PLUGIN_INIT plugin_init;
    PLUGIN_CLEAR plugin_clear;
    PLUGIN_MOVE plugin_move;
} PLUGIN_SYMBOL;

CCINT32 _cc_plg_load_lib_(CCPLUGIN_RUNTIME runtime)
{
    PLUGIN_SYMBOL symbol;
    #ifdef CC_WINDOWS
    runtime->plugin_lib = LoadLibraryA(runtime->path);
    if (!runtime->plugin_lib) goto FailedtoLoadLib;
    #else
    runtime->plugin_lib = dlopen(runtime->path, RTLD_LAZY);
    if (!runtime->plugin_lib) goto FailedtoLoadLib;
    #endif
    // 加载必要接口
    symbol.address = (void *)CC_GET_PROC_ADDRESS(runtime->plugin_lib, "plugin_init");
    runtime->plugin_init = symbol.plugin_init;
    symbol.address = (void *)CC_GET_PROC_ADDRESS(runtime->plugin_lib, "plugin_clear");
    runtime->plugin_clear = symbol.plugin_clear;
    symbol.address = (void *)CC_GET_PROC_ADDRESS(runtime->plugin_lib, "plugin_move");
    runtime->plugin_move = symbol.plugin_move;
    if (!runtime->plugin_init)
    {
        color_print(
            CC_TEXT_COLOR(CC_CYAN, CC_DEFAULT)
            "未找到插件'%s'的初始化接口。\n",
            runtime->path
        );
        goto FailedtoLoadAPI;
    }
    if (!runtime->plugin_clear)
    {
        color_print(
            CC_TEXT_COLOR(CC_CYAN, CC_DEFAULT)
            "未找到插件'%s'的清理接口。\n",
            runtime->path
        );
        goto FailedtoLoadAPI;
    }
    return 0;
FailedtoLoadAPI:
    _cc_plg_clear_lib_(runtime);
FailedtoLoadLib:
    return 1;
}

void _cc_plg_clear_lib_(CCPLUGIN_RUNTIME runtime)
{
    #ifdef CC_WINDOWS
    FreeLibrary(runtime->plugin_lib);
    #else
    dlclose(runtime->plugin_lib);
    #endif
}
