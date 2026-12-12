/*
 * @Author: Renascent Adore lizaterop@gmail.com
 * @Date: 2026-12
 * @LastEditors: Renascent Adore lizaterop@gmail.com
 * @LastEditTime: 2026-12
 * @Description: 插件中间人函数协议测试
 * Copyright (c) 2026 by lizaterop@gmail.com, All Rights Reserved.
 */

#include "test_harness.h"
#include "test_support.h"

void test_dispatch_suite(TEST_REPORT *report)
{
    TEST_REPORT suite = { 0 };
    CCPLUGIN plugin = test_import_fixture("lifecycle_v1");
    test_case(&suite, "PLG-DISPATCH-001", "调用接口并传递上下文");
    test_check(&suite, plugin != NULL, "PLG-DISPATCH-001", "插件加载失败");
    if (!plugin)
    {
        test_suite_result("DISPATCH", &suite);
        report->checks += suite.checks;
        report->failures += suite.failures;
        return;
    }

    test_check_u64(
        &suite, test_set_value(plugin, 42), 0,
        "PLG-DISPATCH-001", "设置值失败"
    );
    TEST_PROBE_CTX probe = { 0 };
    test_check_u64(
        &suite, test_probe(plugin, &probe), 0,
        "PLG-DISPATCH-001", "读取状态失败"
    );
    test_check_u64(
        &suite, probe.value, 42,
        "PLG-DISPATCH-001", "接口上下文没有正确传递"
    );

    test_case(&suite, "PLG-DISPATCH-002", "拒绝非法接口索引");
    test_check(
        &suite,
        cc_plugin_dispatch(NULL, 0, 0, NULL) != 0,
        "PLG-DISPATCH-002",
        "空句柄不应调用成功"
    );
    test_check(
        &suite,
        cc_plugin_dispatch(plugin, 1, 0, NULL) != 0,
        "PLG-DISPATCH-002",
        "非法接口组不应调用成功"
    );
    test_check(
        &suite,
        cc_plugin_dispatch(plugin, 0, 99, NULL) != 0,
        "PLG-DISPATCH-002",
        "非法接口索引不应调用成功"
    );
    test_check(
        &suite,
        cc_plugin_dispatch(plugin, 0, TEST_API_PROBE, NULL) != 0,
        "PLG-DISPATCH-002",
        "空上下文不应被探测接口接受"
    );

    test_check_u64(
        &suite, cc_plugin_release(plugin), 0,
        "PLG-DISPATCH-002", "插件释放失败"
    );
    test_suite_result("DISPATCH", &suite);
    report->checks += suite.checks;
    report->failures += suite.failures;
}
