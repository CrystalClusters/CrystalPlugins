/*
 * @Author: Renascent Adore lizaterop@gmail.com
 * @Date: 2026-12
 * @LastEditors: Renascent Adore lizaterop@gmail.com
 * @LastEditTime: 2026-12
 * @Description: 插件释放与调用排空协议测试
 * Copyright (c) 2026 by lizaterop@gmail.com, All Rights Reserved.
 */

#include "test_harness.h"
#include "test_support.h"

#include <stdatomic.h>

typedef struct release_call
{
    CCPLUGIN plugin;
    CCINT32 result;
    _Atomic CCBOOL done;
} RELEASE_CALL;

static void release_delay_call(void *data, CCThread id)
{
    CC_UNUSED(id);
    RELEASE_CALL *call = (RELEASE_CALL *)data;
    call->result = test_delay(call->plugin, 100000);
    atomic_store_explicit(&call->done, CCTRUE, memory_order_release);
}

void test_release_suite(TEST_REPORT *report)
{
    TEST_REPORT suite = { 0 };

    test_case(&suite, "PLG-RELEASE-001", "正常释放插件");
    CCPLUGIN plugin = test_import_fixture("lifecycle_v1");
    test_check(&suite, plugin != NULL, "PLG-RELEASE-001", "插件加载失败");
    if (!plugin)
    {
        test_suite_result("RELEASE", &suite);
        report->checks += suite.checks;
        report->failures += suite.failures;
        return;
    }
    test_check_u64(
        &suite, cc_plugin_release(plugin), 0,
        "PLG-RELEASE-001", "插件释放失败"
    );

    test_case(&suite, "PLG-RELEASE-002", "释放等待在途调用结束");
    plugin = test_import_fixture("lifecycle_v1");
    test_check(&suite, plugin != NULL, "PLG-RELEASE-002", "插件加载失败");
    if (!plugin)
    {
        test_suite_result("RELEASE", &suite);
        report->checks += suite.checks;
        report->failures += suite.failures;
        return;
    }

    RELEASE_CALL call = {
        .plugin = plugin,
        .result = 1
    };
    atomic_init(&call.done, CCFALSE);
    CCThread thread = cc_thread_create(release_delay_call, &call);
    test_check(
        &suite, thread != 0,
        "PLG-RELEASE-002", "测试线程创建失败"
    );
    ccsleep(10000);

    double started = cctime();
    CCINT32 result = cc_plugin_release(plugin);
    double elapsed = cctime() - started;
    cc_thread_wait(thread, 0);

    test_check_u64(
        &suite, result, 0,
        "PLG-RELEASE-002", "插件释放失败"
    );
    test_check(
        &suite, elapsed >= 0.07,
        "PLG-RELEASE-002", "释放没有等待在途调用结束"
    );
    test_check(
        &suite, atomic_load_explicit(&call.done, memory_order_acquire),
        "PLG-RELEASE-002", "在途调用没有完成"
    );

    test_suite_result("RELEASE", &suite);
    report->checks += suite.checks;
    report->failures += suite.failures;
}
