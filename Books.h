#pragma once
#define TITLE_LENGTH 100
#define AUTHOR_LENGTH 100
#define GENRE_LENGTH 50
#define DESCRIPTION_LENGTH 300

struct Book {
	char title[TITLE_LENGTH];
	char author [AUTHOR_LENGTH];
	int year_of_publication;
	char genre [GENRE_LENGTH];
	char description[DESCRIPTION_LENGTH];
};

void print_book(const Book *a); // in sách
bool input_book(Book *a); // nhập sách 

