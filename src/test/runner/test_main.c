/*
 * @Author: Renascent Adore lizaterop@gmail.com
 * @Date: 2026-12
 * @LastEditors: Renascent Adore lizaterop@gmail.com
 * @LastEditTime: 2026-12
 * @Description: 插件协议测试入口
 * Copyright (c) 2026 by lizaterop@gmail.com, All Rights Reserved.
 */

#include "test_harness.h"
#include "test_support.h"

#include <color_print.h>

void test_import_suite(TEST_REPORT *report);
void test_dispatch_suite(TEST_REPORT *report);
void test_dependency_suite(TEST_REPORT *report);
void test_release_suite(TEST_REPORT *report);
void test_reload_suite(TEST_REPORT *report);
void test_concurrency_suite(TEST_REPORT *report);
void test_invalid_suite(TEST_REPORT *report);

int main(int argc, char **argv)
{
    const char *suite = argc > 1 ? argv[1] : "ALL";
    test_argv0 = argv[0];
    TEST_REPORT report = { 0 };

    if (!suite || !*suite) suite = "ALL";
    if (test_str_equal(suite, "ALL") || test_str_equal(suite, "IMPORT"))
        test_import_suite(&report);
    if (test_str_equal(suite, "ALL") || test_str_equal(suite, "DISPATCH"))
        test_dispatch_suite(&report);
    if (test_str_equal(suite, "ALL") || test_str_equal(suite, "DEPENDENCY"))
        test_dependency_suite(&report);
    if (test_str_equal(suite, "ALL") || test_str_equal(suite, "RELEASE"))
        test_release_suite(&report);
    if (test_str_equal(suite, "ALL") || test_str_equal(suite, "RELOAD"))
        test_reload_suite(&report);
    if (test_str_equal(suite, "ALL") || test_str_equal(suite, "CONCURRENCY"))
        test_concurrency_suite(&report);
    if (test_str_equal(suite, "ALL") || test_str_equal(suite, "INVALID"))
        test_invalid_suite(&report);

    if (report.checks == 0)
    {
        color_print(
            CC_TEXT_COLOR(CC_RED, CC_DEFAULT) "未知测试套件：%s\n",
            suite
        );
        return 2;
    }

    test_suite_result("TOTAL", &report);
    return report.failures ? 1 : 0;
}
