/*
 * @Author: Renascent Adore lizaterop@gmail.com
 * @Date: 2026-12
 * @LastEditors: Renascent Adore lizaterop@gmail.com
 * @LastEditTime: 2026-12
 * @Description: 插件协议测试的公共调用辅助
 * Copyright (c) 2026 by lizaterop@gmail.com, All Rights Reserved.
 */

#include "test_support.h"

#include <stdio.h>

const char *test_argv0 = NULL;

CCPLUGIN test_import_fixture(const char *name)
{
    char path[256];
    snprintf(path, sizeof(path), "test_plugins/%s.plg", name);
    return cc_plugin_import(path, test_argv0, NULL);
}

CCPLUGIN test_import_fixture_depends(
    const char *name,
    CCPLUGINDEPENDS *depends
)
{
    char path[256];
    snprintf(path, sizeof(path), "test_plugins/%s.plg", name);
    return cc_plugin_import(path, test_argv0, depends);
}

CCINT32 test_reload_fixture(
    CCPLUGIN plugin,
    const char *name,
    CCUINT32 timeout_ms
)
{
    char path[256];
    snprintf(path, sizeof(path), "test_plugins/%s.plg", name);
    return cc_plugin_reload(path, test_argv0, plugin, timeout_ms);
}

CCINT32 test_probe(
    CCPLUGIN plugin,
    TEST_PROBE_CTX *probe
)
{
    return fixture_call_probe(plugin, probe);
}

CCINT32 test_set_value(CCPLUGIN plugin, CCUINT64 value)
{
    TEST_SET_VALUE_CTX context = {
        .value = value
    };
    return cc_plugin_dispatch(plugin, 0, TEST_API_SET_VALUE, &context);
}

CCINT32 test_delay(CCPLUGIN plugin, CCUINT32 delay_us)
{
    TEST_DELAY_CTX context = {
        .delay_us = delay_us
    };
    return cc_plugin_dispatch(plugin, 0, TEST_API_DELAY, &context);
}

CCINT32 test_dependency_value(
    CCPLUGIN plugin,
    TEST_DEPENDENCY_CTX *dependency
)
{
    return cc_plugin_dispatch(
        plugin, 0, TEST_API_DEPENDENCY, dependency
    );
}
