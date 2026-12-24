#define _CRT_SECURE_NO_WARNINGS
#include "Books.h"
#include <cstdio>
#include <cstring>

static void discard_line() {
	int ch;
	while ((ch = getchar()) != '\n' && ch != EOF) {}
}

bool input_book(Book *a) {
	if (a == nullptr) return false;
	int res;


// nhập title	
	printf("Title: ");
	while ((res = scanf(" %99[^\n]", a->title)) != 1) {
		if (res == EOF) return false;
		discard_line();
	}
	discard_line();

// nhập tên tác giả
	printf("Author: ");
	while ((res = scanf(" %99[^\n]", a->author)) != 1) {
		if (res == EOF) return false;
		discard_line();
	}
	discard_line();

// nhập năm xuất bản
	int year;
	char extra;
	while (true) {
		printf("Year of publication (0 - 2026): ");
		res = scanf("%d%c", &year, &extra);
		if (res == EOF) return false;

		if (res == 2 && extra == '\n') {
			if (year >= 0 && year <= 2026) {
				a->year_of_publication = year;
				break;
			}
			else {
				printf("Invalid year interval\n");
			}
		}
		else {
			printf("Invalid input!\n");
			discard_line();
		}
	}

//
	printf("Genre: ");
	while ((res = scanf(" %49[^\n]", a->genre)) != 1) {
		if (res == EOF) return false;
		discard_line();
	}
	discard_line();
	
//
	printf("Description: ");
	while ((res = scanf(" %299[^\n]", a->description)) != 1) {
		if (res == EOF) return false;
		discard_line();
	}
	discard_line();
	return true;
}



void print_book(const Book* a) {
	if (a == nullptr) {
		printf("Book pointer is a null pointer\n");
		return;
	}

	printf("Title: %s\n", a->title);
	printf("Author: %s\n", a->author);
	printf("Year of publication: %d\n", a->year_of_publication);
	printf("Genre: %s\n", a->genre);
	printf("Description: %s\n", a->description);
}