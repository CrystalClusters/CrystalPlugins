/*
 * @Author: Renascent Adore lizaterop@gmail.com
 * @Date: 2026-12
 * @LastEditors: Renascent Adore lizaterop@gmail.com
 * @LastEditTime: 2026-12
 * @Description: 用于验证插件协议的测试插件
 * Copyright (c) 2026 by lizaterop@gmail.com, All Rights Reserved.
 */

#include "fixture_protocol.h"

#include <stdatomic.h>

#ifndef TEST_PLUGIN_VERSION
#define TEST_PLUGIN_VERSION 1
#endif

#ifndef TEST_GROUP_PROP
#define TEST_GROUP_PROP 0
#endif

#ifndef TEST_HAS_MOVE
#define TEST_HAS_MOVE 1
#endif

#ifndef TEST_HAS_CLEAR
#define TEST_HAS_CLEAR 1
#endif

#ifndef TEST_MOVE_FAIL
#define TEST_MOVE_FAIL 0
#endif

#ifndef TEST_INVALID_API
#define TEST_INVALID_API 0
#endif

#ifdef CC_WINDOWS
#define TEST_API __declspec(dllexport)
#else
#define TEST_API __attribute__((visibility("default")))
#endif

static CCHOSTSERVICETABLE services;
static TEST_PLUGIN_STATE state;
static _Atomic CCUINT64 call_count;

static void fixture_register(CCHOST_CTX *host_context)
{
    services = host_context->services;
    host_context->inf.plugin_name = TEST_PLUGIN_NAME;
    host_context->inf.plugin_ver_major = 1;
    host_context->inf.plugin_ver_minor = TEST_PLUGIN_VERSION;
    host_context->inf.plugin_ver_build = 0;
    host_context->api_group_count = 1;
    host_context->move_context = &state;
}

static CCINT32 fixture_probe(void *context)
{
    if (!context) return 1;
    TEST_PROBE_CTX *probe = (TEST_PROBE_CTX *)context;
    probe->marker = state.marker;
    probe->value = state.value;
    probe->move_count = state.move_count;
    probe->calls = atomic_load_explicit(&call_count, memory_order_acquire);
    return 0;
}

static CCINT32 fixture_set_value(void *context)
{
    if (!context) return 1;
    TEST_SET_VALUE_CTX *set_value = (TEST_SET_VALUE_CTX *)context;
    state.value = set_value->value;
    return 0;
}

static CCINT32 fixture_delay(void *context)
{
    if (!context) return 1;
    TEST_DELAY_CTX *delay = (TEST_DELAY_CTX *)context;
    atomic_fetch_add_explicit(&call_count, 1, memory_order_release);
    services.ccsleep(delay->delay_us);
    return 0;
}

static CCPLUGINAPI apis[] = {
    {
        .name = "Probe",
        .api = fixture_probe
    },
    {
        .name = "SetValue",
        .api = fixture_set_value
    },
    {
        .name = "Delay",
        .api = fixture_delay
    }
};

static CCAPIGROUP groups[] = {
    {
        .prop = TEST_GROUP_PROP,
        .api_count = 3,
        .apis = apis
    }
};

TEST_API CCINT32 plugin_init(CCHOST_CTX *host_context)
{
    if (!host_context) return 1;
    state.marker = TEST_PLUGIN_VERSION;
    state.value = 0;
    state.move_count = 0;
    atomic_init(&call_count, 0);
    fixture_register(host_context);
    host_context->api_groups = groups;
#if TEST_INVALID_API
    groups[0].apis = NULL;
#endif
    return 0;
}

#if TEST_HAS_CLEAR
TEST_API void plugin_clear(void)
{
    state.marker = 0;
    state.value = 0;
    state.move_count = 0;
    atomic_store_explicit(&call_count, 0, memory_order_release);
}
#endif

#if TEST_HAS_MOVE
TEST_API CCINT32 plugin_move(CCHOST_CTX *host_context, void *old_data)
{
    if (!host_context) return 1;
    if (TEST_MOVE_FAIL) return 2;
    services = host_context->services;

    if (old_data)
    {
        TEST_PLUGIN_STATE *old_state = (TEST_PLUGIN_STATE *)old_data;
        if (old_state->marker < 1 ||
            old_state->marker >= TEST_PLUGIN_VERSION
        )
        {
            services.color_print(
                CC_TEXT_COLOR(CC_RED, CC_DEFAULT)
                "测试插件不支持旧状态版本：%llu。\n",
                old_state->marker
            );
            return 3;
        }
        state = *old_state;
        state.move_count++;
    }
    else
    {
        state.value = 0;
        state.move_count = 1;
    }
    state.marker = TEST_PLUGIN_VERSION;
    atomic_init(&call_count, 0);
    fixture_register(host_context);
    host_context->api_groups = groups;
    return 0;
}
#endif
