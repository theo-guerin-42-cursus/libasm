MAKEFLAGS += -j

TESTS_NAME = test
TESTS_MAIN_SRC = main.c
TESTS_MAIN_BONUS_SRC = main_bonus.c
TESTS_SRC = test_ft_strlen.c test_ft_strcpy.c test_ft_strcmp.c test_ft_write.c test_ft_read.c test_ft_strdup.c
TESTS_BONUS_SRC = test_ft_atoi_base_bonus.c test_ft_list_push_front_bonus.c test_ft_list_size_bonus.c
TESTS_TESTIFY_SRC = testify.c
TESTS_BIN = $(TESTS_TESTIFY_SRC:%.c=bin/%.o) $(TESTS_SRC:%.c=bin/%.o) $(TESTS_MAIN_SRC:%.c=bin/%.o)

LIBASM_NAME = libasm.a
LIBASM_SRC = ft_strlen.s ft_strcpy.s ft_strcmp.s ft_write.s ft_read.s ft_strdup.s
LIBASM_BONUS_SRC = ft_atoi_base_bonus.s ft_list_push_front_bonus.s ft_list_size_bonus.s
LIBASM_BIN = $(LIBASM_SRC:%.s=bin/%.o)

CC = clang
CFLAGS = -Wall -Wextra -Werror
DEBUG_CFLAGS = -g3

AC = nasm
AFLAGS = -f elf64
DEBUG_AFLAGS = -g

DEBUG ?= 0
ifeq ($(DEBUG), 1)
    CFLAGS += $(DEBUG_CFLAGS)
    AFLAGS += $(DEBUG_AFLAGS)
endif

BONUS ?= 0
ifeq ($(BONUS), 1)
	TESTS_MAIN_SRC = $(TESTS_MAIN_BONUS_SRC)
    TESTS_SRC += $(TESTS_BONUS_SRC)
    LIBASM_SRC += $(LIBASM_BONUS_SRC)
endif

all: $(TESTS_NAME)

bonus:
	$(MAKE) BONUS=1 DEBUG=$(DEBUG)

$(LIBASM_NAME): $(LIBASM_BIN)
	ar rcs $@ $^

$(TESTS_NAME): $(TESTS_BIN) $(LIBASM_NAME)
	$(CC) $(filter-out $(LIBASM_NAME),$^) -o $@ -L. -lasm

bin/%.o: tests/%.c | bin
	$(CC) $(CFLAGS) -c $< -o $@ -I include

bin/%.o: src/%.s | bin
	$(AC) $(AFLAGS) $< -o $@

bin:
	mkdir bin

clean:
	rm -rf bin

fclean: clean
	rm -f $(TESTS_NAME) $(LIBASM_NAME)

re: fclean .WAIT all

.PHONE: all bonus clean fclean re
