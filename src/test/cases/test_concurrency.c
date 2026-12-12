/*
 * @Author: Renascent Adore lizaterop@gmail.com
 * @Date: 2026-12
 * @LastEditors: Renascent Adore lizaterop@gmail.com
 * @LastEditTime: 2026-12
 * @Description: 热重载与接口调用并发协议测试
 * Copyright (c) 2026 by lizaterop@gmail.com, All Rights Reserved.
 */

#include "test_harness.h"
#include "test_support.h"

#include <stdatomic.h>

typedef struct concurrent_delay
{
    CCPLUGIN plugin;
    _Atomic CCBOOL done;
} CONCURRENT_DELAY;

typedef struct concurrent_reload
{
    CCPLUGIN old_plugin;
    CCINT32 result;
    _Atomic CCBOOL done;
} CONCURRENT_RELOAD;

static void concurrent_delay_call(void *data, CCThread id)
{
    CC_UNUSED(id);
    CONCURRENT_DELAY *call = (CONCURRENT_DELAY *)data;
    CC_UNUSED(test_delay(call->plugin, 100000));
    atomic_store_explicit(&call->done, CCTRUE, memory_order_release);
}

static void concurrent_reload_call(void *data, CCThread id)
{
    CC_UNUSED(id);
    CONCURRENT_RELOAD *reload = (CONCURRENT_RELOAD *)data;
    reload->result = test_reload_fixture(
        reload->old_plugin, "lifecycle_v2", 0
    );
    atomic_store_explicit(&reload->done, CCTRUE, memory_order_release);
}

void test_concurrency_suite(TEST_REPORT *report)
{
    TEST_REPORT suite = { 0 };
    test_case(&suite, "PLG-CONC-001", "热重载等待在途调用并拒绝新调用");

    CCPLUGIN plugin = test_import_fixture("lifecycle_v1");
    test_check(&suite, plugin != NULL, "PLG-CONC-001", "插件加载失败");
    if (!plugin)
    {
        test_suite_result("CONCURRENCY", &suite);
        report->checks += suite.checks;
        report->failures += suite.failures;
        return;
    }

    CONCURRENT_DELAY delay = {
        .plugin = plugin
    };
    atomic_init(&delay.done, CCFALSE);
    CCThread delay_thread = cc_thread_create(concurrent_delay_call, &delay);
    ccsleep(10000);

    CONCURRENT_RELOAD reload = {
        .old_plugin = plugin
    };
    atomic_init(&reload.done, CCFALSE);
    CCThread reload_thread = cc_thread_create(concurrent_reload_call, &reload);
    ccsleep(10000);

    TEST_PROBE_CTX probe = { 0 };
    test_check(
        &suite,
        test_probe(plugin, &probe) != 0,
        "PLG-CONC-001",
        "热重载期间仍然接受了新调用"
    );

    cc_thread_wait(reload_thread, 0);
    cc_thread_wait(delay_thread, 0);
    test_check(
        &suite,
        atomic_load_explicit(&delay.done, memory_order_acquire),
        "PLG-CONC-001",
        "在途调用没有完成"
    );
    test_check_u64(
        &suite, reload.result, CC_PLUGIN_OK,
        "PLG-CONC-001", "并发热重载失败"
    );
    if (reload.result == CC_PLUGIN_OK)
    {
        probe = (TEST_PROBE_CTX){ 0 };
        test_check_u64(
            &suite, test_probe(plugin, &probe), 0,
            "PLG-CONC-001", "原地重载后接口调用失败"
        );
        test_check_u64(
            &suite, probe.marker, 2,
            "PLG-CONC-001", "并发热重载没有切换到新版本"
        );
        test_check_u64(
            &suite, cc_plugin_release(plugin), 0,
            "PLG-CONC-001", "重载后插件释放失败"
        );
    }

    test_case(&suite, "PLG-CONC-002", "热重载期间拒绝释放旧插件");
    plugin = test_import_fixture("lifecycle_v1");
    test_check(&suite, plugin != NULL, "PLG-CONC-002", "插件加载失败");
    if (plugin)
    {
        delay = (CONCURRENT_DELAY){
            .plugin = plugin
        };
        atomic_init(&delay.done, CCFALSE);
        delay_thread = cc_thread_create(concurrent_delay_call, &delay);
        ccsleep(10000);

        reload = (CONCURRENT_RELOAD){
            .old_plugin = plugin
        };
        atomic_init(&reload.done, CCFALSE);
        reload_thread = cc_thread_create(concurrent_reload_call, &reload);
        ccsleep(10000);

        test_check(
            &suite,
            cc_plugin_release(plugin) != 0,
            "PLG-CONC-002",
            "热重载期间不应允许释放旧插件"
        );

        cc_thread_wait(reload_thread, 0);
        cc_thread_wait(delay_thread, 0);
        test_check_u64(
            &suite, reload.result, CC_PLUGIN_OK,
            "PLG-CONC-002", "并发热重载失败"
        );
        if (reload.result == CC_PLUGIN_OK)
        {
            test_check_u64(
                &suite, cc_plugin_release(plugin), 0,
                "PLG-CONC-002", "重载后插件释放失败"
            );
        }
    }

    test_suite_result("CONCURRENCY", &suite);
    report->checks += suite.checks;
    report->failures += suite.failures;
}
