/*
 * @Author: Renascent Adore lizaterop@gmail.com
 * @Date: 2026-11
 * @LastEditors: Renascent Adore lizaterop@gmail.com
 * @LastEditTime: 2026-12
 * @Description:
 * Copyright (c) 2026 by lizaterop@gmail.com, All Rights Reserved.
 */

#ifndef _INCLUDE_CRYSTAL_PLUGIN_INNER_H_
#define _INCLUDE_CRYSTAL_PLUGIN_INNER_H_

#include <crystal_plugins.h>
#include <stdatomic.h>

#ifdef CC_WINDOWS
#include <windows.h>
#else
#include <unistd.h>
#include <dlfcn.h>
#endif

typedef struct cc_plugin_runtime *CCPLUGIN_RUNTIME;
struct cc_plugin_runtime
{
#ifdef CC_WINDOWS
    HMODULE plugin_lib;  //插件（动态库）的实际句柄
#else
    void *plugin_lib;  //插件（动态库）的实际句柄
#endif

    char *path;  //用于存储插件在文件系统中的保存位置
    CCHOST_CTX context;
    PLUGIN_INIT plugin_init;
    PLUGIN_CLEAR plugin_clear;
    PLUGIN_MOVE plugin_move;
};

struct cc_plugin
{
    _Atomic CCBOOL dying;  //插件释放开始标志
    _Atomic CCUINT64 counter;  //当前活动的插件接口调用数
    CCBOOL reload;  //热重载期间阻止新的接口调用
    CCLock lock;  //保护状态迁移和运行时指针
    CCPLUGIN *depends_items;  //深拷贝的依赖句柄数组
    CCPLUGINDEPENDS depends_storage;  //托管的依赖列表快照
    CCBOOL has_depends;  //是否持有依赖列表快照
    CCPLUGIN_RUNTIME runtime;  //当前可替换的插件运行时
};

/**
 * 解析插件路径（支持绝对路径与相对路径）
 */
char* _cc_plg_resolve_path_(const char *path, const char *argv);

CCINT32 _cc_plg_load_lib_(CCPLUGIN_RUNTIME runtime);
void _cc_plg_clear_lib_(CCPLUGIN_RUNTIME runtime);

#endif
