/*
 * @Author: Renascent Adore lizaterop@gmail.com
 * @Date: 2026-12
 * @LastEditors: Renascent Adore lizaterop@gmail.com
 * @LastEditTime: 2026-12
 * @Description: 插件协议测试断言与结果统计
 * Copyright (c) 2026 by lizaterop@gmail.com, All Rights Reserved.
 */

#include "test_harness.h"

#include <stdio.h>

void test_case(TEST_REPORT *report, const char *id, const char *name)
{
    if (!report) return;
    printf("[ RUN      ] %s %s\n", id, name);
}

void test_check(
    TEST_REPORT *report,
    CCBOOL condition,
    const char *id,
    const char *message
)
{
    if (!report) return;
    report->checks++;
    if (condition) return;
    report->failures++;
    printf("[   FAIL   ] %s %s\n", id, message);
}

void test_check_u64(
    TEST_REPORT *report,
    CCUINT64 actual,
    CCUINT64 expected,
    const char *id,
    const char *message
)
{
    if (!report) return;
    report->checks++;
    if (actual == expected) return;
    report->failures++;
    printf(
        "[   FAIL   ] %s %s，实际=%llu，期望=%llu\n",
        id, message, actual, expected
    );
}

void test_suite_result(const char *name, TEST_REPORT *report)
{
    if (!report) return;
    printf(
        "[ SUITE    ] %s，检查=%u，失败=%u\n",
        name, report->checks, report->failures
    );
}
