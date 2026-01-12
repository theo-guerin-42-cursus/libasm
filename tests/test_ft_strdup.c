#include "libasm.h"
#include "testify.h"

static void test_valid_string(void) {
	const char s[7] = "abcdef";
	char *result = ft_strdup(s);
	DEFER_FREE(result);

	ASSERT_NOT_EQUAL_PTR(NULL, result);
	ASSERT_EQUAL_MEMORY(s, result, 7);
}

static void test_empty(void) {
	const char s[1] = "";
	char *result = ft_strdup(s);
	DEFER_FREE(result);

	ASSERT_NOT_EQUAL_PTR(NULL, result);
	ASSERT_EQUAL_MEMORY(s, result, 1);
}

void test_ft_strdup(void) {
	RUN_TEST(test_valid_string);
	RUN_TEST(test_empty);
}
