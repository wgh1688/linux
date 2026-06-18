// SPDX-License-Identifier: GPL-2.0-only

#include <kunit/test.h>
#include <linux/gcd.h>

struct gcd_test_case {
	unsigned long a;
	unsigned long b;
	unsigned long expected;
	const char *name;
};

static const struct gcd_test_case gcd_cases[] = {
	{ 0, 0, 0, "both zero" },
	{ 0, 5, 5, "a is zero" },
	{ 5, 0, 5, "b is zero" },
	{ 1, 1, 1, "both one" },
	{ 1, 7, 1, "a is one" },
	{ 13, 1, 1, "b is one" },
	{ 6, 4, 2, "simple common factor" },
	{ 12, 8, 4, "twelve and eight" },
	{ 54, 24, 6, "fifty-four and twenty-four" },
	{ 48, 18, 6, "forty-eight and eighteen" },
	{ 7, 13, 1, "two primes" },
	{ 17, 31, 1, "larger primes" },
	{ 100, 75, 25, "hundred and seventy-five" },
	{ 1000000, 500000, 500000, "large even numbers" },
	{ 14, 14, 14, "equal values" },
	{ 270, 192, 6, "classic example" },
	{ ULONG_MAX, 1, 1, "max and one" },
	{ ULONG_MAX, ULONG_MAX, ULONG_MAX, "both max" },
};

static void get_gcd_desc(const struct gcd_test_case *tc, char *desc)
{
	strscpy(desc, tc->name, KUNIT_PARAM_DESC_SIZE);
}

KUNIT_ARRAY_PARAM(gcd, gcd_cases, get_gcd_desc);

static void gcd_test(struct kunit *test)
{
	const struct gcd_test_case *tc = test->param_value;

	KUNIT_EXPECT_EQ(test, tc->expected, gcd(tc->a, tc->b));
}

static void gcd_commutative_test(struct kunit *test)
{
	KUNIT_EXPECT_EQ(test, gcd(12, 8), gcd(8, 12));
	KUNIT_EXPECT_EQ(test, gcd(54, 24), gcd(24, 54));
	KUNIT_EXPECT_EQ(test, gcd(100, 75), gcd(75, 100));
	KUNIT_EXPECT_EQ(test, gcd(0, 5), gcd(5, 0));
}

static struct kunit_case gcd_test_cases[] = {
	KUNIT_CASE_PARAM(gcd_test, gcd_gen_params),
	KUNIT_CASE(gcd_commutative_test),
	{}
};

static struct kunit_suite gcd_test_suite = {
	.name = "math-gcd",
	.test_cases = gcd_test_cases,
};

kunit_test_suites(&gcd_test_suite);

MODULE_DESCRIPTION("math.gcd KUnit test suite");
MODULE_LICENSE("GPL");
