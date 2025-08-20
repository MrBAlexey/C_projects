PROJECT=s21_matrix
TARGET=$(PROJECT).a

CC = gcc
FLAGS = -Wall -Wextra -Werror -std=c11

OBJ = obj

SOURCES = $(wildcard functions/*.c)
OBJECTS = $(patsubst %.c, $(OBJDIR)%.o, $(SOURCES))
TEST = s21_test

DATE = $(shell date -R)
P = -pedantic
DB = -g -O0

OS := $(shell uname)
UBUNTU := $(shell hostnamectl | grep -o 'Ubuntu')
MAC_X86 := $(shell uname -a | grep -o _X86_64)
MAC_M1 := $(shell uname -a | grep -o _ARM64)

ifeq ($(OS), Linux)
	TEST_LIBS = -lcheck -pthread -lrt -lm -lsubunit
	MATH = -lm
	OPEN = xdg-open
else ifeq ($(UBUNTU), Ubuntu)
	TEST_FLAGS=-lpthread -lcheck -Wno-nonnull -Wno-memset-transposed-args -lm -lsubunit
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

all: clean $(TARGET)

build: all

repo:
	mkdir -p $(OBJ)/functions

$(OBJDIR)%.o: %.c
	$(CC) $(FLAGS) -c $< -o obj/$@

$(TARGET): repo $(OBJECTS)
	ar rcs $(TARGET) $(OBJ)/functions/*.o
	ranlib $(TARGET)

test: reset $(TARGET)
	mkdir -p logs
	$(CC) $(FLAGS) tests/*.c functions/*.c $(PROJECT).a $(TEST_LIBS) -o $(TEST)
	./$(TEST)

brew:
	curl -fsSL https://rawgit.com/kube/42homebrew/master/install.sh | zsh
	reset
	brew install lcov
	brew install check
	sleep 1
	reset
gcov_flag:
	$(eval FLAGS += -fprofile-arcs -ftest-coverage --coverage)
gcov_report: clean gcov_flag test
	mkdir -p report
	lcov --capture --directory . --output-file coverage.info
	genhtml coverage.info --output-directory report
	rm -rf *.gcno *.gcda *.gcov *.info obj//functions/*.gcno
	$(OPEN) report/functions/index.html

gcov_report_true: clean gcov_flag test
	mkdir -p report
	gcovr -r . --html --html-details  -o ./report/report.html
	rm -rf *.gcno *.gcda *.gcov *.info obj//functions/*.gcno
	$(OPEN) report/report.html

fix:
	cp ../materials/linters/.clang-format ../src/.clang-format
	cp ../materials/linters/.clang-format ../src/functions/.clang-format
	cp ../materials/linters/.clang-format ../src/tests/.clang-format
	cp ../materials/linters/.clang-format ../src/for_testing_and_debugging/.clang-format
	
	clang-format -n *.h functions/*.c tests/*.c for_testing_and_debugging/*.c
	clang-format -i *.h functions/*.c tests/*.c for_testing_and_debugging/*.c
	sleep 1
	reset
	clang-format -n functions/*.c tests/*.c 

add_db_flag:
	$(eval FLAGS += $(DB))
mem: clean add_db_flag test
ifeq ($(OS),Linux)
# --trace-children (yes или no, по умолчанию no) разрешает 	трассировку процессов,
# 		запущенных анализируемой программой с помощью системного вызова exec.
# --track-fds (yes или no, по умолчанию no) заставляет valgrind выдать список открытых дескрипторов файлов при окончании работы.
# --leak-check включает (значение yes, summary или full) или отключает (значение no) функцию обнаружения утечек памяти. 
# 		Стоит отметить, что при использовании значения summary, memcheck выдает лишь краткую информацию об утечках памяти, 
# 		тогда как при других значениях, кроме сводной информации, будет выдаваться еще и информация о месте, 
#		в котором происходит эта утечка памяти.	

# Still reachable обычно означает, что valgrind нашел указатель на начало не освобожденного блока памяти, 
#	что во многих случаях связано с выделением глобальных переменных и т.п. вещей. 
#	Обычно эта информация показывается только при указании опции --show-reachable со значением yes.

	valgrind -s --trace-children=yes --track-fds=yes --track-origins=yes --leak-check=full --show-leak-kinds=all --show-reachable=yes ./$(TEST)
else
	leaks --atExit -- ./$(TEST)
endif

cpp: reset
	cppcheck --enable=all --suppress=missingIncludeSystem ./*.c *.h ./tests/*.c ./functions/*.c

rebuild: clean build
	
clean:
	rm -rf $(TEST) *.o *.a *.gcno *.gcda *.gcov *.info report a.out *.dSYM obj .clang-format */.clang-format logs
	reset

reset:
	reset | bash
