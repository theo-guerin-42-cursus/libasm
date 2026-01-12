#include <unistd.h>

#include "libasm_bonus.h"
#include "testify.h"

static void test_positive(void) {
	char s[] = "123";
	char base[] = "0123456789";
	int result = ft_atoi_base(s, base);

	ASSERT_EQUAL_INT(123, result);
}

static void test_negative(void) {
	char s[] = "-123";
	char base[] = "0123456789";
	int result = ft_atoi_base(s, base);

	ASSERT_EQUAL_INT(-123, result);
}

static void test_hexadecimal(void) {
	char s[] = "7b";
	char base[] = "0123456789abcdef";
	int result = ft_atoi_base(s, base);

	ASSERT_EQUAL_INT(123, result);
}

static void test_spaces(void) {
	char s[] = "   123";
	char base[] = "0123456789";
	int result = ft_atoi_base(s, base);

	ASSERT_EQUAL_INT(123, result);
}

static void test_multiple_signs_even(void) {
	char s[] = "-+-+123";
	char base[] = "0123456789";
	int result = ft_atoi_base(s, base);

	ASSERT_EQUAL_INT(123, result);
}

static void test_multiple_signs_odd(void) {
	char s[] = "+-+-+-+123";
	char base[] = "0123456789";
	int result = ft_atoi_base(s, base);

	ASSERT_EQUAL_INT(-123, result);
}

static void test_invalid_end(void) {
	char s[] = "123invalid";
	char base[] = "0123456789";
	int result = ft_atoi_base(s, base);

	ASSERT_EQUAL_INT(123, result);
}

static void test_base_size_1(void) {
	char s[] = "000";
	char base[] = "0";
	int result = ft_atoi_base(s, base);

	ASSERT_EQUAL_INT(0, result);
}

static void test_base_size_0(void) {
	char s[] = "123";
	char base[] = "";
	int result = ft_atoi_base(s, base);

	ASSERT_EQUAL_INT(0, result);
}

static void test_same_char(void) {
	char s[] = "123";
	char base[] = "01234556789";
	int result = ft_atoi_base(s, base);

	ASSERT_EQUAL_INT(0, result);
}

static void test_invalid_char_1(void) {
	char s[] = "123";
	char base[] = "0123456-789";
	int result = ft_atoi_base(s, base);

	ASSERT_EQUAL_INT(0, result);
}

static void test_invalid_char_2(void) {
	char s[] = "123";
	char base[] = "01234+56789";
	int result = ft_atoi_base(s, base);

	ASSERT_EQUAL_INT(0, result);
}

static void test_invalid_char_3(void) {
	char s[] = "123";
	char base[] = "012345678 9";
	int result = ft_atoi_base(s, base);

	ASSERT_EQUAL_INT(0, result);
}

static void test_max_base(void) {
	char s[] = "123";
	char base[256];

	int j = 0;
	for (int i = 0; i < 256; i++) {
		if (i != 0 && i != ' ' && (i < '\t' || i > '\r') && i != '+' && i != '-') {
			base[j] = i;
			j++;
		}
	}
	base[j] = '\0';

	int result = ft_atoi_base(s, base);

	ASSERT_EQUAL_INT(2450529, result);
}

void test_ft_atoi_base(void) {
	RUN_TEST(test_positive);
	RUN_TEST(test_negative);
	RUN_TEST(test_hexadecimal);
	RUN_TEST(test_spaces);
	RUN_TEST(test_multiple_signs_even);
	RUN_TEST(test_multiple_signs_odd);
	RUN_TEST(test_invalid_end);
	RUN_TEST(test_base_size_1);
	RUN_TEST(test_base_size_0);
	RUN_TEST(test_same_char);
	RUN_TEST(test_invalid_char_1);
	RUN_TEST(test_invalid_char_2);
	RUN_TEST(test_invalid_char_3);
	RUN_TEST(test_max_base);
}
