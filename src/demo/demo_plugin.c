/*
 * @Author: Renascent Adore lizaterop@gmail.com
 * @Date: 2026-12
 * @LastEditors: Renascent Adore lizaterop@gmail.com
 * @LastEditTime: 2026-12
 * @Description: 水晶簇插件协议最小演示插件
 * Copyright (c) 2026 by lizaterop@gmail.com, All Rights Reserved.
 */

#include "demo_header.h"

#define DEMO_PLUGIN_NAME "DemoPlugin"

typedef struct demo_plugin_state
{
    CCUINT32 version;
    CCUINT32 greet_count;
} DEMO_PLUGIN_STATE;

static CCHOSTSERVICETABLE services;
static DEMO_PLUGIN_STATE state;

static CCINT32 demo_greet(void *context)
{
    if (!context) return 1;
    DEMO_GREET_CTX *greet = (DEMO_GREET_CTX *)context;
    state.greet_count++;
    greet->count = state.greet_count;
    services.color_print(
        CC_TEXT_COLOR(CC_GREEN, CC_DEFAULT)
        "[%s] Hello, %s! (第 %u 次调用)\n",
        DEMO_PLUGIN_NAME,
        greet->target ? greet->target : "CrystalClusters",
        state.greet_count
    );
    return 0;
}

static CCPLUGINAPI demo_apis[] = {
    {
        .name = "DemoGreet",
        .api = demo_greet
    }
};

static CCAPIGROUP demo_groups[] = {
    {
        .prop = 0,
        .api_count = sizeof(demo_apis) / sizeof(demo_apis[0]),
        .apis = demo_apis
    }
};

static void demo_register(CCHOST_CTX *host_context)
{
    services = host_context->services;
    host_context->inf.plugin_name = DEMO_PLUGIN_NAME;
    host_context->inf.plugin_ver_major = 1;
    host_context->inf.plugin_ver_minor = 0;
    host_context->inf.plugin_ver_build = 0;
    host_context->api_group_count = sizeof(demo_groups) / sizeof(demo_groups[0]);
    host_context->api_groups = demo_groups;
    host_context->move_context = &state;
}

CCAPI CCINT32 plugin_init(CCHOST_CTX *host_context)
{
    if (!host_context) return 1;
    state.version = 1;
    state.greet_count = 0;
    demo_register(host_context);
    return 0;
}

CCAPI CCINT32 plugin_move(CCHOST_CTX *host_context, void *old_data)
{
    if (!host_context) return 1;
    if (old_data)
    {
        DEMO_PLUGIN_STATE *old_state = (DEMO_PLUGIN_STATE *)old_data;
        if (old_state->version != 1) return 2;
        state = *old_state;
    }
    else
    {
        state.version = 1;
        state.greet_count = 0;
    }
    demo_register(host_context);
    return 0;
}

CCAPI void plugin_clear(void)
{
    state.greet_count = 0;
}
