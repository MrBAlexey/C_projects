DATE = $(shell date -R)
CC = gcc
FLAGS = -Wall -Wextra -Werror -std=c11
P = -pedantic
DB = -g -O0
OBJ = obj
SOURCES = $(wildcard *.c)
OBJECTS = $(patsubst %.c, $(OBJDIR)%.o, $(SOURCES))
TEST = s21_test

OS := $(shell uname)
UBUNTU := $(shell hostnamectl | grep -o 'Ubuntu')
MAC_X86 := $(shell uname -a | grep -o _X86_64)
MAC_M1 := $(shell uname -a | grep -o _ARM64)

ifeq ($(OS), Linux)
	TEST_LIBS = -lcheck -pthread -lrt -lm -lsubunit
	MATH = -lm
	OPEN = xdg-open
else ifeq ($(UBUNTU), Ubuntu)
	TEST_FLAGS=-lpthread -lcheck  -Wno-nonnull -Wno-memset-transposed-args -lm -lsubunit
	OPEN = open
endif

ifeq ($(MAC_M1), _ARM64)
	TEST_LIBS := -I/opt/homebrew/opt/check/include -L/opt/homebrew/opt/check/lib -lcheck
	OPEN = open
endif
ifeq ($(MAC_X86), _X86_64)
	TEST_LIBS = $(shell pkg-config --libs --cflags check) -lm
	OPEN = open
endif

all: s21_string.a

build: all

repo:
	mkdir -p $(OBJ)
$(OBJDIR)%.o: %.c
	$(CC) $(FLAGS) -c $< -o obj/$@

s21_string.a: repo $(OBJECTS)
	ar rcs s21_string.a $(OBJ)/*.o
	ranlib s21_string.a
test: reset s21_string.a 
	$(CC) $(FLAGS) tests/*.c *.c s21_string.a $(TEST_LIBS) -o s21_test
	./$(TEST)

brew:
	curl -fsSL https://rawgit.com/kube/42homebrew/master/install.sh | zsh
	reset
	brew install lcov
	brew install check
	sleep 1
	reset
gcov_flag:
	$(eval FLAGS += --coverage)
gcov_report: clean gcov_flag test
	mkdir -p report
	lcov --capture --directory . --output-file coverage.info
	genhtml coverage.info --output-directory report
	rm -rf *.gcno *.gcda *.gcov *.info
	$(OPEN) report/index.html

fix:
	cp ../materials/linters/.clang-format ../src/.clang-format
	clang-format -n *.c *.h tests/*.c tests/*.h test_db/*.c
	clang-format -i *.c *.h tests/*.c tests/*.h test_db/*.c
	sleep 1
	reset
	clang-format -n *.c *.h tests/*.c tests/*.h test_db/*.c

add_db_flag:
	$(eval FLAGS += $(DB))
mem: clean add_db_flag test
ifeq ($(OS),Linux)
	valgrind -s --trace-children=yes --track-fds=yes --track-origins=yes --leak-check=full --show-leak-kinds=all ./$(TEST)
else
	leaks --atExit -- ./$(TEST)
endif

cpp: reset
	cppcheck --enable=all --suppress=missingIncludeSystem ./*.c *.h ./tests/*.c ./tests/*.h

rebuild: clean build
	
clean:
	rm -rf $(TEST) *.o *.a *.gcno *.gcda *.gcov *.info report a.out *.dSYM obj
	reset

reset:
	reset | bash
