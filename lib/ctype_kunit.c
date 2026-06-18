// SPDX-License-Identifier: GPL-2.0-only

#include <kunit/test.h>
#include <linux/ctype.h>

static void ctype_isdigit_test(struct kunit *test)
{
	int c;

	for (c = '0'; c <= '9'; c++)
		KUNIT_EXPECT_TRUE_MSG(test, isdigit(c), "'%c' should be digit", c);

	KUNIT_EXPECT_FALSE(test, isdigit('a'));
	KUNIT_EXPECT_FALSE(test, isdigit('Z'));
	KUNIT_EXPECT_FALSE(test, isdigit(' '));
	KUNIT_EXPECT_FALSE(test, isdigit('\0'));
}

static void ctype_isalpha_test(struct kunit *test)
{
	int c;

	for (c = 'a'; c <= 'z'; c++)
		KUNIT_EXPECT_TRUE_MSG(test, isalpha(c), "'%c' should be alpha", c);
	for (c = 'A'; c <= 'Z'; c++)
		KUNIT_EXPECT_TRUE_MSG(test, isalpha(c), "'%c' should be alpha", c);

	KUNIT_EXPECT_FALSE(test, isalpha('0'));
	KUNIT_EXPECT_FALSE(test, isalpha(' '));
	KUNIT_EXPECT_FALSE(test, isalpha('\n'));
}

static void ctype_isalnum_test(struct kunit *test)
{
	KUNIT_EXPECT_TRUE(test, isalnum('a'));
	KUNIT_EXPECT_TRUE(test, isalnum('Z'));
	KUNIT_EXPECT_TRUE(test, isalnum('0'));
	KUNIT_EXPECT_TRUE(test, isalnum('9'));
	KUNIT_EXPECT_FALSE(test, isalnum(' '));
	KUNIT_EXPECT_FALSE(test, isalnum('!'));
}

static void ctype_isupper_test(struct kunit *test)
{
	int c;

	for (c = 'A'; c <= 'Z'; c++)
		KUNIT_EXPECT_TRUE_MSG(test, isupper(c), "'%c' should be upper", c);

	KUNIT_EXPECT_FALSE(test, isupper('a'));
	KUNIT_EXPECT_FALSE(test, isupper('0'));
}

static void ctype_islower_test(struct kunit *test)
{
	int c;

	for (c = 'a'; c <= 'z'; c++)
		KUNIT_EXPECT_TRUE_MSG(test, islower(c), "'%c' should be lower", c);

	KUNIT_EXPECT_FALSE(test, islower('A'));
	KUNIT_EXPECT_FALSE(test, islower('0'));
}

static void ctype_isxdigit_test(struct kunit *test)
{
	int c;

	for (c = '0'; c <= '9'; c++)
		KUNIT_EXPECT_TRUE_MSG(test, isxdigit(c), "'%c' should be xdigit", c);
	for (c = 'a'; c <= 'f'; c++)
		KUNIT_EXPECT_TRUE_MSG(test, isxdigit(c), "'%c' should be xdigit", c);
	for (c = 'A'; c <= 'F'; c++)
		KUNIT_EXPECT_TRUE_MSG(test, isxdigit(c), "'%c' should be xdigit", c);

	KUNIT_EXPECT_FALSE(test, isxdigit('g'));
	KUNIT_EXPECT_FALSE(test, isxdigit('G'));
	KUNIT_EXPECT_FALSE(test, isxdigit(' '));
}

static void ctype_isspace_test(struct kunit *test)
{
	KUNIT_EXPECT_TRUE(test, isspace(' '));
	KUNIT_EXPECT_TRUE(test, isspace('\t'));
	KUNIT_EXPECT_TRUE(test, isspace('\n'));
	KUNIT_EXPECT_TRUE(test, isspace('\r'));
	KUNIT_EXPECT_TRUE(test, isspace('\f'));
	KUNIT_EXPECT_TRUE(test, isspace('\v'));
	KUNIT_EXPECT_FALSE(test, isspace('a'));
	KUNIT_EXPECT_FALSE(test, isspace('0'));
	KUNIT_EXPECT_FALSE(test, isspace('\0'));
}

static void ctype_ispunct_test(struct kunit *test)
{
	KUNIT_EXPECT_TRUE(test, ispunct('!'));
	KUNIT_EXPECT_TRUE(test, ispunct('@'));
	KUNIT_EXPECT_TRUE(test, ispunct('#'));
	KUNIT_EXPECT_TRUE(test, ispunct('.'));
	KUNIT_EXPECT_TRUE(test, ispunct(','));
	KUNIT_EXPECT_FALSE(test, ispunct('a'));
	KUNIT_EXPECT_FALSE(test, ispunct('0'));
	KUNIT_EXPECT_FALSE(test, ispunct(' '));
}

static void ctype_isprint_test(struct kunit *test)
{
	KUNIT_EXPECT_TRUE(test, isprint(' '));
	KUNIT_EXPECT_TRUE(test, isprint('a'));
	KUNIT_EXPECT_TRUE(test, isprint('Z'));
	KUNIT_EXPECT_TRUE(test, isprint('0'));
	KUNIT_EXPECT_TRUE(test, isprint('~'));
	KUNIT_EXPECT_FALSE(test, isprint('\0'));
	KUNIT_EXPECT_FALSE(test, isprint('\n'));
	KUNIT_EXPECT_FALSE(test, isprint('\x7f'));
}

static void ctype_tolower_test(struct kunit *test)
{
	KUNIT_EXPECT_EQ(test, (int)'a', tolower('A'));
	KUNIT_EXPECT_EQ(test, (int)'z', tolower('Z'));
	KUNIT_EXPECT_EQ(test, (int)'a', tolower('a'));
	KUNIT_EXPECT_EQ(test, (int)'0', tolower('0'));
}

static void ctype_toupper_test(struct kunit *test)
{
	KUNIT_EXPECT_EQ(test, (int)'A', toupper('a'));
	KUNIT_EXPECT_EQ(test, (int)'Z', toupper('z'));
	KUNIT_EXPECT_EQ(test, (int)'A', toupper('A'));
	KUNIT_EXPECT_EQ(test, (int)'0', toupper('0'));
}

static void ctype_isascii_test(struct kunit *test)
{
	int c;

	for (c = 0; c <= 0x7f; c++)
		KUNIT_EXPECT_TRUE_MSG(test, isascii(c), "0x%02x should be ASCII", c);

	KUNIT_EXPECT_FALSE(test, isascii(0x80));
	KUNIT_EXPECT_FALSE(test, isascii(0xff));
}

static struct kunit_case ctype_test_cases[] = {
	KUNIT_CASE(ctype_isdigit_test),
	KUNIT_CASE(ctype_isalpha_test),
	KUNIT_CASE(ctype_isalnum_test),
	KUNIT_CASE(ctype_isupper_test),
	KUNIT_CASE(ctype_islower_test),
	KUNIT_CASE(ctype_isxdigit_test),
	KUNIT_CASE(ctype_isspace_test),
	KUNIT_CASE(ctype_ispunct_test),
	KUNIT_CASE(ctype_isprint_test),
	KUNIT_CASE(ctype_tolower_test),
	KUNIT_CASE(ctype_toupper_test),
	KUNIT_CASE(ctype_isascii_test),
	{}
};

static struct kunit_suite ctype_test_suite = {
	.name = "lib_ctype",
	.test_cases = ctype_test_cases,
};

kunit_test_suites(&ctype_test_suite);

MODULE_DESCRIPTION("ctype KUnit test suite");
MODULE_LICENSE("GPL");
