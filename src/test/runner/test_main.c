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

#include <stdio.h>
#include <string.h>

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
    if (strcmp(suite, "ALL") == 0 || strcmp(suite, "IMPORT") == 0)
        test_import_suite(&report);
    if (strcmp(suite, "ALL") == 0 || strcmp(suite, "DISPATCH") == 0)
        test_dispatch_suite(&report);
    if (strcmp(suite, "ALL") == 0 || strcmp(suite, "DEPENDENCY") == 0)
        test_dependency_suite(&report);
    if (strcmp(suite, "ALL") == 0 || strcmp(suite, "RELEASE") == 0)
        test_release_suite(&report);
    if (strcmp(suite, "ALL") == 0 || strcmp(suite, "RELOAD") == 0)
        test_reload_suite(&report);
    if (strcmp(suite, "ALL") == 0 || strcmp(suite, "CONCURRENCY") == 0)
        test_concurrency_suite(&report);
    if (strcmp(suite, "ALL") == 0 || strcmp(suite, "INVALID") == 0)
        test_invalid_suite(&report);

    if (report.checks == 0)
    {
        printf("未知测试套件：%s\n", suite);
        return 2;
    }

    test_suite_result("TOTAL", &report);
    return report.failures ? 1 : 0;
}
