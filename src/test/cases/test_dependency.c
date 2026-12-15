/*
 * @Author: Renascent Adore lizaterop@gmail.com
 * @Date: 2026-12
 * @LastEditors: Renascent Adore lizaterop@gmail.com
 * @LastEditTime: 2026-12
 * @Description: 依赖插件调用、稳定句柄协议测试
 * Copyright (c) 2026 by lizaterop@gmail.com, All Rights Reserved.
 */

#include "test_harness.h"
#include "test_support.h"

static CCPLUGIN import_dependent_on_stack(CCPLUGIN dependency)
{
    CCPLUGIN stack_list[4] = { dependency, NULL, NULL, NULL };
    CCPLUGINDEPENDS stack_depends = {
        .depends_count = 1,
        .depends = stack_list
    };
    return test_import_fixture_depends("dependent", &stack_depends);
}

static void clobber_stack_frame(void)
{
    volatile CCUINT8 trash[256];
    for (CCUINT32 i = 0; i < sizeof(trash); i++)
        trash[i] = 0xA5;
}

void test_dependency_suite(TEST_REPORT *report)
{
    TEST_REPORT suite = { 0 };
    test_case(&suite, "PLG-DEPEND-001", "依赖方通过服务表调用原地重载插件");

    CCPLUGIN dependency = test_import_fixture("lifecycle_v1");
    test_check(
        &suite, dependency != NULL,
        "PLG-DEPEND-001", "被依赖插件加载失败"
    );
    if (!dependency)
    {
        test_suite_result("DEPENDENCY", &suite);
        report->checks += suite.checks;
        report->failures += suite.failures;
        return;
    }

    test_check_u64(
        &suite, test_set_value(dependency, 42), 0,
        "PLG-DEPEND-001", "设置被依赖插件状态失败"
    );

    CCPLUGIN dependency_list[] = { dependency };
    CCPLUGINDEPENDS depends = {
        .depends_count = 1,
        .depends = dependency_list
    };
    CCPLUGIN dependent = test_import_fixture_depends("dependent", &depends);
    test_check(
        &suite, dependent != NULL,
        "PLG-DEPEND-001", "依赖插件加载失败"
    );
    if (!dependent)
    {
        test_check_u64(
            &suite, cc_plugin_release(dependency), 0,
            "PLG-DEPEND-001", "被依赖插件释放失败"
        );
        test_suite_result("DEPENDENCY", &suite);
        report->checks += suite.checks;
        report->failures += suite.failures;
        return;
    }

    TEST_DEPENDENCY_CTX value = { 0 };
    test_check_u64(
        &suite, test_dependency_value(dependent, &value), 0,
        "PLG-DEPEND-001", "依赖接口调用失败"
    );
    test_check_u64(
        &suite, value.marker, 1,
        "PLG-DEPEND-001", "依赖插件初始版本不正确"
    );
    test_check_u64(
        &suite, value.value, 42,
        "PLG-DEPEND-001", "依赖插件状态不正确"
    );

    test_check_u64(
        &suite, test_reload_fixture(dependency, "lifecycle_v2", 1000),
        CC_PLUGIN_OK, "PLG-DEPEND-001", "被依赖插件热重载失败"
    );

    value = (TEST_DEPENDENCY_CTX){ 0 };
    test_check_u64(
        &suite, test_dependency_value(dependent, &value), 0,
        "PLG-DEPEND-001", "重载后依赖接口调用失败"
    );
    test_check_u64(
        &suite, value.marker, 2,
        "PLG-DEPEND-001", "依赖方没有看到重载后的实现"
    );
    test_check_u64(
        &suite, value.value, 42,
        "PLG-DEPEND-001", "重载后依赖插件状态不正确"
    );

    test_check_u64(
        &suite, cc_plugin_release(dependent), 0,
        "PLG-DEPEND-001", "依赖插件释放失败"
    );
    test_check_u64(
        &suite, cc_plugin_release(dependency), 0,
        "PLG-DEPEND-001", "被依赖插件释放失败"
    );

    test_case(&suite, "PLG-DEPEND-002", "栈上依赖描述失效后依赖插件自身热重载");
    dependency = test_import_fixture("lifecycle_v1");
    test_check(
        &suite, dependency != NULL,
        "PLG-DEPEND-002", "被依赖插件加载失败"
    );
    if (dependency)
    {
        test_check_u64(
            &suite, test_set_value(dependency, 99), 0,
            "PLG-DEPEND-002", "设置被依赖插件状态失败"
        );
        dependent = import_dependent_on_stack(dependency);
        clobber_stack_frame();
        test_check(
            &suite, dependent != NULL,
            "PLG-DEPEND-002", "栈依赖导入插件失败"
        );
        if (dependent)
        {
            test_check_u64(
                &suite, test_reload_fixture(dependent, "future_v9", 1000),
                CC_PLUGIN_OK, "PLG-DEPEND-002", "依赖插件自身热重载失败"
            );
            TEST_PROBE_CTX self_probe = { 0 };
            test_check_u64(
                &suite, test_probe(dependent, &self_probe), 0,
                "PLG-DEPEND-002", "重载后自身探测失败"
            );
            test_check_u64(
                &suite, self_probe.marker, 9,
                "PLG-DEPEND-002", "依赖插件版本未切换到 v9"
            );
            value = (TEST_DEPENDENCY_CTX){ 0 };
            test_check_u64(
                &suite, test_dependency_value(dependent, &value), 0,
                "PLG-DEPEND-002", "依赖插件自身重载后调用依赖失败"
            );
            test_check_u64(
                &suite, value.marker, 1,
                "PLG-DEPEND-002", "被依赖插件版本读取错误"
            );
            test_check_u64(
                &suite, value.value, 99,
                "PLG-DEPEND-002", "被依赖插件状态读取错误"
            );
            test_check_u64(
                &suite, cc_plugin_release(dependent), 0,
                "PLG-DEPEND-002", "依赖插件释放失败"
            );
        }
        test_check_u64(
            &suite, cc_plugin_release(dependency), 0,
            "PLG-DEPEND-002", "被依赖插件释放失败"
        );
    }

    test_suite_result("DEPENDENCY", &suite);
    report->checks += suite.checks;
    report->failures += suite.failures;
}
