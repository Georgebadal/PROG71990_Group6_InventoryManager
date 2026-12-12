#include <stdio.h>
#include "functions.h"

int main(void) {
    Inventory inv;
    if (inv_init(&inv) != INV_OK) {
        fprintf(stderr, "Failed to allocate inventory.\n");
        return 1;
    }

    int choice;
    do {
        print_menu();
        choice = read_int("Choose an option: ");
        switch (choice) {
        case 1: ui_add_item(&inv); break;
        case 2: ui_remove_item(&inv); break;
        case 3: ui_search_item(&inv); break;
        case 4: ui_update_quantity(&inv); break;
        case 5: ui_update_price(&inv); break;
        case 6: ui_display_all(&inv); break;
        case 7: ui_display_low_stock(&inv); break;
        case 0: printf("Goodbye!\n"); break;
        default: printf("Invalid option.\n");
        }
    } while (choice != 0);

    inv_free(&inv);
    return 0;
}