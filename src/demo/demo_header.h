/*
 * @Author: Renascent Adore lizaterop@gmail.com
 * @Date: 2026-11
 * @LastEditors: Renascent Adore lizaterop@gmail.com
 * @LastEditTime: 2026-12
 * @Description: 演示插件对外接口、静态内联包装头
 * Copyright (c) 2026 by lizaterop@gmail.com, All Rights Reserved.
 */

#ifndef _INCLUDE_DEMO_PLUGIN_HEADER_H_
#define _INCLUDE_DEMO_PLUGIN_HEADER_H_

#include <crystal_plugins.h>

#ifndef CC_CALL_PLUGIN_API
#define CC_CALL_PLUGIN_API cc_plugin_dispatch
#endif

typedef struct demo_greet_context
{
    const char *target;
    CCUINT32 count;
} DEMO_GREET_CTX;

static inline CCINT32
DemoGreet(CCPLUGIN plugin, const char *target, CCUINT32 *out_count)
{
    DEMO_GREET_CTX context = {
        .target = target,
        .count = 0
    };
    CCINT32 result = CC_CALL_PLUGIN_API(plugin, 0, 0, &context);
    if (result == CC_PLUGIN_OK && out_count)
        *out_count = context.count;
    return result;
}

#endif
