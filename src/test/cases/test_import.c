/*
 * @Author: Renascent Adore lizaterop@gmail.com
 * @Date: 2026-12
 * @LastEditors: Renascent Adore lizaterop@gmail.com
 * @LastEditTime: 2026-12
 * @Description: 插件加载、信息协议测试
 * Copyright (c) 2026 by lizaterop@gmail.com, All Rights Reserved.
 */

#include "test_harness.h"
#include "test_support.h"

void test_import_suite(TEST_REPORT *report)
{
    TEST_REPORT suite = { 0 };

    test_case(&suite, "PLG-IMPORT-001", "加载并读取插件信息");
    CCPLUGIN plugin = test_import_fixture("lifecycle_v1");
    test_check(&suite, plugin != NULL, "PLG-IMPORT-001", "插件加载失败");
    if (!plugin)
    {
        test_suite_result("IMPORT", &suite);
        report->checks += suite.checks;
        report->failures += suite.failures;
        return;
    }

    CCPLUGININFO info = cc_plugin_info(plugin);
    test_check(
        &suite,
        test_str_equal(info.plugin_name, TEST_PLUGIN_NAME),
        "PLG-IMPORT-001",
        "插件名称不正确"
    );
    test_check_u64(
        &suite, info.plugin_ver_minor, 1,
        "PLG-IMPORT-001", "插件版本不正确"
    );

    TEST_PROBE_CTX probe = { 0 };
    test_check_u64(
        &suite, test_probe(plugin, &probe), 0,
        "PLG-IMPORT-001", "初始接口调用失败"
    );
    test_check_u64(
        &suite, probe.marker, 1,
        "PLG-IMPORT-001", "初始状态标记不正确"
    );
    test_check_u64(
        &suite, probe.value, 0,
        "PLG-IMPORT-001", "初始值不正确"
    );
    test_check_u64(
        &suite, cc_plugin_release(plugin), 0,
        "PLG-IMPORT-001", "插件释放失败"
    );

    test_case(&suite, "PLG-IMPORT-002", "拒绝不存在的插件路径");
    plugin = test_import_fixture("missing_plugin");
    test_check(
        &suite, plugin == NULL,
        "PLG-IMPORT-002", "不存在的插件不应加载成功"
    );

    test_case(&suite, "PLG-IMPORT-003", "复用脏内存块后句柄、上下文正常清零");
    CCUINT64 small_size = 64;
    CCUINT64 large_size = sizeof(CCHOST_CTX) + 64;
    CCUINT8 *dirty_small = (CCUINT8 *)ccalloc(NULL, small_size, "脏句柄块");
    CCUINT8 *dirty_large = (CCUINT8 *)ccalloc(NULL, large_size, "脏运行时块");
    if (dirty_small)
    {
        for (CCUINT64 i = 0; i < small_size; i++)
            dirty_small[i] = 0xFF;
        ccalloc(dirty_small, 0, NULL);
    }
    if (dirty_large)
    {
        for (CCUINT64 i = 0; i < large_size; i++)
            dirty_large[i] = 0xFF;
        ccalloc(dirty_large, 0, NULL);
    }
    plugin = test_import_fixture("lifecycle_v1");
    test_check(&suite, plugin != NULL, "PLG-IMPORT-003", "脏块复用后加载失败");
    if (plugin)
    {
        probe = (TEST_PROBE_CTX){ 0 };
        test_check_u64(
            &suite, test_probe(plugin, &probe), 0,
            "PLG-IMPORT-003", "脏块复用后接口分发失败"
        );
        test_check_u64(
            &suite, cc_plugin_release(plugin), 0,
            "PLG-IMPORT-003", "脏块复用后插件释放失败"
        );
    }

    test_case(&suite, "PLG-IMPORT-004", "传入绝对路径时不受 argv_0 影响");
    char *abs_path = ccpath_resolve("test_plugins/lifecycle_v1.plg", NULL);
    test_check(&suite, abs_path != NULL, "PLG-IMPORT-004", "解析测试插件绝对路径失败");
    if (abs_path)
    {
        plugin = cc_plugin_import(abs_path, test_argv0, NULL);
        test_check(&suite, plugin != NULL, "PLG-IMPORT-004", "绝对路径叠加 argv_0 加载失败");
        if (plugin)
        {
            probe = (TEST_PROBE_CTX){ 0 };
            test_check_u64(
                &suite, test_probe(plugin, &probe), 0,
                "PLG-IMPORT-004", "绝对路径插件探测失败"
            );
            test_check_u64(
                &suite, cc_plugin_release(plugin), 0,
                "PLG-IMPORT-004", "绝对路径插件释放失败"
            );
        }
        ccalloc(abs_path, 0, NULL);
    }

    test_suite_result("IMPORT", &suite);
    report->checks += suite.checks;
    report->failures += suite.failures;
}
