#ifndef TESTIFY_H
#define TESTIFY_H

#include <stdbool.h>
#include <stddef.h>

typedef void(_group_t)(void);
typedef void(_test_t)(void);

void _testifyBegin(void);
int _testifyEnd(void);
void _runGroup(_group_t *group, const char *name);
void _runTest(_test_t *test, const char *name);
bool _deferFree(void *ptr, const char *file, int line);
int _tempFile(const char *file, int line);
bool _assertEqualULong(unsigned long expected, unsigned long actual, const char *file, int line);
bool _assertEqualInt(int expected, int actual, const char *file, int line);
bool _assertEqualPtr(const void *expected, const void *actual, const char *file, int line);
bool _assertNotEqualPtr(const void *threshold, const void *actual, const char *file, int line);
bool _assertEqualMemory(const void *expected, const void *actual, size_t size, const char *file, int line);
bool _assertLessThanInt(int threshold, int actual, const char *file, int line);
bool _assertGreaterThanInt(int threshold, int actual, const char *file, int line);
bool _checkMalloc(void *ptr, const char *file, int line);
bool _checkFd(int fd, const char *file, int line);

// begin a test session
// all operations must be wrapped between TESTIFY_BEGIN and TESTIFY_END
#define TESTIFY_BEGIN() \
	_testifyBegin()

// end a test session
// returns the number of failed tests
#define TESTIFY_END() \
	_testifyEnd()

// run a group of tests
// the group is a function that contains RUN_TEST calls
// groups cannot be nested
#define RUN_GROUP(group) \
	_runGroup(&group, #group)

// run a test
// the test is a function that contains asserts, utils and checks
#define RUN_TEST(test) \
	_runTest(&test, #test)

/* TEST UTILS */

// defer free is used to free memory at the end of the test
#define DEFER_FREE(ptr) \
	_deferFree(ptr, __FILE_NAME__, __LINE__)

// temp file is created in /tmp/testify_XXXXXX
// returns the file descriptor
// the file is automatically closed and unlinked after the test
#define TEMP_FILE() \
	_tempFile(__FILE_NAME__, __LINE__)

/* ASSERTIONS */

#define _ASSERT(result) \
	if (!result)        \
		return;

// assert that two unsigned longs are equal
#define ASSERT_EQUAL_ULONG(expected, actual) \
	_ASSERT(_assertEqualULong(expected, actual, __FILE_NAME__, __LINE__))

// assert that two ints are equal
#define ASSERT_EQUAL_INT(expected, actual) \
	_ASSERT(_assertEqualInt(expected, actual, __FILE_NAME__, __LINE__))

// assert that two pointers are equal
#define ASSERT_EQUAL_PTR(expected, actual) \
	_ASSERT(_assertEqualPtr(expected, actual, __FILE_NAME__, __LINE__))

// assert that two pointers are not equal
#define ASSERT_NOT_EQUAL_PTR(expected, actual) \
	_ASSERT(_assertNotEqualPtr(expected, actual, __FILE_NAME__, __LINE__))

// assert that two memory regions are equal
#define ASSERT_EQUAL_MEMORY(expected, actual, size) \
	_ASSERT(_assertEqualMemory(expected, actual, size, __FILE_NAME__, __LINE__))

// assert that an int is less than a threshold
#define ASSERT_LESS_THAN_INT(threshold, actual) \
	_ASSERT(_assertLessThanInt(threshold, actual, __FILE_NAME__, __LINE__))

// assert that an int is greater than a threshold
#define ASSERT_GREATER_THAN_INT(threshold, actual) \
	_ASSERT(_assertGreaterThanInt(threshold, actual, __FILE_NAME__, __LINE__))

// check that malloc was successful
#define CHECK_MALLOC(ptr) \
	_ASSERT(_checkMalloc(ptr, __FILE_NAME__, __LINE__))

// check that a file descriptor is valid
#define CHECK_FD(fd) \
	_ASSERT(_checkFd(fd, __FILE_NAME__, __LINE__))

#endif
