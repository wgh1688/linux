// SPDX-License-Identifier: GPL-2.0-only

#include <kunit/test.h>
#include <linux/bsearch.h>

static int cmp_int(const void *a, const void *b)
{
	return *(const int *)a - *(const int *)b;
}

static void bsearch_found_test(struct kunit *test)
{
	int arr[] = { 1, 2, 3, 5, 8, 13, 21, 34, 55, 89 };
	int key;
	int *result;

	key = 1;
	result = bsearch(&key, arr, ARRAY_SIZE(arr), sizeof(int), cmp_int);
	KUNIT_ASSERT_NOT_NULL(test, result);
	KUNIT_EXPECT_EQ(test, 1, *result);

	key = 13;
	result = bsearch(&key, arr, ARRAY_SIZE(arr), sizeof(int), cmp_int);
	KUNIT_ASSERT_NOT_NULL(test, result);
	KUNIT_EXPECT_EQ(test, 13, *result);

	key = 89;
	result = bsearch(&key, arr, ARRAY_SIZE(arr), sizeof(int), cmp_int);
	KUNIT_ASSERT_NOT_NULL(test, result);
	KUNIT_EXPECT_EQ(test, 89, *result);
}

static void bsearch_not_found_test(struct kunit *test)
{
	int arr[] = { 1, 2, 3, 5, 8, 13, 21, 34, 55, 89 };
	int key;
	int *result;

	key = 0;
	result = bsearch(&key, arr, ARRAY_SIZE(arr), sizeof(int), cmp_int);
	KUNIT_EXPECT_NULL(test, result);

	key = 4;
	result = bsearch(&key, arr, ARRAY_SIZE(arr), sizeof(int), cmp_int);
	KUNIT_EXPECT_NULL(test, result);

	key = 100;
	result = bsearch(&key, arr, ARRAY_SIZE(arr), sizeof(int), cmp_int);
	KUNIT_EXPECT_NULL(test, result);
}

static void bsearch_single_element_test(struct kunit *test)
{
	int arr[] = { 42 };
	int key;
	int *result;

	key = 42;
	result = bsearch(&key, arr, 1, sizeof(int), cmp_int);
	KUNIT_ASSERT_NOT_NULL(test, result);
	KUNIT_EXPECT_EQ(test, 42, *result);

	key = 43;
	result = bsearch(&key, arr, 1, sizeof(int), cmp_int);
	KUNIT_EXPECT_NULL(test, result);
}

static void bsearch_empty_array_test(struct kunit *test)
{
	int arr[] = { 1 };
	int key = 1;
	int *result;

	result = bsearch(&key, arr, 0, sizeof(int), cmp_int);
	KUNIT_EXPECT_NULL(test, result);
}

static void bsearch_two_elements_test(struct kunit *test)
{
	int arr[] = { 10, 20 };
	int key;
	int *result;

	key = 10;
	result = bsearch(&key, arr, 2, sizeof(int), cmp_int);
	KUNIT_ASSERT_NOT_NULL(test, result);
	KUNIT_EXPECT_EQ(test, 10, *result);

	key = 20;
	result = bsearch(&key, arr, 2, sizeof(int), cmp_int);
	KUNIT_ASSERT_NOT_NULL(test, result);
	KUNIT_EXPECT_EQ(test, 20, *result);

	key = 15;
	result = bsearch(&key, arr, 2, sizeof(int), cmp_int);
	KUNIT_EXPECT_NULL(test, result);
}

static struct kunit_case bsearch_test_cases[] = {
	KUNIT_CASE(bsearch_found_test),
	KUNIT_CASE(bsearch_not_found_test),
	KUNIT_CASE(bsearch_single_element_test),
	KUNIT_CASE(bsearch_empty_array_test),
	KUNIT_CASE(bsearch_two_elements_test),
	{}
};

static struct kunit_suite bsearch_test_suite = {
	.name = "lib_bsearch",
	.test_cases = bsearch_test_cases,
};

kunit_test_suites(&bsearch_test_suite);

MODULE_DESCRIPTION("bsearch() KUnit test suite");
MODULE_LICENSE("GPL");
