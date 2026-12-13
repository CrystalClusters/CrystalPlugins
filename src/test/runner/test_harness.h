/*
 * @Author: Renascent Adore lizaterop@gmail.com
 * @Date: 2026-12
 * @LastEditors: Renascent Adore lizaterop@gmail.com
 * @LastEditTime: 2026-12
 * @Description: 插件协议测试断言与结果统计
 * Copyright (c) 2026 by lizaterop@gmail.com, All Rights Reserved.
 */

#ifndef _INCLUDE_TEST_HARNESS_H_
#define _INCLUDE_TEST_HARNESS_H_

#include <crystal_cluster.h>

typedef struct test_report
{
    CCUINT32 checks;
    CCUINT32 failures;
} TEST_REPORT;

void test_case(TEST_REPORT *report, const char *id, const char *name);
void test_check(
    TEST_REPORT *report,
    CCBOOL condition,
    const char *id,
    const char *message
);
void test_check_u64(
    TEST_REPORT *report,
    CCUINT64 actual,
    CCUINT64 expected,
    const char *id,
    const char *message
);
void test_suite_result(const char *name, TEST_REPORT *report);
CCBOOL test_str_equal(const char *a, const char *b);

#endif
