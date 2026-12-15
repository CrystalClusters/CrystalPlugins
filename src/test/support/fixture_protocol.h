/*
 * @Author: Renascent Adore lizaterop@gmail.com
 * @Date: 2026-12
 * @LastEditors: Renascent Adore lizaterop@gmail.com
 * @LastEditTime: 2026-12
 * @Description: 插件协议测试使用的固定接口、状态
 * Copyright (c) 2026 by lizaterop@gmail.com, All Rights Reserved.
 */

#ifndef _INCLUDE_TEST_FIXTURE_PROTOCOL_H_
#define _INCLUDE_TEST_FIXTURE_PROTOCOL_H_

#include <crystal_plugins.h>

#ifndef CC_CALL_PLUGIN_API
#define CC_CALL_PLUGIN_API cc_plugin_dispatch
#endif

#define TEST_PLUGIN_NAME "ProtocolTestPlugin"

enum test_api_index
{
    TEST_API_PROBE = 0,
    TEST_API_SET_VALUE = 1,
    TEST_API_DELAY = 2,
    TEST_API_DEPENDENCY = 3
};

typedef struct test_plugin_state
{
    CCUINT64 marker;
    CCUINT64 value;
    CCUINT64 move_count;
} TEST_PLUGIN_STATE;

typedef struct test_probe_context
{
    CCUINT64 marker;
    CCUINT64 value;
    CCUINT64 move_count;
    CCUINT64 calls;
} TEST_PROBE_CTX;

typedef struct test_set_value_context
{
    CCUINT64 value;
} TEST_SET_VALUE_CTX;

typedef struct test_delay_context
{
    CCUINT32 delay_us;
} TEST_DELAY_CTX;

typedef struct test_dependency_context
{
    CCUINT64 marker;
    CCUINT64 value;
} TEST_DEPENDENCY_CTX;

static inline CCINT32
fixture_call_probe(CCPLUGIN plugin, TEST_PROBE_CTX *probe)
{
    return CC_CALL_PLUGIN_API(plugin, 0, TEST_API_PROBE, probe);
}

#endif
