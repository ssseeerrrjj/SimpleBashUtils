all: s21_cat

s21_cat: clean build
	

clean:
	rm -f s21_cat

build:
	gcc -std=c11 -Wall -Werror -Wextra s21_cat.c -o s21_cat

test: all
	sh tests.sh
	cppcheck *.c
