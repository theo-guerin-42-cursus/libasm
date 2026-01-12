#include "libasm.h"
#include "testify.h"

static void test_valid_string(void) {
	const char src[7] = "abcdef";
	char dst[7] = "0000000";
	char *result = ft_strcpy(dst, src);

	ASSERT_EQUAL_PTR(dst, result);
	ASSERT_EQUAL_MEMORY(src, dst, 7);
}

static void test_null_termination(void) {
	const char src[1] = "";
	char dst[2] = "00";
	char *result = ft_strcpy(dst, src);
	const char expected[2] = {'\0', '0'};

	ASSERT_EQUAL_PTR(dst, result);
	ASSERT_EQUAL_MEMORY(expected, dst, 2);
}

static void test_empty(void) {
	const char src[1] = "";
	char dst[1] = "0";
	char *result = ft_strcpy(dst, src);

	ASSERT_EQUAL_PTR(dst, result);
	ASSERT_EQUAL_MEMORY(src, dst, 1);
}

void test_ft_strcpy(void) {
	RUN_TEST(test_valid_string);
	RUN_TEST(test_null_termination);
	RUN_TEST(test_empty);
}
