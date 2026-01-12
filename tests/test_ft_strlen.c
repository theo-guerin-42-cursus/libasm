#include "libasm.h"
#include "testify.h"

static void test_valid_string(void) {
	const char s[7] = "abcdef";
	size_t result = ft_strlen(s);

	ASSERT_EQUAL_ULONG(6, result);
}

static void test_empty(void) {
	const char s[1] = "";
	size_t result = ft_strlen(s);

	ASSERT_EQUAL_ULONG(0, result);
}

void test_ft_strlen(void) {
	RUN_TEST(test_valid_string);
	RUN_TEST(test_empty);
}
