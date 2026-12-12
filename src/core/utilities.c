/*
 * @Author: Renascent Adore lizaterop@gmail.com
 * @Date: 2026-12
 * @LastEditors: Renascent Adore lizaterop@gmail.com
 * @LastEditTime: 2026-12
 * @Description: 工具函数，封装部分跨平台细节
 * Copyright (c) 2026 by lizaterop@gmail.com, All Rights Reserved.
 */

#include "crystal_plugin_inner.h"

CCINT32 append_string(char **src, const char *append)
{
    // 参数检查
    // 如果append为NULL，视为无效字符串
    if (!src || !append)
        return 1;

    CCUINT32 src_len = 0;
    CCUINT32 append_len = 0;

    // 计算后字符串长度
    while (append[append_len] != '\0') append_len++;
    // 处理前字符串指针为NULL的情况（降级为strcpy）
    if (!*src)
    {
        // 分配新内存
        char *new_str = ccalloc(
            NULL, append_len + 1, CC_DBG_REL_TAG("追加字符串", NULL)
        );
        if (!new_str)
        {
            color_print(CC_TEXT_COLOR(CC_RED, CC_DEFAULT) "append_string: 内存分配失败_1");
            return 2;
        }

        // 复制后字符串
        for (CCUINT32 i = 0; i < append_len; i++)
            new_str[i] = append[i];
        new_str[append_len] = '\0';

        // 更新指针
        *src = new_str;
        return 0;
    }

    // 计算前字符串长度
    while ((*src)[src_len] != '\0') src_len++;
    // 分配新内存
    char *new_str = ccalloc(
        NULL, src_len + append_len + 1, CC_DBG_REL_TAG("追加字符串", NULL)
    );
    if (!new_str)
    {
        color_print(CC_TEXT_COLOR(CC_RED, CC_DEFAULT) "append_string: 内存分配失败_2");
        return 2;
    }

    // 复制原字符串
    for (CCUINT32 i = 0; i < src_len; i++)
        new_str[i] = (*src)[i];
    // 追加新字符串
    for (CCUINT32 i = 0; i < append_len; i++)
        new_str[src_len + i] = append[i];
    // 添加终止符
    new_str[src_len + append_len] = '\0';

    // 释放旧内存并更新指针
    ccalloc(*src, 0, NULL);
    *src = new_str;

    return 0;
}

/**
 * 用于拼接路径
 */
char* concatenate_path(const char *path, const char *argv)
{
    char *back;
    CCINT32 length_path = 0, length_argv = 0;
    CCINT32 i = 0;
    while (argv[i] != '\0')  //用于截取到argv字符串的最后一个斜杠
    {
        #ifdef CC_WINDOWS
        if (argv[i] == '\\') length_argv = i + 1;
        #else
        if (argv[i] == '/') length_argv = i + 1;
        #endif
        i++;
    }
    // 获取文件路径字符串长度
    while (path[length_path] != '\0') length_path++;
    // 准备拼接字符串，申请内存
    back = ccalloc(NULL, length_argv + length_path + 1, CC_DBG_REL_TAG("插件路径", NULL));
    if (!back) return NULL;
    for (CCINT32 p = 0; p < length_argv; p++)
        back[p] = argv[p];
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

CCINT32 _inner_load_lib_(CCPLUGIN_RUNTIME runtime)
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
    _inner_clear_lib_(runtime);
FailedtoLoadLib:
    return 1;
}

void _inner_clear_lib_(CCPLUGIN_RUNTIME runtime)
{
    #ifdef CC_WINDOWS
    FreeLibrary(runtime->plugin_lib);
    #else
    dlclose(runtime->plugin_lib);
    #endif
}
