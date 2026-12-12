/*
 * @Author: Renascent Adore lizaterop@gmail.com
 * @Date: 2026-12
 * @LastEditors: Renascent Adore lizaterop@gmail.com
 * @LastEditTime: 2026-12
 * @Description: 插件热重载与状态迁移协议测试
 * Copyright (c) 2026 by lizaterop@gmail.com, All Rights Reserved.
 */

#include "test_harness.h"
#include "test_support.h"

#include <stdatomic.h>

typedef struct reload_delay_call
{
    CCPLUGIN plugin;
    _Atomic CCBOOL done;
} RELOAD_DELAY_CALL;

static void reload_delay_call(void *data, CCThread id)
{
    CC_UNUSED(id);
    RELOAD_DELAY_CALL *call = (RELOAD_DELAY_CALL *)data;
    CC_UNUSED(test_delay(call->plugin, 100000));
    atomic_store_explicit(&call->done, CCTRUE, memory_order_release);
}

void test_reload_suite(TEST_REPORT *report)
{
    TEST_REPORT suite = { 0 };
    CCPLUGIN plugin = test_import_fixture("lifecycle_v1");

    test_case(&suite, "PLG-RELOAD-001", "迁移状态并替换插件");
    test_check(&suite, plugin != NULL, "PLG-RELOAD-001", "插件加载失败");
    if (!plugin)
    {
        test_suite_result("RELOAD", &suite);
        report->checks += suite.checks;
        report->failures += suite.failures;
        return;
    }

    test_check_u64(
        &suite, test_set_value(plugin, 77), 0,
        "PLG-RELOAD-001", "设置迁移状态失败"
    );
    CCINT32 reload_result = test_reload_fixture(
        plugin, "lifecycle_v2", 1000
    );
    test_check_u64(
        &suite, reload_result, CC_PLUGIN_OK,
        "PLG-RELOAD-001", "插件热重载失败"
    );
    if (reload_result != CC_PLUGIN_OK)
    {
        test_check_u64(
            &suite, cc_plugin_release(plugin), 0,
            "PLG-RELOAD-001", "旧插件恢复后释放失败"
        );
        test_suite_result("RELOAD", &suite);
        report->checks += suite.checks;
        report->failures += suite.failures;
        return;
    }

    TEST_PROBE_CTX probe = { 0 };
    test_check_u64(
        &suite, test_probe(plugin, &probe), 0,
        "PLG-RELOAD-001", "原地重载后接口调用失败"
    );
    test_check_u64(
        &suite, probe.marker, 2,
        "PLG-RELOAD-001", "新插件版本没有生效"
    );
    test_check_u64(
        &suite, probe.value, 77,
        "PLG-RELOAD-001", "旧状态没有迁移"
    );
    test_check_u64(
        &suite, probe.move_count, 1,
        "PLG-RELOAD-001", "状态迁移次数不正确"
    );
    test_check_u64(
        &suite, cc_plugin_release(plugin), 0,
        "PLG-RELOAD-001", "重载后插件释放失败"
    );

    test_case(&suite, "PLG-RELOAD-002", "迁移失败时保留旧插件");
    plugin = test_import_fixture("lifecycle_v1");
    test_check(&suite, plugin != NULL, "PLG-RELOAD-002", "插件加载失败");
    if (plugin)
    {
        test_check_u64(
            &suite, test_set_value(plugin, 55), 0,
            "PLG-RELOAD-002", "设置旧状态失败"
        );
        reload_result = test_reload_fixture(plugin, "move_fail", 1000);
        test_check(
            &suite, reload_result != CC_PLUGIN_OK,
            "PLG-RELOAD-002", "迁移失败应返回错误"
        );
        probe = (TEST_PROBE_CTX){ 0 };
        test_check_u64(
            &suite, test_probe(plugin, &probe), 0,
            "PLG-RELOAD-002", "旧插件没有恢复"
        );
        test_check_u64(
            &suite, probe.value, 55,
            "PLG-RELOAD-002", "旧插件状态被破坏"
        );
        test_check_u64(
            &suite, cc_plugin_release(plugin), 0,
            "PLG-RELOAD-002", "旧插件释放失败"
        );
    }

    test_case(&suite, "PLG-RELOAD-003", "排空超时后恢复旧插件");
    plugin = test_import_fixture("lifecycle_v1");
    test_check(&suite, plugin != NULL, "PLG-RELOAD-003", "插件加载失败");
    if (plugin)
    {
        RELOAD_DELAY_CALL call = {
            .plugin = plugin
        };
        atomic_init(&call.done, CCFALSE);
        CCThread thread = cc_thread_create(reload_delay_call, &call);
        ccsleep(10000);

        reload_result = test_reload_fixture(plugin, "lifecycle_v2", 5);
        test_check(
            &suite, reload_result != CC_PLUGIN_OK,
            "PLG-RELOAD-003", "排空超时应返回错误"
        );
        cc_thread_wait(thread, 0);

        probe = (TEST_PROBE_CTX){ 0 };
        test_check_u64(
            &suite, test_probe(plugin, &probe), 0,
            "PLG-RELOAD-003", "超时后旧插件不可调用"
        );
        test_check_u64(
            &suite, probe.marker, 1,
            "PLG-RELOAD-003", "超时后旧插件版本发生变化"
        );
        test_check_u64(
            &suite, cc_plugin_release(plugin), 0,
            "PLG-RELOAD-003", "旧插件释放失败"
        );
    }

    test_case(&suite, "PLG-RELOAD-004", "拒绝不兼容的旧状态版本");
    plugin = test_import_fixture("future_v9");
    test_check(&suite, plugin != NULL, "PLG-RELOAD-004", "插件加载失败");
    if (plugin)
    {
        reload_result = test_reload_fixture(plugin, "lifecycle_v2", 1000);
        test_check(
            &suite, reload_result != CC_PLUGIN_OK,
            "PLG-RELOAD-004", "不兼容状态应返回错误"
        );
        probe = (TEST_PROBE_CTX){ 0 };
        test_check_u64(
            &suite, test_probe(plugin, &probe), 0,
            "PLG-RELOAD-004", "旧插件没有恢复"
        );
        test_check_u64(
            &suite, probe.marker, 9,
            "PLG-RELOAD-004", "旧插件版本发生变化"
        );
        test_check_u64(
            &suite, cc_plugin_release(plugin), 0,
            "PLG-RELOAD-004", "旧插件释放失败"
        );
    }

    test_suite_result("RELOAD", &suite);
    report->checks += suite.checks;
    report->failures += suite.failures;
}
