#pragma once
#include "Books.h"
#include <cstddef>
struct Library {
	Book* books;
	size_t size;
	size_t capacity;
};

enum SortField {
	SORT_TITLE = 1,
	SORT_AUTHOR = 2,
	SORT_YEAR = 3,
	SORT_GENRE = 4
};

enum SortOrder {
	SORT_ASC = 1,
	SORT_DESC = 2
};


// quản lý bộ nhớ và hiển thị
bool init_library(Library* lib);
bool resize_library(Library* lib, size_t new_capacity);
void print_library(const Library* lib);
void free_library(Library* lib);
void shrink_library(Library* lib);


bool add_to_library(Library* lib, const Book* book);
bool add_interactive_library(Library* lib);

//5. Tìm kiếm và nhiệm vụ cá nhân
bool find_book_after_year(Library* lib);
int search_title_library(const Library* lib, const char* keyword);
bool search_interactive_title_library(const Library* lib);
int search_author_library(const Library* lib, const char* keyword);
int search_genre_library(const Library* lib, const char* keyword);

//6. Xóa sách
int delete_by_title(Library* lib, const char* title);
bool delete_interactive_library(Library* lib);

//7. Chỉnh sửa sách
bool edit_interactive_library(Library* lib);

//4. Sắp xếp
bool sort_interactive_library(Library* lib);
void sort_library(Library* lib, SortField field, SortOrder order);


//8. Lưu và đọc file
// Ghi danh mục ra file
bool save_library_to_file(const Library* lib, const char* filename);
bool save_interactive_library(const Library* lib);
// Đọc danh mục từ file (tự động kiểm tra lỗi định dạng)
bool load_library_from_file(Library* lib, const char* filename);
bool load_interactive_library(Library* lib);


// Hàm nhập liệu + kiểm tra lỗi nhập liệu
bool input_string(const char* prompt, char* buffer, size_t capacity);
bool input_int(const char* prompt, int* a);