#include <errno.h>

#include "libasm.h"
#include "testify.h"

static void test_valid_string(void) {
	errno = 0;

	int fd = TEMP_FILE();
	CHECK_FD(fd);

	const char buf[7] = "abcdef";
	lseek(fd, 0, SEEK_SET);
	int result = ft_write(fd, buf, 6);

	char result_buf[7] = "000000";
	lseek(fd, 0, SEEK_SET);
	int bytes_written = read(fd, result_buf, 6);

	ASSERT_EQUAL_INT(6, result);
	ASSERT_EQUAL_INT(0, errno);
	ASSERT_EQUAL_MEMORY(buf, result_buf, 6);
	ASSERT_EQUAL_INT(6, bytes_written);
}

static void test_invalid_fd(void) {
	errno = 0;

	int result = ft_write(-1, "", 1);

	ASSERT_EQUAL_INT(-1, result);
	ASSERT_EQUAL_INT(EBADF, errno);
}

void test_ft_write(void) {
	RUN_TEST(test_valid_string);
	RUN_TEST(test_invalid_fd);
}
