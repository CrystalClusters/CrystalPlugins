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

struct cc_plugin{
#ifdef CC_WINDOWS
    HMODULE plugin_lib;  //插件（动态库）的实际句柄
#else
    CRLVOID plugin_lib;  //插件（动态库）的实际句柄
#endif

    _Atomic CCBOOL dying;  //卸载插件时需要将其置
    _Atomic CCUINT64 counter;  //api引用计数器，只有当计数器归零时可以热重载插件
    CCBOOL allow_reload;  //当此值为真时才允许热重载
    CCBOOL reload; //当此值为真时，中间人函数不得开启新的api调用
    char *path;  //用于存储插件在文件系统中的保存位置
    CCLock lock;  //必要的时候通过锁阻断新的API调用（热重载）
    CCHOST_CTX context;
    // 插件须有的接口
    PLUGIN_INIT plugin_init;
    PLUGIN_CLEAR plugin_clear;
    PLUGIN_MOVE plugin_move;
};

/**
 * 用于追加字符串
 */
CCINT32 append_string(char **src, const char *append);
/**
 * 用于拼接路径
 */
char* concatenate_path(const char *path, const char *argv);

CCINT32 _inner_load_lib_(CCPLUGIN plugin);
void _inner_clear_lib_(CCPLUGIN plugin);

#endif