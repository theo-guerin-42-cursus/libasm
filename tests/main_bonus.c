#include "testify.h"

void test_ft_strlen(void);
void test_ft_strcpy(void);
void test_ft_strcmp(void);
void test_ft_write(void);
void test_ft_read(void);
void test_ft_strdup(void);
void test_ft_atoi_base(void);
void test_ft_list_push_front(void);
void test_ft_list_size(void);

int main(void) {
	TESTIFY_BEGIN();
	RUN_GROUP(test_ft_strlen);
	RUN_GROUP(test_ft_strcpy);
	RUN_GROUP(test_ft_strcmp);
	RUN_GROUP(test_ft_write);
	RUN_GROUP(test_ft_read);
	RUN_GROUP(test_ft_strdup);
	RUN_GROUP(test_ft_atoi_base);
	RUN_GROUP(test_ft_list_push_front);
	RUN_GROUP(test_ft_list_size);
	return TESTIFY_END() != 0;
}
