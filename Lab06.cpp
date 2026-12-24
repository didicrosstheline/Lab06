#define _CRT_SECURE_NO_WARNINGS
#include <cstdio>
#include "Library.h"
 
static void print_menu() {
        printf("\n================ LIBRARY MENU ================\n");
        printf("1. Add a new book\n");
        printf("2. Print all books\n");
        printf("3. Search books by title\n");
        printf("4. Delete book by title\n");
        printf("5. Edit book information\n");
        printf("6. Sort library\n");
        printf("7. Find earliest book published after a year\n");
        printf("8. Save library to file\n");
        printf("9. Load library from file\n");
        printf("0. Exit\n");
        printf("==============================================\n");
}

int main(){
    Library lib;
    if (!init_library(&lib)) {
        printf("Failed to initialize library!\n");
        return 1;
    }
	int choice = -1;
	while (true) {
		print_menu();
		if (!input_int("Select an option (0-9): ", &choice)) {
			printf("Input stream closed. Exiting...\n");
			break;
		}

		switch (choice) {
		case 1:
			add_interactive_library(&lib);
			break;
		case 2:
			print_library(&lib);
			break;
		case 3:
			search_interactive_title_library(&lib);
			break;
		case 4:
			delete_interactive_library(&lib);
			break;
		case 5:
			edit_interactive_library(&lib);
			break;
		case 6:
			sort_interactive_library(&lib);
			break;
		case 7:
			find_book_after_year(&lib);
			break;
		case 8:
			save_interactive_library(&lib);
			break;
		case 9:
			load_interactive_library(&lib);
			break;
		case 0:
			free_library(&lib);
			printf("Memory freed. Goodbye!\n");
			return 0;
		default:
			printf("Invalid option! Please choose from 0 to 9.\n");
			break;
		}
	}

	free_library(&lib);
	return 0;
}


