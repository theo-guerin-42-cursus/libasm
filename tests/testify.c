#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "testify.h"

#define RED "\033[0;31m"
#define GREEN "\033[0;32m"
#define RESET "\033[0m"

#define FREE_QUEUE_SIZE 16
#define TEMP_FILE_TEMPLATE "/tmp/testify_XXXXXX"

typedef struct free_queue_s {
	void *queue[FREE_QUEUE_SIZE];
	size_t count;
} free_queue_t;

typedef struct temp_file_s {
	char name[sizeof(TEMP_FILE_TEMPLATE)];
	int fd;
} temp_file_t;

typedef struct testify_s {
	int testFailCount;
	int testSuccessCount;
	const char *testName;
	bool testSuccess;
	free_queue_t freeQueue;
	temp_file_t tempFile;
} testify_t;

static testify_t testify;

void _testifyBegin(void) {
	testify.testFailCount = 0;
	testify.testSuccessCount = 0;
	testify.testName = NULL;
	testify.testSuccess = false;
	testify.freeQueue.count = 0;
	testify.tempFile.fd = -1;
}

int _testifyEnd(void) {
	printf("Passed %d, Failed %d\n", testify.testSuccessCount, testify.testFailCount);
	return testify.testFailCount;
}

void _runGroup(_group_t *group, const char *name) {
	printf("%s:\n", name);
	group();
	puts("");
}

#define TEST_PASS() \
	printf("\t" GREEN "✔" RESET " %s\n", testify.testName);

#define TEST_FAIL_PRINTF(file, line, errorFormat, ...)                                                                 \
	printf("\t" RED "✘" RESET " %s (%s:%d) → " RED errorFormat RESET "\n", testify.testName, file, line, __VA_ARGS__); \
	testify.testSuccess = false;

#define TEST_FAIL_MESSAGE(file, line, message)                                                        \
	printf("\t" RED "✘" RESET " %s (%s:%d) → " RED message RESET "\n", testify.testName, file, line); \
	testify.testSuccess = false;

static void clearFreeQueue(void) {
	for (size_t i = 0; i < testify.freeQueue.count; i++) {
		free(testify.freeQueue.queue[i]);
	}
	testify.freeQueue.count = 0;
}

static void cleanTempFile(void) {
	if (testify.tempFile.fd != -1) {
		// Failures are only logged, because this is a temporary file
		if (close(testify.tempFile.fd) == -1) {
			perror("close temp file");
		}
		if (unlink(testify.tempFile.name) == -1) {
			perror("unlink temp file");
		}
		testify.tempFile.fd = -1;
	}
}

void _runTest(_test_t *test, const char *name) {
	testify.testName = name;
	testify.testSuccess = true;
	test();
	if (testify.testSuccess) {
		TEST_PASS();
		testify.testSuccessCount++;
	} else {
		testify.testFailCount++;
	}
	clearFreeQueue();
	cleanTempFile();
}

bool _deferFree(void *ptr, const char *file, int line) {
	if (testify.freeQueue.count >= FREE_QUEUE_SIZE) {
		TEST_FAIL_MESSAGE(file, line, "free queue full");
		return false;
	}

	testify.freeQueue.queue[testify.freeQueue.count] = ptr;
	testify.freeQueue.count++;
	return true;
}

int _tempFile(const char *file, int line) {
	if (testify.tempFile.fd != -1) {
		TEST_FAIL_MESSAGE(file, line, "free queue full");
		return -1;
	}

	strcpy(testify.tempFile.name, TEMP_FILE_TEMPLATE);
	int fd = mkstemp(testify.tempFile.name);
	if (fd == -1) {
		TEST_FAIL_MESSAGE(file, line, "failed to create temp file");
		return -1;
	}

	testify.tempFile.fd = fd;
	return fd;
}

bool _assertEqualULong(unsigned long expected, unsigned long actual, const char *file, int line) {
	if (actual != expected) {
		TEST_FAIL_PRINTF(file, line, "expected %lu, got %lu", expected, actual);
		return false;
	}
	return true;
}

bool _assertEqualInt(int expected, int actual, const char *file, int line) {
	if (actual != expected) {
		TEST_FAIL_PRINTF(file, line, "expected %d, got %d", expected, actual);
		return false;
	}
	return true;
}

bool _assertEqualPtr(const void *expected, const void *actual, const char *file, int line) {
	if (actual != expected) {
		TEST_FAIL_PRINTF(file, line, "expected %p, got %p", expected, actual);
		return false;
	}
	return true;
}

bool _assertNotEqualPtr(const void *threshold, const void *actual, const char *file, int line) {
	if (actual == threshold) {
		TEST_FAIL_PRINTF(file, line, "expected %p to not be %p", actual, threshold);
		return false;
	}
	return true;
}

bool _assertEqualMemory(const void *expected, const void *actual, size_t size, const char *file, int line) {
	for (size_t i = 0; i < size; i++) {
		char actualChar = ((char *)actual)[i];
		char expectedChar = ((char *)expected)[i];
		if (actualChar != expectedChar) {
			TEST_FAIL_PRINTF(file, line, "expected %d, got %d", expectedChar, actualChar);
			return false;
		}
	}
	return true;
}

bool _assertLessThanInt(int threshold, int actual, const char *file, int line) {
	if (actual >= threshold) {
		TEST_FAIL_PRINTF(file, line, "expected %d to be less than %d", actual, threshold);
		return false;
	}
	return true;
}

bool _assertGreaterThanInt(int threshold, int actual, const char *file, int line) {
	if (actual <= threshold) {
		TEST_FAIL_PRINTF(file, line, "expected %d to be greater than %d", actual, threshold);
		return false;
	}
	return true;
}

bool _checkMalloc(void *ptr, const char *file, int line) {
	if (ptr == NULL) {
		TEST_FAIL_MESSAGE(file, line, "malloc failed");
		return false;
	}
	return true;
}

bool _checkFd(int fd, const char *file, int line) {
	if (fd == -1) {
		TEST_FAIL_MESSAGE(file, line, "failed to open file");
		return false;
	}
	return true;
}
