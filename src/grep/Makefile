all: s21_cat

s21_cat: clean build
	
clean:
	rm -f s21_grep

build:
	gcc -std=c11 -Wall -Werror -Wextra s21_grep.c -o s21_grep

test:
	sh tests.sh
	cppcheck *.c
