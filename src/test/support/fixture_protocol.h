/*
 * @Author: Renascent Adore lizaterop@gmail.com
 * @Date: 2026-12
 * @LastEditors: Renascent Adore lizaterop@gmail.com
 * @LastEditTime: 2026-12
 * @Description: 插件协议测试使用的固定接口与状态
 * Copyright (c) 2026 by lizaterop@gmail.com, All Rights Reserved.
 */

#ifndef _INCLUDE_TEST_FIXTURE_PROTOCOL_H_
#define _INCLUDE_TEST_FIXTURE_PROTOCOL_H_

#include <crystal_plugins.h>

#define TEST_PLUGIN_NAME "ProtocolTestPlugin"

enum test_api_index
{
    TEST_API_PROBE = 0,
    TEST_API_SET_VALUE = 1,
    TEST_API_DELAY = 2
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

#endif
