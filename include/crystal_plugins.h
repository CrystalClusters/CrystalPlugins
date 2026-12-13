/*
 * @Author: Renascent Adore lizaterop@gmail.com
 * @Date: 2026-11
 * @LastEditors: Renascent Adore lizaterop@gmail.com
 * @LastEditTime: 2026-12
 * @Description:
 * Copyright (c) 2026 by lizaterop@gmail.com, All Rights Reserved.
 */

#ifndef _INCLUDE_CRYSTAL_PLUGINS_H_
#define _INCLUDE_CRYSTAL_PLUGINS_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <crystal_cluster.h>

#ifdef __cplusplus
#  ifdef CCBOOL
#    undef CCBOOL
#  endif
#  define CCBOOL bool
#endif

#define CC_PLG_V_MAJOR 1
#define CC_PLG_V_MINOR 0
#define CC_PLG_V_BUILD 0

#ifdef CC_WINDOWS
#ifndef CCAPI
#  define CCAPI __declspec(dllexport)
#endif
#ifndef CCHID
#  define CCHID
#endif
#else
#ifndef CCAPI
#  define CCAPI __attribute__((visibility("default")))
#endif
#ifndef CCHID
#  define CCHID __attribute__((visibility("hidden")))
#endif
#endif

typedef struct cc_plugin *CCPLUGIN;

typedef struct cr_plugin_info
{
    const char *plugin_name;
    CCUINT64 plugin_ver_major;
    CCUINT64 plugin_ver_minor;
    CCUINT64 plugin_ver_build;
} CCPLUGININFO;

typedef struct cc_plugin_depends{
    CCUINT32 depends_count;  //依赖插件的数量
    CCPLUGIN *depends;  //依赖的插件（按顺序排列）
} CCPLUGINDEPENDS;

#define CC_PLUGIN_OK 0
#define CC_PLUGIN_ERR_PARAM 1
#define CC_PLUGIN_ERR_RELOADING 2
#define CC_PLUGIN_ERR_TIMEOUT 3
#define CC_PLUGIN_ERR_LOAD 4
#define CC_PLUGIN_ERR_MOVE 5

/**
 * 加载插件
 * 传入插件存放的文件路径（相对路径），最好将main函数接收到的argv[0]一并传递。
 * 如果插件有依赖项的（依赖其他插件），需要由使用者自己确保依赖项全部加载并传值。
 * 返回值：
 * 正常情况下是指向插件的指针；
 * NULL：插件导入失败。
 */
CCPLUGIN cc_plugin_import(const char *path, const char *argv_0, CCPLUGINDEPENDS *depends);
/**
 * 释放插件
 * 传入不再需要的插件，手动释放。
 * 释放流程会阻止新的接口调用进入，并等待已经开始执行的接口返回。
 * 释放成功后句柄失效，不得再次使用。
 * 返回值：
 * 0：释放完成
 */
CCINT32 cc_plugin_release(CCPLUGIN plugin);
/**
 * 获取对应插件版本信息
 * 插件释放过程中及释放完成后返回默认信息
 */
CCPLUGININFO cc_plugin_info(CCPLUGIN plugin);
/**
 * 热重载插件并迁移旧插件状态
 * 成功时原句柄已切换到新实现；失败时原句柄保持不变。
 * 接口兼容性不在重载时校验，由新插件的 plugin_move 自行判断。
 */
CCINT32 cc_plugin_reload(
    const char *path,
    const char *argv_0,
    CCPLUGIN plugin,
    CCUINT32 timeout_ms
);
/**
 * 中间人函数，根据接口组索引和组内索引调用插件接口
 * 插件释放开始后拒绝新的调用。
 * 调用期间插件句柄必须有效。
 */
CCINT32 cc_plugin_dispatch(
    CCPLUGIN plugin,
    CCUINT32 group_index,
    CCUINT32 api_index,
    void *context
);

/*
 * =================================
 */

typedef struct cc_plugin_host_api
{
    CCPLUGIN(*import)(const char *path, const char *argv_0, CCPLUGINDEPENDS *depends);
    CCINT32(*release)(CCPLUGIN plugin);
    CCPLUGININFO(*info)(CCPLUGIN plugin);
    CCINT32(*reload)(
        const char *path,
        const char *argv_0,
        CCPLUGIN plugin,
        CCUINT32 timeout_ms
    );
    CCINT32(*dispatch)(
        CCPLUGIN plugin,
        CCUINT32 group_index,
        CCUINT32 api_index,
        void *context
    );
} CCPLUGINHOSTAPI;

/*
 * =================================
 */

#include <color_print.h>
#include <ccalloc.h>

#include <cc_atoi.h>
#include <cc_encoding.h>
#include <cc_hash.h>
#include <cc_crc.h>
#include <cc_wildcard.h>
#include <cctime.h>

#include <cc_dyn.h>
#include <cc_rbt.h>

#include <ccfiles.h>
#include <cchost.h>
#include <ccpath.h>

#include <ccnet.h>
#include <ccthread.h>

/*
 * =================================
 */

// 用于宿主向插件注入的服务接口，基础设施
typedef struct service_table {
    CCPLUGINHOSTAPI plugin;
    CCINT32(*color_print)(const char *pattern, ...);
    void*(*ccalloc)(void *old, CCUINT64 size, const char *comment);
    const char*(*get_comment)(void *ptr);
    //
    CCINT32(*cc_atoi)(const char *str_num);
    char*(*cc_utf8_to_local)(const char *utf8, CCLocalEncoding target);
    char*(*cc_local_to_utf8)(const char *local, CCLocalEncoding source);
    CCINT32(*cc_md5)(const CCHashInput *input, CCMd5Digest *out);
    CCUINT32(*cc_crc32)(const void *data, CCUINT64 size, CCUINT32 seed);
    CCBOOL(*cc_wildcard)(const char *pattern, const char *str);
    double(*cctime)(void);
    void(*ccsleep)(CCUINT32 us);
    CCDate(*ccdate)(void);
    //
    CCINT32(*cc_dyn_core_push)(CCDyn *dyn, CCUINT32 align, CCINT32 size, void *data);
    CCINT32(*cc_dyn_core_pop)(CCDyn *dyn, CCUINT32 align, CCINT32 size, void *data);
    CCINT32(*cc_dyn_core_set)(CCDyn *dyn, CCUINT32 align, CCINT32 size, void *data, CCUINT32 index);
    CCINT32(*cc_dyn_core_get)(CCDyn *dyn, CCUINT32 align, CCINT32 size, void *data, CCUINT32 index);
    CCINT32(*cc_dyn_core_seek)(CCDyn *dyn, CCUINT32 align, CCINT32 size, void *data, CCUINT32 index);
    CCINT32(*cc_dyn_core_bitin)(CCDyn *dyn, void *data, CCUINT32 begin, CCUINT32 len);
    CCINT32(*cc_dyn_core_bitout)(CCDyn *dyn, void *data, CCUINT32 begin, CCUINT32 len);
    CCINT32(*cc_rbt_core_insert)(CC_RbtOps *ops, void *root, void *node);
    void*(*cc_rbt_core_remove)(CC_RbtOps *ops, void *root, CCUINTPTR key);
    void*(*cc_rbt_core_get)(CC_RbtOps *ops, void *root, CCUINTPTR key);
    CCINT32(*cc_rbt_core_inorder_tranverse)(CC_RbtOps *ops, void *root, void *user, CCDataCallback cbk);
    //
    CCFiles*(*ccfiles_create)(void);
    void(*ccfiles_destroy)(CCFiles *fs);
    CCINT32(*ccfiles_chdir)(CCFiles *fs, const char *path);
    CCINT32(*ccfiles_getcwd)(CCFiles *fs, char *buf, CCUINT32 size);
    CCINT32(*ccfiles_getcur)(CCFiles *fs, char *buf, CCUINT32 size);
    CCINT32(*ccfiles_mount)(CCFiles *fs, const char *v_path, const char *real_path, CCUINT32 type);
    CCINT32(*ccfiles_unmount)(CCFiles *fs, const char *v_path);
    CCINT32(*ccfiles_refresh)(CCFiles *fs, const char *v_path);
    CCINT32(*ccfiles_open)(CCFiles *fs, const char *v_path);
    CCINT64(*ccfiles_read)(CCFiles *fs, void *buf, CCUINT64 offset, CCUINT64 size);
    CCINT64(*ccfiles_write)(CCFiles *fs, const void *data, CCUINT64 offset, CCUINT64 size);
    CCINT32(*ccfiles_flush)(CCFiles *fs);
    CCINT32(*ccfiles_stat)(CCFiles *fs, const char *v_path, CCFsStat *out);
    CCINT32(*ccfiles_list)(CCFiles *fs, const char *v_path, CCDataCallback cbk, void *user);
    CCINT32(*ccfiles_find)(CCFiles *fs, const char *v_path, const char *pattern, CCDataCallback cbk, void *user);
    CCINT32(*ccfiles_find_ex)(CCFiles *fs, const char *v_path, const char *pattern, CCUINT32 max_depth, CCDataCallback cbk, void *user);
    CCINT32(*ccfiles_realpath)(CCFiles *fs, const char *v_path, char **out_path);
    CCINT32(*ccfiles_create_file)(CCFiles *fs, const char *v_path);
    CCINT32(*ccfiles_create_dir)(CCFiles *fs, const char *v_path);
    CCINT32(*ccfiles_remove)(CCFiles *fs, const char *v_path);
    CCINT32(*ccfiles_remove_recursive)(CCFiles *fs, const char *v_path);
    CCINT32(*ccfiles_cp)(CCFiles *fs, const char *src, const char *dst);
    CCINT32(*ccfiles_mv)(CCFiles *fs, const char *src, const char *dst);
    CCINT32(*ccfiles_pack)(CCFiles *fs, const char *v_path, const char *real_path);
    CCINT32(*ccfiles_unpack)(CCFiles *fs, const char *v_path, const char *real_path);
    CCINT32(*cchost_stat)(const char *path, CCHostStat *out);
    CCINT32(*cchost_read_all)(const char *path, void **data, CCUINT64 *size);
    CCINT32(*cchost_mkdirs)(const char *path);
    CCINT32(*cchost_remove)(const char *path);
    CCINT32(*cchost_copy)(const char *from, const char *to);
    CCINT32(*cchost_move)(const char *from, const char *to);
    CCBOOL(*ccpath_is_absolute)(const char *path);
    char*(*ccpath_resolve)(const char *path, const char *base);
    char*(*ccpath_parent)(const char *path);
    char*(*ccpath_basename)(const char *path);
    char*(*ccpath_join)(const char *a, const char *b);
    CCBOOL(*ccpath_equal)(const char *a, const char *b);
    //
    CCINT32(*ccnet_tcp_connect)(const CCNetAddr *addr, CCUINT32 timeOut_us, CCNetTcpEntry entry, void *user);
    CCINT32(*ccnet_tcp_listen)(const CCNetAddr *addr, CCNetAcceptEntry entry, void *user);
    CCINT32(*ccnet_udp_open)(const CCNetAddr *addr, CCNetUdpEntry entry, void *user);
    CCINT32(*ccnet_addr_parse)(const char *text, CCUINT16 port, CCNetAddr *out);
    CCINT32(*ccnet_dns)(const char *host, CCUINT16 port, CCNetAddr *out, CCUINT32 cap);
    CCINT32(*ccnet_addr_text)(const CCNetAddr *addr, char *buf, CCUINT32 size);
    //
    CCLock(*cc_create_lock)(void);
    CCINT32(*cc_destroy_lock)(CCLock lock);
    void(*cc_lock)(CCLock lock);
    void(*cc_unlock)(CCLock lock);
    CCThread(*cc_thread_create)(CCThreadEntry entry, void *data);
    CCINT32(*cc_thread_status)(CCThread thr);
    void(*cc_thread_wait)(CCThread thr, CCUINT32 timeOut_us);
} CCHOSTSERVICETABLE;

typedef struct cr_plugin_api
{
    const char *name;
    CCINT32(*api)(void *context);
} CCPLUGINAPI;

typedef struct crystal_api_group{
    CCUINT64 prop;  // 0：允许热重载；1：限制热重载
    CCUINT32 api_count;
    CCPLUGINAPI *apis;
} CCAPIGROUP;

// 插件协议中用于在加载插件时向插件传输必要数据的结构体
typedef struct cc_host_context{
    // 宿主的版本信息
    CCUINT64 ver_major;
    CCUINT64 ver_minor;
    CCUINT64 ver_build;

    // 下面是插件回传的数据
    CCPLUGININFO inf;
    CCUINT32 api_group_count;  //接口组的数量
    CCAPIGROUP *api_groups;  //接口组
    void *move_context;  //用于转移数据的数据地址，提供给插件内部使用

    // 下面是宿主提供的数据
    CCPLUGINDEPENDS *depends;  //依赖项，由插件使用方提供
    CCHOSTSERVICETABLE services;  //宿主注入的服务接口
    const char *argv_0;  //可执行文件路径（argv[0]），用于解析相对路径
} CCHOST_CTX;

// 插件须有的接口的定义
typedef CCINT32(*PLUGIN_INIT)(CCHOST_CTX *p_host_context);
typedef void(*PLUGIN_CLEAR)(void);
typedef CCINT32(*PLUGIN_MOVE)(
    CCHOST_CTX *p_host_context,
    void *old_data
);

#ifdef __cplusplus
}
#endif

#endif
