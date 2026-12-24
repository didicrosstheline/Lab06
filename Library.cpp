#define _CRT_SECURE_NO_WARNINGS
#include "Library.h"
#include <cstdio>
#include <cstring>
#include <new>


static constexpr size_t INITIAL_CAPACITY = 4;

// hàm nội bộ: thay đổi kích thước vùng nhớ của mảng động

bool init_library(Library* lib) {
	if (lib == nullptr) {
		printf("Invalid library!\n");
		return false;
	}

	lib->books = new (std::nothrow) Book[INITIAL_CAPACITY];

	if (lib->books == nullptr) return false;
	
	lib->size = 0;
	lib->capacity = INITIAL_CAPACITY;
	return true;
}


bool resize_library(Library* lib, size_t new_capacity){
	if (lib == nullptr) {
		printf("Invalid library!\n");
		return false;
	}

	if (new_capacity <= lib->capacity) {
		return true;
	}
	
	Book* new_books = new (std::nothrow) Book[new_capacity];

	if (new_books == nullptr) {
		return false;
	}

	for (int i = 0; i < lib->size; i++) {
		new_books[i] = lib->books[i];
	}

	delete[] lib->books;
	lib->books = new_books;
	lib->capacity = new_capacity;
	return true;

}


bool add_to_library(Library* lib, const Book* book) {
	if (lib == nullptr || book == nullptr) return false;
	if (lib->size == lib->capacity) {
		size_t new_capacity = (lib->capacity == 0) ? INITIAL_CAPACITY : (lib->capacity *2);
	
		if (!(resize_library(lib, new_capacity))) {
			return false;
		}
	}
	lib->books[lib->size] = *book;
	lib->size++;
	return true;
}


bool add_interactive_library(Library* lib) {
	Book new_book;
	printf("Enter book info:\n");

	if (!(input_book(&new_book))) {
		printf("Failed to enter book info!\n");
		return false;
	}

	if (!(add_to_library(lib, &new_book))) {
		printf("Failed to allocate memory!\n");
		return false;
	}

	printf("Book added succesfully!\n");
	return true;
}

void print_library(const Library* lib) {
	
	if (lib->books == nullptr) {
		printf("Invalid library!\n"); return;
	}
	
	if (lib->size == 0) {
		printf("\nLibrary is empty!\n");
		return;
	}

	printf("\n========== LIBRARY =========\n");

		for (int i = 0; i < lib->size; i++) {
			print_book(&(lib->books)[i]);
			printf("--------------------------------\n");
		}
	
}


void free_library(Library* lib) {
	if (lib == nullptr) {
		printf("Invalid library!\n");
		return;
	}
	delete[] lib->books;
	lib->books = nullptr;
	lib->size = 0;
	lib->capacity = 0;
}


bool input_string(const char* prompt, char* buffer, size_t capacity) {
	if (prompt == nullptr || buffer == nullptr || capacity < 2) {
		return false;
	}
	
	char* temp = new (std::nothrow) char[capacity];
	if (temp == nullptr) {
		return false;
	}

	temp[0] = '\0';

	printf("%s", prompt);

	// tạo định dạng scanf theo kích thước buffer
	char format[32];
	int length = snprintf(format, sizeof(format), " %%%zu[^\n]", capacity - 1);

	if (length < 0 || length >= sizeof(format)) {
		delete[] temp;
		return false;
	}

	int result = scanf(format, temp);

	int ch;
	while ((ch = getchar()) != '\n' && ch != EOF) {}

	if (result == 1) {
		strcpy(buffer, temp);
		delete[] temp;
		return true;
	}
	delete[] temp;
	return false;
}



int search_title_library(const Library* lib, const char* keyword) {
	if (lib == nullptr || keyword == nullptr || keyword[0] == '\0') return 0;

	int found = 0;

	for (int i = 0; i < lib->size; i++) {
		if (strstr(lib->books[i].title, keyword) != nullptr) {
			printf("\nBook #%d\n", i + 1);
			print_book(&lib->books[i]);
			found++;
		}
	}
	if (found == 0) {
		printf("No books found!\n");
	}
	return found;
}

bool search_interactive_title_library(const Library* lib) {
	if (lib == nullptr || lib->size == 0) {
		printf("The library is empty!\n");
		return false;
	}

	char a[TITLE_LENGTH];
	if (!input_string("Enter title for searching:\n", a, sizeof(a))) {
		return false;
	}
	search_title_library(lib, a);
	return true;
	
}


int search_author_library(const Library* lib, const char* keyword) {
	if (lib == nullptr || keyword == nullptr || keyword[0] == '\0') return 0;

	int found = 0;

	for (int i = 0; i < lib->size; i++) {
		if (strstr(lib->books[i].author, keyword) != nullptr) {
			printf("\nBook #%d\n", i + 1);
			print_book(&lib->books[i]);
			found++;
		}
	}
	if (found == 0) {
		printf("No books found!\n");
	}
	return found;
}




int search_genre_library(const Library* lib, const char* keyword) {
	if (lib == nullptr || keyword == nullptr || keyword[0] == '\0') return 0;

	int found = 0;

	for (int i = 0; i < lib->size; i++) {
		if (strstr(lib->books[i].genre, keyword) != nullptr) {
			printf("\nBook #%d\n", i + 1);
			print_book(&lib->books[i]);
			found++;
		}
	}
	if (found == 0) {
		printf("No books found!\n");
	}
	return found;
}


int delete_by_title(Library* lib, const char* title) {
	if (lib == nullptr || title == nullptr || title[0] == '\0') {
		return 0;
	}

	int deleted = 0;

	for (int i = 0; i < lib->size;) {
		if (strcmp(lib->books[i].title, title) == 0) {
			for (int j = i; j < lib->size - 1; j++) {
				lib->books[j] = lib->books[j + 1];
			}
			lib->size--;
			deleted++;
		}
		else {
			i++;
		}
	}
	if (deleted > 0) {
		shrink_library(lib);
	}
	return deleted;
}


bool delete_interactive_library(Library* lib) {
	if (lib == nullptr) {
		printf("Invalid library!\n");
		return false;
	}
	char title[TITLE_LENGTH];

	if (!input_string("Enter title to delete: ", title, sizeof(title))) {
		printf("Invalid input!\n"); return false;
	}

	int deleted = delete_by_title(lib, title);

	if (deleted == 0) {
		printf("No matching books found!\n");
		return false;
	}

	printf("%d books deleted successfully!\n", deleted);
	return true;

}

void shrink_library(Library* lib) {
	if (lib == nullptr || lib->books == nullptr) {
		printf("Invalid library!\n");
		return;
	}

	if (lib->size == 0) {
		free_library(lib);
		return;
	}

	if (lib->size > lib->capacity / 2) {
		return;
	}

	size_t new_capacity = lib->capacity / 2;

	if (new_capacity < lib->size) {
		new_capacity = lib->size;
	}
		Book* new_books = new (std::nothrow) Book[new_capacity];
		if (new_books == nullptr) return;
		

		for (int i = 0; i < lib->size; i++) {
			new_books[i] = lib->books[i];
		}
		delete[] lib->books;
		lib->books = new_books;
		lib->capacity = new_capacity;
}

bool input_int(const char* prompt, int * result) {
	if (prompt == nullptr || result == nullptr) return false;
	
	char trailing = '\0';
	
	while (true) {
		printf("%s", prompt);
		// scanf đọc 1 số nguyên và ký tự liền ngay sau nó
		int res = scanf("%d%c", result, &trailing);
		if (res == EOF) return false;

		if (res == 2 && trailing == '\n') return true;

		if (res < 2 || trailing != '\n') {
			printf("Invalid input! Please enter an interger\n");
			int ch;
			while ((ch = getchar()) != '\n' && ch != EOF) {}
		}
	}
}

bool edit_interactive_library(Library* lib) {
	if (lib == nullptr || lib->size == 0) {
		printf("The library is empty!\n");
		return false;
	}
	
	char title[TITLE_LENGTH];
	
	if (!input_string("Enter the title of the book:", title, sizeof(title))) {
		printf("Invalid title!\n");
		return false;
	}

	int position = -1;

	for (int i = 0; i < lib->size; i++) {
		if (strcmp(lib->books[i].title, title) == 0) {
			position = i; break;
		}
	}

	if (position == -1) {
		printf("Book not found!\n"); return false;
	}

	printf("\nWhat do you want to edit?\n");
	printf("1. Title\n");
	printf("2. Author\n");
	printf("3. Publication year\n");
	printf("4. Genre\n");
	printf("5. Description\n");

	int choice;
	
	if (!input_int("Your choice:", &choice)) {
		printf("Invalid choice!\n");
		return false;
	}

	Book* book = &lib->books[position];
	switch (choice) {
	case 1:
		if (!input_string("New title: ", book->title, sizeof(book->title))) {
			printf("Invalid input!\n"); return false;
		}
		break;

	case 2:
		if (!input_string("New author: ",
			book->author, sizeof(book->author))) {
			printf("Invalid input.\n");
			return false;
		}
		break;

	case 3:
		int year;
		if (!input_int("New publication year: ", &year) || year <= 0 || year > 2026) {
			printf("Invalid year.\n");
			return false;
		}
		book->year_of_publication = year;
		break;

	case 4:
		if (!input_string("New genre: ",
			book->genre, sizeof(book->genre))) {
			printf("Invalid input.\n");
			return false;
		}
		break;

	case 5:
		if (!input_string("New description: ",
			book->description, sizeof(book->description))) {
			printf("Invalid input.\n");
			return false;
		}
		break;

	default:
		printf("Invalid choice.\n");
		return false;
	}

printf("Book updated successfully!\n");
return true;
}

static int compare_by_field(const Book* a, const Book* b, SortField field) {
	switch (field) {

	case SORT_TITLE:
		return strcmp(a->title, b->title); break;
	case SORT_AUTHOR:
		return strcmp(a->author, b->author); break;
	case SORT_YEAR:
		if (a->year_of_publication > b->year_of_publication) return 1;
		if (a->year_of_publication < b->year_of_publication) return -1;
		return 0; break;
		
	case SORT_GENRE:
		return (strcmp(a->genre, b->genre));break;
	default: 
		return 0;
	}
}

void sort_library(Library* lib, SortField field, SortOrder order) {
	if (lib == nullptr || lib->books == nullptr || lib->size < 2) {
		return;
	}

	for (int i = 0; i < lib->size - 1; i++) {
		bool swapped = false;
		for (int j = 0; j < lib->size - 1 - i; j++) {
			int cmp = compare_by_field(&lib->books[j], &lib->books[j + 1], field);
			
			bool need_swap = (order == SORT_ASC) ? (cmp > 0) : (cmp < 0);

			if (need_swap) {
				Book temp = lib->books[j];
				lib->books[j] = lib->books[j + 1];
				lib->books[j + 1] = temp;
				swapped = true;
			}
		}
		if (!swapped) break;
	}
}


bool sort_interactive_library(Library* lib) {
	if (lib == nullptr || lib->size == 0) {
		printf("The library is empty!\n");
		return false;
	}
	printf("\nChoose sorting mode:\n");
	printf("1. Sort by single field\n");
	printf("2. Sort by two fields (primary + secondary)\n");
	int mode;
	if (!input_int("Your choice: ", &mode) || (mode != 1 && mode != 2)){
		printf("Invalid mode!\n");
		return false;
	}
	
	printf("\nSelect field:\n");
	printf("1. Title\n");
	printf("2. Author\n");
	printf("3. Publication year\n");
	printf("4. Genre\n");

	int primary_field;
	if (!input_int("Primary field: ", &primary_field) || primary_field < 1 || primary_field > 4) {
		printf("Invalid Field!\n"); return false;
	}

	int primary_order;
	if (!input_int("Order (1-ASC, 2-DESC): ", &primary_order) || (primary_order != 1 && primary_order != 2)) {
		printf("Invalid order!\n"); return false;
	}

	if (mode == 2) {
		int secondary_field;
		if (!input_int("Secondary field: ", &secondary_field) || secondary_field < 1 || secondary_field > 4) {
			printf("Invalid Field!\n"); return false;
		}


		int secondary_order;
		if (!input_int("Order (1-ASC, 2-DESC):", &secondary_order) || (secondary_order != 1 && secondary_order != 2)) {
			printf("Invalid order!\n"); return false;
		}
		sort_library(lib, static_cast<SortField>(secondary_field), static_cast<SortOrder>(secondary_order));
	}
	sort_library(lib, static_cast<SortField>(primary_field), static_cast<SortOrder>(primary_order));
	printf("Library sorted successfully!\n");
	return true;
}

static bool read_file_line(FILE* file, char* buffer, size_t capacity) {
	if (fgets(buffer, static_cast<int>(capacity), file) == nullptr) {
		return false;
	}

	size_t len = strlen(buffer);

	if (len > 0 && buffer[len - 1] != '\n' && !feof(file)) {
		return false;
	}

	while (len > 0 && (buffer[len - 1] == '\n' || buffer[len - 1] == '\r')) {
		buffer[len - 1] = '\0';
		len--;
	}
	return len > 0;
}

bool save_library_to_file(const Library* lib, const char* filename) {
	if (lib == nullptr || filename == nullptr || filename[0] == '\0') {
		return false;
	}
	
	FILE* file = fopen(filename, "w");
	if (file == nullptr) {
		return false;
	}
	fprintf(file, "LIBRARY_COUNT: %zu\n", lib->size);

	for (size_t i = 0; i < lib->size;i++) {
		const Book* b = &lib->books[i];
		fprintf(file, "%s\n", b->title);
		fprintf(file, "%s\n", b->author);
		fprintf(file, "%d\n", b->year_of_publication);
		fprintf(file, "%s\n", b->genre);
		fprintf(file, "%s\n", b->description);
	}

	fclose(file);
	return true;
}


bool save_interactive_library(const Library* lib) {
	if (lib == nullptr) return false;
	
	char filename[256];
	if (!input_string("Enter filename to save (... [.txt]): ", filename, sizeof(filename))) {
		printf("Invalid filename!\n"); return false;
	}
	
	if (!save_library_to_file(lib, filename)) {
		printf("Error: Could not open or write to file '%s'!\n", filename);
		return false;
	}

	printf("Library saved to '%s' successfully!\n", filename);
	return true;
}


bool load_library_from_file(Library* lib, const char* filename) {
	if (lib == nullptr || filename == nullptr || filename[0] == '\0') {
		return false;
	}

	FILE* file = fopen(filename, "r");
	if (file == nullptr) {
		printf("Error: File '%s' does not exist or cannot be opened!\n", filename);
		return false;
	}
	// 1. Kiểm tra dòng đầu tiên phải đúng cú pháp "LIBRARY_COUNT: <số>"
	char line[512];
	if (fgets(line, sizeof(line), file) == nullptr) {
		printf("Error: File is empty!\n");
		fclose(file); return false;
	}

	size_t count = 0;
	char trailing = '\0';
	if (sscanf(line, "LIBRARY_COUNT: %zu%c", &count, &trailing) != 2 ||
		(trailing != '\n' && trailing != '\r')) {
		printf("Error: Invalid file header format!\n");
		fclose(file);
		return false;
	}
	// 2. Tạo thư viện tạm để chứa dữ liệu đọc được
	Library temp_lib;
	if (!init_library(&temp_lib)) {
		fclose(file); return false;
	}

	for (size_t i = 0; i < count; i++) {
		Book b; 
		char year_line[64];

		if (!read_file_line(file, b.title, sizeof(b.title)) ||
			!read_file_line(file, b.author, sizeof(b.author)) ||
			!read_file_line(file, year_line, sizeof(year_line)) ||
			!read_file_line(file, b.genre, sizeof(b.genre)) ||
			!read_file_line(file, b.description, sizeof(b.description))) {
			printf("Error: Corrupted or incomplete book data at entry #%zu!\n", i + 1);
			free_library(&temp_lib);
			fclose(file);
			return false;
		}

		// Kiểm tra năm xuất bản phải là số nguyên thuần túy và nằm trong [0, 2026]
		int year = 0;
		char extra = '\0';
		if (sscanf(year_line, "%d%c", &year, &extra) != 1 || year < 0 || year > 2026) {
			printf("Error: Invalid publication year at entry #%zu!\n", i + 1);
			free_library(&temp_lib);
			fclose(file);
			return false;
		}
		b.year_of_publication = year;

		if (!add_to_library(&temp_lib, &b)) {
			printf("Error: Memory allocation failed while loading!\n");
			free_library(&temp_lib);
			fclose(file);
			return false;
		}
	}

	// 4. Kiểm tra xem file có bị dư dữ liệu rác ở cuối không
	char extra_check;
	if (fscanf(file, " %c", &extra_check) == 1) {
		printf("Error: File contains unexpected trailing data!\n");
		free_library(&temp_lib);
		fclose(file);
		return false;
	}

	fclose(file);

	// 5. Thay thế thư viện cũ bằng thư viện mới đã đọc thành công
	free_library(lib);
	*lib = temp_lib;
	return true;
}


bool load_interactive_library(Library* lib) {
	if (lib == nullptr) return false;

	char filename[256];
	if (!input_string("Enter filename to load (e.g., library.txt): ", filename, sizeof(filename))) {
		printf("Invalid filename!\n");
		return false;
	}

	if (!load_library_from_file(lib, filename)) {
		return false;
	}

	printf("Loaded %zu books from '%s' successfully!\n", lib->size, filename);
	return true;
}

bool find_book_after_year(Library* lib) {
	if (lib == nullptr || lib->books == nullptr) {
		printf("Invalid library!\n"); return false;
	}
	if (lib->size == 0) {
		printf("Library is empty!\n"); return false;
	}
	int target_year = 0;
	if (!input_int("Find book from year ... to recently (0-2026): ", &target_year)) {
		printf("Invalid year input!\n"); return false;
	}
	if (target_year < 0 || target_year > 2026) {
		printf("Invalid year input!\n"); return false;
	}
	
	int position = -1;
	for (int i = 0; i < lib->size;i++) {
		if (target_year < lib->books[i].year_of_publication) {
			if (position == -1 || lib->books[i].year_of_publication < lib->books[position].year_of_publication) {
					position = i;
			}
			
		}
	}
	if (position == -1) {
		printf("No books found!\n"); return false;
	}
	printf("\n========== EARLIEST BOOK =========\n");
	print_book(&lib->books[position]);
	printf("--------------------------------\n");
	return true;
}