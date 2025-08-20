FLAGS =-Wall -Werror -Wextra

s21_cat: 
	gcc $(FLAGS) s21_cat.c -o s21_cat
	cp ../../materials/linters/.clang-format ./.clang-format
	cppcheck --enable=all --suppress=missingIncludeSystem s21_cat.c
	clang-format -n s21_cat.c
	# leaks -atExit -- ./s21_cat -n Makefile
clean:
	rm -rf *.o
	rm -rf *.out
	rm -rf s21_cat *.dSYM
	rm -rf .clang-format
	rm -rf Tests/*.o
	rm -rf Tests/s21_cat *.dSYM