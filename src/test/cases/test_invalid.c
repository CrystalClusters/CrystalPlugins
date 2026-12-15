/*
 * @Author: Renascent Adore lizaterop@gmail.com
 * @Date: 2026-12
 * @LastEditors: Renascent Adore lizaterop@gmail.com
 * @LastEditTime: 2026-12
 * @Description: 非法插件、非法热重载条件测试
 * Copyright (c) 2026 by lizaterop@gmail.com, All Rights Reserved.
 */

#include "test_harness.h"
#include "test_support.h"

static void test_plugin_rejected(
    TEST_REPORT *report,
    const char *name,
    const char *id
)
{
    CCPLUGIN plugin = test_import_fixture(name);
    test_check(
        report, plugin == NULL, id,
        "非法插件不应加载成功"
    );
}

void test_invalid_suite(TEST_REPORT *report)
{
    TEST_REPORT suite = { 0 };

    test_case(&suite, "PLG-INVALID-001", "拒绝缺少清理接口的插件");
    test_plugin_rejected(&suite, "missing_clear", "PLG-INVALID-001");

    test_case(&suite, "PLG-INVALID-002", "拒绝无效接口表");
    test_plugin_rejected(&suite, "invalid_api", "PLG-INVALID-002");

    test_case(&suite, "PLG-INVALID-003", "拒绝不可迁移插件重载");
    CCPLUGIN plugin = test_import_fixture("no_move");
    test_check(
        &suite, plugin != NULL,
        "PLG-INVALID-003", "不可迁移插件加载失败"
    );
    if (plugin)
    {
        test_check(
            &suite,
            test_reload_fixture(plugin, "lifecycle_v2", 1000) != CC_PLUGIN_OK,
            "PLG-INVALID-003",
            "不可迁移插件不应热重载"
        );
        test_check_u64(
            &suite, cc_plugin_release(plugin), 0,
            "PLG-INVALID-003", "旧插件释放失败"
        );
    }

    test_case(&suite, "PLG-INVALID-004", "拒绝限制热重载的接口组");
    plugin = test_import_fixture("restricted");
    test_check(
        &suite, plugin != NULL,
        "PLG-INVALID-004", "限制重载插件加载失败"
    );
    if (plugin)
    {
        test_check(
            &suite,
            test_reload_fixture(plugin, "lifecycle_v2", 1000) != CC_PLUGIN_OK,
            "PLG-INVALID-004",
            "prop=1 的插件不应热重载"
        );
        test_check_u64(
            &suite, cc_plugin_release(plugin), 0,
            "PLG-INVALID-004", "旧插件释放失败"
        );
    }

    test_case(&suite, "PLG-INVALID-005", "拒绝空依赖数组的非法依赖描述");
    CCPLUGINDEPENDS invalid_depends = {
        .depends_count = 1,
        .depends = NULL
    };
    plugin = test_import_fixture_depends("dependent", &invalid_depends);
    test_check(
        &suite, plugin == NULL,
        "PLG-INVALID-005", "空依赖数组不应导入成功"
    );

    test_case(&suite, "PLG-INVALID-006", "拒绝空路径热重载参数");
    plugin = test_import_fixture("lifecycle_v1");
    test_check(&suite, plugin != NULL, "PLG-INVALID-006", "插件加载失败");
    if (plugin)
    {
        test_check_u64(
            &suite,
            cc_plugin_reload("", test_argv0, plugin, 1000),
            CC_PLUGIN_ERR_PARAM,
            "PLG-INVALID-006",
            "空路径应直接返回参数错误"
        );
        test_check_u64(
            &suite, cc_plugin_release(plugin), 0,
            "PLG-INVALID-006", "插件释放失败"
        );
    }

    test_suite_result("INVALID", &suite);
    report->checks += suite.checks;
    report->failures += suite.failures;
}
