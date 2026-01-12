#include <errno.h>

#include "libasm.h"
#include "testify.h"

static void test_valid_string(void) {
	errno = 0;

	int fd = TEMP_FILE();
	CHECK_FD(fd);

	const char s[7] = "abcdef";
	lseek(fd, 0, SEEK_SET);
	write(fd, s, 6);

	char buf[6] = "000000";
	lseek(fd, 0, SEEK_SET);
	int result = ft_read(fd, buf, 6);

	ASSERT_EQUAL_INT(6, result);
	ASSERT_EQUAL_INT(0, errno);
	ASSERT_EQUAL_MEMORY(buf, s, 6);
}

static void test_invalid_fd(void) {
	errno = 0;

	int result = ft_read(-1, "", 1);

	ASSERT_EQUAL_INT(-1, result);
	ASSERT_EQUAL_INT(9, errno);
}

void test_ft_read(void) {
	RUN_TEST(test_valid_string);
	RUN_TEST(test_invalid_fd);
}
