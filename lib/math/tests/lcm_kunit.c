// SPDX-License-Identifier: GPL-2.0-only

#include <kunit/test.h>
#include <linux/lcm.h>

struct lcm_test_case {
	unsigned long a;
	unsigned long b;
	unsigned long expected;
	const char *name;
};

static const struct lcm_test_case lcm_cases[] = {
	{ 0, 0, 0, "both zero" },
	{ 0, 5, 0, "a is zero" },
	{ 5, 0, 0, "b is zero" },
	{ 1, 1, 1, "both one" },
	{ 1, 7, 7, "a is one" },
	{ 13, 1, 13, "b is one" },
	{ 4, 6, 12, "four and six" },
	{ 12, 8, 24, "twelve and eight" },
	{ 3, 5, 15, "coprimes" },
	{ 7, 13, 91, "two primes" },
	{ 6, 6, 6, "equal values" },
	{ 21, 6, 42, "twenty-one and six" },
};

static void get_lcm_desc(const struct lcm_test_case *tc, char *desc)
{
	strscpy(desc, tc->name, KUNIT_PARAM_DESC_SIZE);
}

KUNIT_ARRAY_PARAM(lcm, lcm_cases, get_lcm_desc);

static void lcm_test(struct kunit *test)
{
	const struct lcm_test_case *tc = test->param_value;

	KUNIT_EXPECT_EQ(test, tc->expected, lcm(tc->a, tc->b));
}

static void lcm_commutative_test(struct kunit *test)
{
	KUNIT_EXPECT_EQ(test, lcm(4, 6), lcm(6, 4));
	KUNIT_EXPECT_EQ(test, lcm(12, 8), lcm(8, 12));
	KUNIT_EXPECT_EQ(test, lcm(21, 6), lcm(6, 21));
}

static void lcm_not_zero_test(struct kunit *test)
{
	KUNIT_EXPECT_EQ(test, 12UL, lcm_not_zero(4, 6));
	KUNIT_EXPECT_EQ(test, 5UL, lcm_not_zero(0, 5));
	KUNIT_EXPECT_EQ(test, 5UL, lcm_not_zero(5, 0));
	KUNIT_EXPECT_EQ(test, 6UL, lcm_not_zero(6, 6));
}

static struct kunit_case lcm_test_cases[] = {
	KUNIT_CASE_PARAM(lcm_test, lcm_gen_params),
	KUNIT_CASE(lcm_commutative_test),
	KUNIT_CASE(lcm_not_zero_test),
	{}
};

static struct kunit_suite lcm_test_suite = {
	.name = "math-lcm",
	.test_cases = lcm_test_cases,
};

kunit_test_suites(&lcm_test_suite);

MODULE_DESCRIPTION("math.lcm KUnit test suite");
MODULE_LICENSE("GPL");
