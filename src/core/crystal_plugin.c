/*
 * @Author: Renascent Adore lizaterop@gmail.com
 * @Date: 2026-11
 * @LastEditors: Renascent Adore lizaterop@gmail.com
 * @LastEditTime: 2026-12
 * @Description: 插件内核实现
 * Copyright (c) 2026 by lizaterop@gmail.com, All Rights Reserved.
 */

#include "crystal_plugin_inner.h"

static const CCHOSTSERVICETABLE services = {
    .plugin = {
        .import = cc_plugin_import,
        .release = cc_plugin_release,
        .info = cc_plugin_info,
        .reload = cc_plugin_reload,
        .dispatch = cc_plugin_dispatch
    },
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

static CCPLUGIN _inner_create_handle_(const CCPLUGINDEPENDS *depends)
{
    if (depends && depends->depends_count > 0 && !depends->depends)
        return NULL;

    CCPLUGIN plugin = ccalloc(
        NULL, sizeof(*plugin), CC_DBG_REL_TAG("插件句柄", NULL)
    );
    if (!plugin) return NULL;
    *plugin = (struct cc_plugin){ 0 };

    if (depends)
    {
        if (depends->depends_count > 0)
        {
            plugin->depends_items = ccalloc(
                NULL,
                sizeof(CCPLUGIN) * depends->depends_count,
                CC_DBG_REL_TAG("插件依赖列表", NULL)
            );
            if (!plugin->depends_items)
            {
                ccalloc(plugin, 0, NULL);
                return NULL;
            }
            for (CCUINT32 i = 0; i < depends->depends_count; i++)
                plugin->depends_items[i] = depends->depends[i];
        }
        plugin->depends_storage.depends_count = depends->depends_count;
        plugin->depends_storage.depends = plugin->depends_items;
        plugin->has_depends = CCTRUE;
    }

    atomic_init(&plugin->dying, CCFALSE);
    atomic_init(&plugin->counter, 0);
    plugin->lock = cc_create_lock();
    if (!plugin->lock)
    {
        if (plugin->depends_items)
            ccalloc(plugin->depends_items, 0, NULL);
        ccalloc(plugin, 0, NULL);
        return NULL;
    }
    return plugin;
}

static void _inner_destroy_handle_(CCPLUGIN plugin)
{
    cc_destroy_lock(plugin->lock);
    if (plugin->depends_items)
        ccalloc(plugin->depends_items, 0, NULL);
    ccalloc(plugin, 0, NULL);
}

static CCPLUGIN_RUNTIME _inner_create_runtime_(
    const char *path,
    const char *argv_0,
    CCPLUGINDEPENDS *depends
)
{
    if (!path || !*path) return NULL;
    CCPLUGIN_RUNTIME runtime = ccalloc(
        NULL, sizeof(*runtime), CC_DBG_REL_TAG("插件运行时", NULL)
    );
    if (!runtime) goto FailedtoAllocRuntime;
    *runtime = (struct cc_plugin_runtime){ 0 };

    char *true_path = _cc_plg_resolve_path_(path, argv_0);
    if (!true_path) goto FailedtoCreatePath;

    runtime->path = true_path;
    runtime->context.ver_major = CC_PLG_V_MAJOR;
    runtime->context.ver_minor = CC_PLG_V_MINOR;
    runtime->context.ver_build = CC_PLG_V_BUILD;
    runtime->context.services = services;
    runtime->context.depends = depends;
    runtime->context.argv_0 = argv_0;

    if (_cc_plg_load_lib_(runtime)) goto FailedtoLoadLib;
    return runtime;

FailedtoLoadLib:
    ccalloc(runtime->path, 0, NULL);
FailedtoCreatePath:
    ccalloc(runtime, 0, NULL);
FailedtoAllocRuntime:
    return NULL;
}

static void _inner_destroy_runtime_(CCPLUGIN_RUNTIME runtime)
{
    _cc_plg_clear_lib_(runtime);
    ccalloc(runtime->path, 0, NULL);
    ccalloc(runtime, 0, NULL);
}

// 检测实际给出的接口是否为空
// 防止调用空指针
static CCBOOL _inner_validate_plugin_(CCPLUGIN_RUNTIME runtime)
{
    if (!runtime->context.inf.plugin_name ||
        !*runtime->context.inf.plugin_name
    )
        return CCFALSE;
    if (!runtime->context.api_group_count) return CCTRUE;
    if (!runtime->context.api_groups) return CCFALSE;

    for (CCUINT32 i = 0; i < runtime->context.api_group_count; i++)
    {
        CCAPIGROUP *group = &runtime->context.api_groups[i];
        if (!group->api_count) continue;
        if (!group->apis) return CCFALSE;
        for (CCUINT32 j = 0; j < group->api_count; j++)
        {
            if (!group->apis[j].api) return CCFALSE;
        }
    }
    return CCTRUE;
}

CCPLUGIN cc_plugin_import(
    const char *path,
    const char *argv_0,
    CCPLUGINDEPENDS *depends
)
{
    CCPLUGIN plugin = _inner_create_handle_(depends);
    if (!plugin) return NULL;
    CCPLUGINDEPENDS *managed_depends =
        plugin->has_depends ? &plugin->depends_storage : NULL;
    CCPLUGIN_RUNTIME runtime = _inner_create_runtime_(
        path, argv_0, managed_depends
    );
    if (!runtime) goto FailedtoCreateRuntime;
    plugin->runtime = runtime;

    if (runtime->plugin_init(&runtime->context))
        goto FailedtoInitPlugin;
    if (!_inner_validate_plugin_(runtime))
        goto FailedtoValidatePlugin;
    return plugin;

FailedtoValidatePlugin:
    runtime->plugin_clear();
FailedtoInitPlugin:
    plugin->runtime = NULL;
    _inner_destroy_runtime_(runtime);
FailedtoCreateRuntime:
    _inner_destroy_handle_(plugin);
    return NULL;
}

CCINT32 cc_plugin_release(CCPLUGIN plugin)
{
    if (!plugin) return CC_PLUGIN_ERR_PARAM;

    cc_lock(plugin->lock);
    if (atomic_load_explicit(&plugin->dying, memory_order_acquire) ||
        plugin->reload
    )
    {
        cc_unlock(plugin->lock);
        return CC_PLUGIN_ERR_RELOADING;
    }
    atomic_store_explicit(&plugin->dying, CCTRUE, memory_order_release);
    CCPLUGIN_RUNTIME runtime = plugin->runtime;
    cc_unlock(plugin->lock);

    CCUINT64 wait_ms = 0;
    while (1)
    {
        CCUINT64 counter = atomic_load_explicit(
            &plugin->counter, memory_order_acquire
        );
        if (counter == 0) break;
        ccsleep(10000);
        wait_ms += 10;
        if (wait_ms % 1000 == 0)
        {
            color_print(
                CC_TEXT_COLOR(CC_CYAN, CC_DEFAULT)
                "插件释放等待时间过长：%s，引用计数：%llu。\n",
                runtime ? runtime->path : "Unknown", counter
            );
        }
    }

    if (runtime)
    {
        runtime->plugin_clear();
        plugin->runtime = NULL;
        _inner_destroy_runtime_(runtime);
    }
    _inner_destroy_handle_(plugin);
    return CC_PLUGIN_OK;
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
    if (!atomic_load_explicit(&plugin->dying, memory_order_acquire) &&
        plugin->runtime
    )
    {
        info = plugin->runtime->context.inf;
        if (!info.plugin_name || !*info.plugin_name)
            info.plugin_name = "Unknown Plugin";
    }
    cc_unlock(plugin->lock);
    return info;
}

CCINT32 cc_plugin_reload(
    const char *path,
    const char *argv_0,
    CCPLUGIN plugin,
    CCUINT32 timeout_ms
)
{
    if (!path || !*path || !plugin) return CC_PLUGIN_ERR_PARAM;

    cc_lock(plugin->lock);
    if (atomic_load_explicit(&plugin->dying, memory_order_acquire) ||
        plugin->reload
    )
    {
        cc_unlock(plugin->lock);
        return CC_PLUGIN_ERR_RELOADING;
    }
    CCPLUGIN_RUNTIME old_runtime = plugin->runtime;
    if (!old_runtime || !old_runtime->plugin_move)
    {
        cc_unlock(plugin->lock);
        return CC_PLUGIN_ERR_PARAM;
    }
    if (old_runtime->context.api_group_count &&
        !old_runtime->context.api_groups
    )
    {
        cc_unlock(plugin->lock);
        return CC_PLUGIN_ERR_PARAM;
    }
    for (CCUINT32 i = 0; i < old_runtime->context.api_group_count; i++)
    {
        if (old_runtime->context.api_groups[i].prop == 1)
        {
            cc_unlock(plugin->lock);
            return CC_PLUGIN_ERR_PARAM;
        }
    }
    plugin->reload = CCTRUE;
    cc_unlock(plugin->lock);

    CCUINT64 waited_us = 0;
    CCUINT64 timeout_us = (CCUINT64)timeout_ms * 1000;
    while (atomic_load_explicit(
            &plugin->counter, memory_order_acquire
        ) != 0
    )
    {
        if (timeout_us && waited_us >= timeout_us)
            goto FailedtoDrain;
        ccsleep(1000);
        waited_us += 1000;
    }

    CCPLUGINDEPENDS *managed_depends =
        plugin->has_depends ? &plugin->depends_storage : NULL;
    CCPLUGIN_RUNTIME new_runtime = _inner_create_runtime_(
        path, argv_0, managed_depends
    );
    if (!new_runtime) goto FailedtoLoadRuntime;
    if (!new_runtime->plugin_move ||
        new_runtime->plugin_move(
            &new_runtime->context, old_runtime->context.move_context
        ) != 0
    )
    {
        goto FailedtoMoveState;
    }

    cc_lock(plugin->lock);
    plugin->runtime = new_runtime;
    plugin->reload = CCFALSE;
    cc_unlock(plugin->lock);
    _inner_destroy_runtime_(old_runtime);
    return CC_PLUGIN_OK;

FailedtoMoveState:
    _inner_destroy_runtime_(new_runtime);
    cc_lock(plugin->lock);
    plugin->reload = CCFALSE;
    cc_unlock(plugin->lock);
    return CC_PLUGIN_ERR_MOVE;

FailedtoLoadRuntime:
    cc_lock(plugin->lock);
    plugin->reload = CCFALSE;
    cc_unlock(plugin->lock);
    return CC_PLUGIN_ERR_LOAD;

FailedtoDrain:
    cc_lock(plugin->lock);
    plugin->reload = CCFALSE;
    cc_unlock(plugin->lock);
    return CC_PLUGIN_ERR_TIMEOUT;
}

// 中间人函数
CCINT32 cc_plugin_dispatch(
    CCPLUGIN plugin,
    CCUINT32 group_index,
    CCUINT32 api_index,
    void *context
)
{
    if (!plugin) return CC_PLUGIN_ERR_PARAM;

    cc_lock(plugin->lock);
    CCPLUGIN_RUNTIME runtime = plugin->runtime;
    if (atomic_load_explicit(&plugin->dying, memory_order_acquire) ||
        plugin->reload ||
        !runtime
    )
    {
        cc_unlock(plugin->lock);
        return CC_PLUGIN_ERR_RELOADING;
    }
    if (!runtime->context.api_groups ||
        group_index >= runtime->context.api_group_count)
    {
        color_print(CC_TEXT_COLOR(CC_CYAN, CC_DEFAULT) "插件中间人函数：组索引超出范围。\n");
        goto OutOfRange;
    }
    CCAPIGROUP *group = &runtime->context.api_groups[group_index];
    if (!group->apis || api_index >= group->api_count)
    {
        color_print(CC_TEXT_COLOR(CC_CYAN, CC_DEFAULT) "插件中间人函数：接口索引超出范围。\n");
        goto OutOfRange;
    }
    if (!group->apis[api_index].api) goto OutOfRange;

    atomic_fetch_add_explicit(&plugin->counter, 1, memory_order_relaxed);
    cc_unlock(plugin->lock);
    // 实际调用
    CCINT32 back = group->apis[api_index].api(context);
    atomic_fetch_sub_explicit(&plugin->counter, 1, memory_order_release);

    return back;
OutOfRange:
    cc_unlock(plugin->lock);
    return CC_PLUGIN_ERR_PARAM;
}
