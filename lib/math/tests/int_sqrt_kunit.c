// SPDX-License-Identifier: GPL-2.0-only

#include <kunit/test.h>
#include <linux/math.h>

struct int_sqrt_test_case {
	unsigned long input;
	unsigned long expected;
	const char *name;
};

static const struct int_sqrt_test_case int_sqrt_cases[] = {
	{ 0, 0, "zero" },
	{ 1, 1, "one" },
	{ 2, 1, "two" },
	{ 3, 1, "three" },
	{ 4, 2, "four (perfect square)" },
	{ 8, 2, "eight" },
	{ 9, 3, "nine (perfect square)" },
	{ 15, 3, "fifteen" },
	{ 16, 4, "sixteen (perfect square)" },
	{ 24, 4, "twenty-four" },
	{ 25, 5, "twenty-five (perfect square)" },
	{ 99, 9, "ninety-nine" },
	{ 100, 10, "hundred (perfect square)" },
	{ 10000, 100, "ten-thousand (perfect square)" },
	{ 1000000, 1000, "million (perfect square)" },
	{ 2147483647UL, 46340, "INT_MAX" },
};

static void get_int_sqrt_desc(const struct int_sqrt_test_case *tc, char *desc)
{
	strscpy(desc, tc->name, KUNIT_PARAM_DESC_SIZE);
}

KUNIT_ARRAY_PARAM(int_sqrt, int_sqrt_cases, get_int_sqrt_desc);

static void int_sqrt_test(struct kunit *test)
{
	const struct int_sqrt_test_case *tc = test->param_value;

	KUNIT_EXPECT_EQ(test, tc->expected, int_sqrt(tc->input));
}

static void int_sqrt_perfect_squares_test(struct kunit *test)
{
	unsigned long i;

	for (i = 0; i <= 100; i++)
		KUNIT_EXPECT_EQ(test, i, int_sqrt(i * i));
}

static struct kunit_case int_sqrt_test_cases[] = {
	KUNIT_CASE_PARAM(int_sqrt_test, int_sqrt_gen_params),
	KUNIT_CASE(int_sqrt_perfect_squares_test),
	{}
};

static struct kunit_suite int_sqrt_test_suite = {
	.name = "math-int_sqrt",
	.test_cases = int_sqrt_test_cases,
};

kunit_test_suites(&int_sqrt_test_suite);

MODULE_DESCRIPTION("math.int_sqrt KUnit test suite");
MODULE_LICENSE("GPL");
