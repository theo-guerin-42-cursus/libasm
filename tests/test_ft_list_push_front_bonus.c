#include <stdlib.h>

#include "libasm_bonus.h"
#include "testify.h"

static t_list *create_element(int *data, t_list *next) {
	t_list *element = malloc(sizeof(t_list));
	if (!element)
		return NULL;
	element->data = data;
	element->next = next;
	return element;
}

static void defer_free_list(t_list *list) {
	while (list) {
		DEFER_FREE(list);
		list = list->next;
	}
}

static void test_non_empty_list(void) {
	int data_1 = 13;
	int data_2 = 12;

	t_list *element = create_element(&data_1, NULL);
	CHECK_MALLOC(element);

	t_list *begin_list = element;
	ft_list_push_front(&begin_list, &data_2);
	defer_free_list(begin_list);

	ASSERT_NOT_EQUAL_PTR(NULL, begin_list);
	ASSERT_EQUAL_PTR(&data_2, begin_list->data);
	ASSERT_EQUAL_PTR(element, begin_list->next);
	ASSERT_EQUAL_PTR(&data_1, begin_list->next->data);
	ASSERT_EQUAL_PTR(NULL, begin_list->next->next);
}

static void test_empty_list(void) {
	int data = 42;

	t_list *begin_list = NULL;
	ft_list_push_front(&begin_list, &data);
	defer_free_list(begin_list);

	ASSERT_NOT_EQUAL_PTR(NULL, begin_list);
	ASSERT_EQUAL_INT(data, *(int *)begin_list->data);
	ASSERT_EQUAL_PTR(&data, begin_list->data);
	ASSERT_EQUAL_PTR(NULL, begin_list->next);
}

void test_ft_list_push_front(void) {
	RUN_TEST(test_non_empty_list);
	RUN_TEST(test_empty_list);
}
