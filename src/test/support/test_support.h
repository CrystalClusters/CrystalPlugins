/*
 * @Author: Renascent Adore lizaterop@gmail.com
 * @Date: 2026-12
 * @LastEditors: Renascent Adore lizaterop@gmail.com
 * @LastEditTime: 2026-12
 * @Description: 插件协议测试的公共调用辅助
 * Copyright (c) 2026 by lizaterop@gmail.com, All Rights Reserved.
 */

#ifndef _INCLUDE_TEST_SUPPORT_H_
#define _INCLUDE_TEST_SUPPORT_H_

#include "fixture_protocol.h"

extern const char *test_argv0;

CCPLUGIN test_import_fixture(const char *name);
CCPLUGIN test_import_fixture_depends(
    const char *name,
    CCPLUGINDEPENDS *depends
);
CCINT32 test_reload_fixture(
    CCPLUGIN plugin,
    const char *name,
    CCUINT32 timeout_ms
);
CCINT32 test_probe(
    CCPLUGIN plugin,
    TEST_PROBE_CTX *probe
);
CCINT32 test_set_value(CCPLUGIN plugin, CCUINT64 value);
CCINT32 test_delay(CCPLUGIN plugin, CCUINT32 delay_us);
CCINT32 test_dependency_value(
    CCPLUGIN plugin,
    TEST_DEPENDENCY_CTX *dependency
);

#endif
