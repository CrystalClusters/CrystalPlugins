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

static CCINT32 _inner_init_plugin_(CCPLUGIN plugin, const char *argv_0)
{
    // 初始化版本号
    plugin->context.ver_major = CC_PLG_V_MAJOR;
    plugin->context.ver_minor = CC_PLG_V_MINOR;
    plugin->context.ver_build = CC_PLG_V_BUILD;
    // 初始化服务接口表
    plugin->context.services = services;
    // 保存可执行文件路径，供插件解析相对路径使用
    plugin->context.argv_0 = argv_0;
    CCINT32 back = plugin->plugin_init(&plugin->context);
    if (back) goto FailedtoInitPlugin;
    // 显式置位
    atomic_init(&plugin->dying, CCFALSE);
    plugin->reload = CCFALSE;
    return 0;
FailedtoInitPlugin:
    return 1;
}

static void _inner_clear_plugin_(CCPLUGIN plugin)
{
    plugin->plugin_clear();
}

CCPLUGIN cc_plugin_imoprt(const char *path, const char *argv_0, CCPLUGINDEPENDS *depends)
{
    CCPLUGIN plugin = ccalloc(NULL, sizeof(*plugin), CC_DBG_REL_TAG("插件", NULL));
    if (!plugin) return NULL;
    // 初始化插件内容
    char *back_str = NULL;
#ifdef CR_ANDROID
    append_string(&back_str, context._inner_get_internal_path_());
    append_string(&back_str, "/plugins/");
    append_string(&back_str, path);
#else
    back_str = concatenate_path(path, argv_0);
#endif
    if (!back_str)
    {
        color_print(CC_TEXT_COLOR(CC_RED, CC_DEFAULT) "插件路径生成失败。\n");
        goto FailedtoGenBackStr;
    }
    // 填入基本信息
    plugin->path = back_str;
    atomic_init(&plugin->dying, CCFALSE);
    atomic_init(&plugin->counter, 0);
    plugin->context.depends = depends;
    // 加载对应动态库，同时载入必要的接口（协议强制要求有的函数接口，没有就表明插件不合规范）
    if (_inner_load_lib_(plugin))
    {
        color_print(CC_TEXT_COLOR(CC_RED, CC_DEFAULT) "插件加载失败。\n");
        goto FailedtoLoadLib;
    }
    // 执行初始化
    if (_inner_init_plugin_(plugin, argv_0))
    {
        color_print(CC_TEXT_COLOR(CC_RED, CC_DEFAULT) "插件初始化失败。\n");
        goto FailedtoInitPlugin;
    }
    // 锁初始化
    plugin->lock = cc_create_lock();
    if (!plugin->lock)
    {
        color_print(CC_TEXT_COLOR(CC_RED, CC_DEFAULT) "插件内锁初始化失败。\n");
        goto FailedtoInitLock;
    }
    return plugin;
FailedtoInitLock:
    _inner_clear_plugin_(plugin);
FailedtoInitPlugin:
    _inner_clear_lib_(plugin);
FailedtoLoadLib:
    ccalloc(back_str, 0, NULL);
FailedtoGenBackStr:
    ccalloc(plugin, 0, NULL);
    return NULL;
}

CCINT32 cc_plugin_release(CCPLUGIN plugin)
{
    if (!plugin) return 1;

    cc_lock(plugin->lock);
    if (atomic_load_explicit(&plugin->dying, memory_order_acquire))
    {
        cc_unlock(plugin->lock);
        return 1;
    }
    atomic_store_explicit(&plugin->dying, CCTRUE, memory_order_release);
    cc_unlock(plugin->lock);

    CCUINT64 wait_ms = 0;
    while (1)
    {
        CCUINT64 counter = atomic_load_explicit(&plugin->counter, memory_order_acquire);
        if (counter == 0) break;
        ccsleep(10000);
        wait_ms += 10;
        if (wait_ms % 1000 == 0)
        color_print(
            CC_TEXT_COLOR(CC_CYAN, CC_DEFAULT) "插件释放等待时间过长：%s，引用计数：%llu。\n",
            plugin->path, counter
        );
    }
    // 真正的清理
    plugin->plugin_clear();
    _inner_clear_lib_(plugin);
    cc_destroy_lock(plugin->lock);
    ccalloc(plugin->path, 0, NULL);
    ccalloc(plugin, 0, NULL);
    return 0;
}

CCPLUGININFO cc_plugin_info(CCPLUGIN plugin)
{
    CCPLUGININFO info = {
        .plugin_ver_major = 0,
        .plugin_ver_minor = 0,
        .plugin_ver_build = 0,
        .plugin_name = "Unknown Plugin",
    };
    if (!plugin) return info;
    cc_lock(plugin->lock);
    if (!atomic_load_explicit(&plugin->dying, memory_order_acquire))
        info = plugin->context.inf;
    cc_unlock(plugin->lock);
    return info;
}

// 中间人函数
CCINT32 CRTrampolineDispatch(CCPLUGIN plugin, CCUINT32 group_index, CCUINT32 api_index, void *trampoline_context)
{
    if (!plugin) return 1;

    cc_lock(plugin->lock);
    if (atomic_load_explicit(&plugin->dying, memory_order_acquire) || plugin->reload)
        goto PluginUnavailable;
    if (!plugin->context.api_groups ||
        group_index >= plugin->context.api_group_count)
    {
        color_print(CC_TEXT_COLOR(CC_CYAN, CC_DEFAULT) "插件中间人函数：组索引超出范围。\n");
        goto OutOfRange;
    }
    CCAPIGROUP *group = &plugin->context.api_groups[group_index];
    if (!group->apis || api_index >= group->api_count)
    {
        color_print(CC_TEXT_COLOR(CC_CYAN, CC_DEFAULT) "插件中间人函数：接口索引超出范围。\n");
        goto OutOfRange;
    }
    if (!group->apis[api_index].api) goto OutOfRange;

    atomic_fetch_add_explicit(&plugin->counter, 1, memory_order_relaxed);
    cc_unlock(plugin->lock);
    // 实际调用
    CCINT32 back = group->apis[api_index].api(trampoline_context);
    atomic_fetch_sub_explicit(&plugin->counter, 1, memory_order_release);

    return back;
OutOfRange:
PluginUnavailable:
    cc_unlock(plugin->lock);
    return 1;
}
