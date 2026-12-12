#include <stdio.h>
#include "functions.h"

int main(void) {

    // Create and initialize the inventory
    Inventory inv;

    // Check if the inventory was allocated successfully
    if (inv_init(&inv) != INV_OK) {
        fprintf(stderr, "Failed to allocate inventory.\n");
        return 1;
    }

    // Stores the user's menu selection
    int choice;

    // Continue running the program until the user chooses to exit
    do {
        // Display the inventory menu
        print_menu();

        // Get the user's input
        choice = read_int("Choose an option: ");

        // Run the function based on the user's selection
        switch (choice) {

        // Add a new item to the inventory
        case 1: ui_add_item(&inv); break;

        // Remove an existing item
        case 2: ui_remove_item(&inv); break;

        // Search for an item in the inventory
        case 3: ui_search_item(&inv); break;

        // Update the quantity of an item
        case 4: ui_update_quantity(&inv); break;

        // Update the price of an item
        case 5: ui_update_price(&inv); break;

        // Display all items in the inventory
        case 6: ui_display_all(&inv); break;

        // Display items that are low in stock
        case 7: ui_display_low_stock(&inv); break;

        // Exit the program
        case 0: printf("Goodbye!\n"); break;

        // Handle invalid menu selections
        default: printf("Invalid option.\n");
        }

    } while (choice != 0);

    // Free the allocated memory to prevent memory leaks
    inv_free(&inv);

    // End the program successfully
    return 0;
}