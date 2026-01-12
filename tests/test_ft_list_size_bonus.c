#include <stdlib.h>

#include "libasm_bonus.h"
#include "testify.h"

static t_list *create_element(char *data, t_list *next) {
	t_list *element = malloc(sizeof(t_list));
	if (!element)
		return NULL;
	element->data = data;
	element->next = next;
	return element;
}

static void test_non_empty_list(void) {
	t_list *element_4 = create_element(NULL, NULL);
	CHECK_MALLOC(element_4);
	DEFER_FREE(element_4);
	t_list *element_3 = create_element(NULL, element_4);
	CHECK_MALLOC(element_3);
	DEFER_FREE(element_3);
	t_list *element_2 = create_element(NULL, element_3);
	CHECK_MALLOC(element_2);
	DEFER_FREE(element_2);
	t_list *element_1 = create_element(NULL, element_2);
	CHECK_MALLOC(element_1);
	DEFER_FREE(element_1);

	t_list *begin_list = element_1;
	int result = ft_list_size(begin_list);

	ASSERT_EQUAL_INT(4, result);
}

static void test_empty_list(void) {
	t_list *begin_list = NULL;
	int result = ft_list_size(begin_list);

	ASSERT_EQUAL_INT(0, result);
}

void test_ft_list_size(void) {
	RUN_TEST(test_non_empty_list);
	RUN_TEST(test_empty_list);
}
