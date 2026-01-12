#include "libasm.h"
#include "testify.h"

static void test_identical(void) {
	const char s1[] = "abcdef";
	const char s2[] = "abcdef";
	int result = ft_strcmp(s1, s2);

	ASSERT_EQUAL_INT(0, result);
}

static void test_left_variation(void) {
	const char s1[] = "ab0def";
	const char s2[] = "abcdef";
	int result = ft_strcmp(s1, s2);

	ASSERT_LESS_THAN_INT(0, result);
}

static void test_right_variation(void) {
	const char s1[] = "abcdef";
	const char s2[] = "ab0def";
	int result = ft_strcmp(s1, s2);

	ASSERT_GREATER_THAN_INT(0, result);
}

static void test_left_smaller(void) {
	const char s1[] = "abc";
	const char s2[] = "abcdef";
	int result = ft_strcmp(s1, s2);

	ASSERT_LESS_THAN_INT(0, result);
}

static void test_right_smaller(void) {
	const char s1[] = "abcdef";
	const char s2[] = "abc";
	int result = ft_strcmp(s1, s2);

	ASSERT_GREATER_THAN_INT(0, result);
}

static void test_empty(void) {
	const char s1[] = "";
	const char s2[] = "";
	int result = ft_strcmp(s1, s2);

	ASSERT_EQUAL_INT(0, result);
}

static void test_left_empty(void) {
	const char s1[] = "abcdef";
	const char s2[] = "";
	int result = ft_strcmp(s1, s2);

	ASSERT_GREATER_THAN_INT(0, result);
}

static void test_right_empty(void) {
	const char s1[] = "";
	const char s2[] = "abcdef";
	int result = ft_strcmp(s1, s2);

	ASSERT_LESS_THAN_INT(0, result);
}

void test_ft_strcmp(void) {
	RUN_TEST(test_identical);
	RUN_TEST(test_left_variation);
	RUN_TEST(test_right_variation);
	RUN_TEST(test_left_smaller);
	RUN_TEST(test_right_smaller);
	RUN_TEST(test_empty);
	RUN_TEST(test_left_empty);
	RUN_TEST(test_right_empty);
}
