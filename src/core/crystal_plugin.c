/*
 * @Author: Renascent Adore lizaterop@gmail.com
 * @Date: 2026-11
 * @LastEditors: Renascent Adore lizaterop@gmail.com
 * @LastEditTime: 2026-12
 * @Description: 插件内核实现
 * Copyright (c) 2026 by lizaterop@gmail.com, All Rights Reserved. 
 */

#include "crystal_plugin_inner.h"

const static CCHOSTSERVICETABLE services = {
    .color_print = color_print,
    .ccalloc = ccalloc,
    .get_comment = get_comment,
    //
    .cc_atoi = cc_atoi,
    .cc_utf8_to_local = cc_utf8_to_local,
    .cc_local_to_utf8 = cc_local_to_utf8,
    .cc_md5 = cc_md5,
    .cc_crc32 = cc_crc32,
    .cc_wildcard = cc_wildcard,
    .cctime = cctime,
    .ccsleep = ccsleep,
    .ccdate = ccdate,
    //
    .cc_dyn_core_push = cc_dyn_core_push,
    .cc_dyn_core_pop = cc_dyn_core_pop,
    .cc_dyn_core_set = cc_dyn_core_set,
    .cc_dyn_core_get = cc_dyn_core_get,
    .cc_dyn_core_seek = cc_dyn_core_seek,
    .cc_dyn_core_bitin = cc_dyn_core_bitin,
    .cc_dyn_core_bitout = cc_dyn_core_bitout,
    .cc_rbt_core_insert = cc_rbt_core_insert,
    .cc_rbt_core_remove = cc_rbt_core_remove,
    .cc_rbt_core_get = cc_rbt_core_get,
    .cc_rbt_core_inorder_tranverse = cc_rbt_core_inorder_tranverse,
    //
    .ccfiles_create = ccfiles_create,
    .ccfiles_destroy = ccfiles_destroy,
    .ccfiles_chdir = ccfiles_chdir,
    .ccfiles_getcwd = ccfiles_getcwd,
    .ccfiles_getcur = ccfiles_getcur,
    .ccfiles_mount = ccfiles_mount,
    .ccfiles_unmount = ccfiles_unmount,
    .ccfiles_refresh = ccfiles_refresh,
    .ccfiles_open = ccfiles_open,
    .ccfiles_read = ccfiles_read,
    .ccfiles_write = ccfiles_write,
    .ccfiles_flush = ccfiles_flush,
    .ccfiles_stat = ccfiles_stat,
    .ccfiles_list = ccfiles_list,
    .ccfiles_find = ccfiles_find,
    .ccfiles_find_ex = ccfiles_find_ex,
    .ccfiles_realpath = ccfiles_realpath,
    .ccfiles_create_file = ccfiles_create_file,
    .ccfiles_create_dir = ccfiles_create_dir,
    .ccfiles_remove = ccfiles_remove,
    .ccfiles_remove_recursive = ccfiles_remove_recursive,
    .ccfiles_cp = ccfiles_cp,
    .ccfiles_mv = ccfiles_mv,
    .ccfiles_pack = ccfiles_pack,
    .ccfiles_unpack = ccfiles_unpack,
    .cchost_stat = cchost_stat,
    .cchost_read_all = cchost_read_all,
    .cchost_mkdirs = cchost_mkdirs,
    .cchost_remove = cchost_remove,
    .cchost_copy = cchost_copy,
    .cchost_move = cchost_move,
    .ccpath_is_absolute = ccpath_is_absolute,
    .ccpath_resolve = ccpath_resolve,
    .ccpath_parent = ccpath_parent,
    .ccpath_basename = ccpath_basename,
    .ccpath_join = ccpath_join,
    .ccpath_equal = ccpath_equal,
    //
    .ccnet_tcp_connect = ccnet_tcp_connect,
    .ccnet_tcp_listen = ccnet_tcp_listen,
    .ccnet_udp_open = ccnet_udp_open,
    .ccnet_addr_parse = ccnet_addr_parse,
    .ccnet_dns = ccnet_dns,
    .ccnet_addr_text = ccnet_addr_text,
    //
    .cc_create_lock = cc_create_lock,
    .cc_destroy_lock = cc_destroy_lock,
    .cc_lock = cc_lock,
    .cc_unlock = cc_unlock,
    .cc_thread_create = cc_thread_create,
    .cc_thread_status = cc_thread_status,
    .cc_thread_wait = cc_thread_wait,
};

struct cc_plugin{
    #ifdef CR_WINDOWS
    HMODULE plugin_lib;  //插件（动态库）的实际句柄
    #elif defined(CR_LINUX) || defined (CR_ANDROID)
    CRLVOID plugin_lib;  //插件（动态库）的实际句柄
    #endif

    _Atomic CCBOOL dying;  //卸载插件时需要将其置位
    //  更新计数时需要加锁
    #ifdef CC_WINDOWS
    CRITICAL_SECTION lock;
    #else
    pthread_mutex_t lock;
    #endif
    _Atomic CCUINT64 counter;  //api引用计数器，只有当计数器归零时可以热重载插件
    CCBOOL allow_reload;  //当此值为真时才允许热重载
    CCBOOL reload; //当此值为真时，中间人函数不得开启新的api调用
    char *path;  //用于存储插件在文件系统中的保存位置
    CCHOST_CTX context;
    // 插件须有的接口
    PLUGIN_INIT plugin_init;
    PLUGIN_CLEAR plugin_clear;
    PLUGIN_MOVE plugin_move;
};

CCPLUGIN CRPluginImport(const char *path, const char *argv_0, CCPLUGINDEPENDS *depends)
{
    return NULL;
}

CCINT32 CRPluginRelease(CCPLUGIN plugin)
{
    return 0;
}

CCPLUGININFO CRGetPluginInfo(CCPLUGIN plugin)
{
    CCPLUGININFO info = { 0 };
    return info;
}