#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "functions.h"

// Maximum length for user input
#define LINE_LEN 128

// ==================== Core Logic ====================

// Initialize the inventory and allocate memory for items
InvStatus inv_init(Inventory *inv) {
    inv->items = malloc(INITIAL_CAPACITY * sizeof(Item));
    inv->count = 0;
    inv->capacity = 0;

    // Check if memory allocation failed
    if (inv->items == NULL) return INV_ERR_MEMORY;

    inv->capacity = INITIAL_CAPACITY;
    return INV_OK;
}

// Free allocated memory and reset the inventory
void inv_free(Inventory *inv) {
    free(inv->items);
    inv->items = NULL;
    inv->count = 0;
    inv->capacity = 0;
}

// Search through the inventory for a matching ID
int inv_find_by_id(const Inventory *inv, int id) {
    for (int i = 0; i < inv->count; i++)
        if (inv->items[i].id == id) return i;

    // Return -1 if the item was not found
    return -1;
}

// Add a new item to the inventory
InvStatus inv_add(Inventory *inv, int id, const char *name, int quantity, double price) {

    // Validate the information before adding the item
    if (id < 0 || name == NULL || name[0] == '\0' || quantity < 0 || price < 0)
        return INV_ERR_INVALID;

    // Prevent duplicate item IDs
    if (inv_find_by_id(inv, id) != -1) return INV_ERR_DUPLICATE;

    // Increase the inventory capacity when it becomes full
    if (inv->count == inv->capacity) {
        int new_cap = inv->capacity > 0 ? inv->capacity * 2 : INITIAL_CAPACITY;

        // Reallocate memory for additional items
        Item *tmp = realloc(inv->items, new_cap * sizeof(Item));

        // Check if memory reallocation failed
        if (tmp == NULL) return INV_ERR_MEMORY;

        inv->items = tmp;
        inv->capacity = new_cap;
    }

    // Store the new item's information
    Item *it = &inv->items[inv->count];
    it->id = id;
    snprintf(it->name, sizeof it->name, "%s", name);
    it->quantity = quantity;
    it->price = price;

    // Increase the total number of items
    inv->count++;
    return INV_OK;
}

// Remove an item using its ID
InvStatus inv_remove(Inventory *inv, int id) {
    int idx = inv_find_by_id(inv, id);

    // Check if the item exists
    if (idx == -1) return INV_ERR_NOT_FOUND;

    // Shift the remaining items to fill the empty position
    for (int i = idx; i < inv->count - 1; i++)
        inv->items[i] = inv->items[i + 1];

    // Decrease the total number of items
    inv->count--;
    return INV_OK;
}

// Check if text contains a pattern regardless of capitalization
int contains_ignore_case(const char *text, const char *pattern) {
    size_t tl = strlen(text), pl = strlen(pattern);

    // An empty pattern matches any text
    if (pl == 0) return 1;

    // Search through the text for a matching pattern
    for (size_t i = 0; i + pl <= tl; i++) {
        size_t j = 0;

        // Convert characters to lowercase before comparing
        while (j < pl &&
               tolower((unsigned char)text[i + j]) == tolower((unsigned char)pattern[j]))
            j++;

        // Return 1 if the entire pattern matches
        if (j == pl) return 1;
    }

    // Return 0 if no match was found
    return 0;
}

// Search for items using their full or partial name
int inv_search_name(const Inventory *inv, const char *pattern, int *indices) {
    int found = 0;

    // Loop through all items in the inventory
    for (int i = 0; i < inv->count; i++) {
        if (contains_ignore_case(inv->items[i].name, pattern)) {

            // Store the matching item's index if an array was provided
            if (indices != NULL) indices[found] = i;
            found++;
        }
    }

    // Return the total number of matching items
    return found;
}

// Update the quantity of an existing item
InvStatus inv_set_quantity(Inventory *inv, int id, int quantity) {

    // Prevent negative quantities
    if (quantity < 0) return INV_ERR_INVALID;

    // Find the item using its ID
    int idx = inv_find_by_id(inv, id);
    if (idx == -1) return INV_ERR_NOT_FOUND;

    // Update the item's quantity
    inv->items[idx].quantity = quantity;
    return INV_OK;
}

// Update the price of an existing item
InvStatus inv_set_price(Inventory *inv, int id, double price) {

    // Prevent negative prices
    if (price < 0) return INV_ERR_INVALID;

    // Find the item using its ID
    int idx = inv_find_by_id(inv, id);
    if (idx == -1) return INV_ERR_NOT_FOUND;

    // Update the item's price
    inv->items[idx].price = price;
    return INV_OK;
}

// Find items that are at or below the low-stock threshold
int inv_low_stock(const Inventory *inv, int threshold, int *indices) {
    int found = 0;

    // Check the quantity of each item
    for (int i = 0; i < inv->count; i++) {
        if (inv->items[i].quantity <= threshold) {

            // Store the index of each low-stock item if requested
            if (indices != NULL) indices[found] = i;
            found++;
        }
    }

    // Return the number of low-stock items
    return found;
}

// ==================== User Interface ====================

// Read a line of text entered by the user
static void read_line(const char *prompt, char *buf, size_t size) {
    printf("%s", prompt);

    // Check if reading the input failed
    if (fgets(buf, (int)size, stdin) == NULL) {
        buf[0] = '\0';
        return;
    }

    // Remove the newline character from the input
    buf[strcspn(buf, "\n")] = '\0';
}

// Read and validate an integer entered by the user
int read_int(const char *prompt) {
    char line[LINE_LEN];
    char *end;

    // Continue asking until a valid number is entered
    while (1) {
        read_line(prompt, line, sizeof line);

        // Convert the string into an integer value
        long v = strtol(line, &end, 10);

        // Check if the entire input is a valid number
        if (end != line && *end == '\0') return (int)v;

        printf("Invalid number, try again.\n");
    }
}

// Read and validate a decimal number entered by the user
static double read_double(const char *prompt) {
    char line[LINE_LEN];
    char *end;

    // Continue asking until a valid decimal is entered
    while (1) {
        read_line(prompt, line, sizeof line);

        // Convert the string into a double
        double v = strtod(line, &end);

        // Check if the entire input is valid
        if (end != line && *end == '\0') return v;

        printf("Invalid number, try again.\n");
    }
}

// Read an integer and prevent negative values
static int read_nonneg_int(const char *prompt) {
    int v;

    // Continue asking if the number is negative
    while ((v = read_int(prompt)) < 0)
        printf("Value cannot be negative.\n");

    return v;
}

// Read a decimal number and prevent negative values
static double read_nonneg_double(const char *prompt) {
    double v;

    // Continue asking if the number is negative
    while ((v = read_double(prompt)) < 0)
        printf("Value cannot be negative.\n");

    return v;
}

// Display the column headers for the inventory
static void print_header(void) {
    printf("%-8s %-30s %10s %12s\n", "ID", "Name", "Quantity", "Price");
    printf("------------------------------------------------------------------\n");
}

// Display an item's information in a formatted row
static void print_item(const Item *it) {
    printf("%-8d %-30s %10d %12.2f\n", it->id, it->name, it->quantity, it->price);
}

// Display a message based on the result of an operation
static void report_status(InvStatus s, const char *success_msg) {
    switch (s) {
        case INV_OK:            printf("%s\n", success_msg); break;
        case INV_ERR_DUPLICATE: printf("An item with that ID already exists.\n"); break;
        case INV_ERR_NOT_FOUND: printf("No item with that ID.\n"); break;
        case INV_ERR_INVALID:   printf("Invalid input.\n"); break;
        case INV_ERR_MEMORY:    printf("Out of memory.\n"); break;
    }
}

// Display the main inventory menu
void print_menu(void) {
    printf("\n===== Inventory Management System =====\n");
    printf("1. Add a new item\n");
    printf("2. Remove an item\n");
    printf("3. Search for an item (ID or name)\n");
    printf("4. Update item quantity\n");
    printf("5. Update item price\n");
    printf("6. Display all items\n");
    printf("7. Display low-stock items\n");
    printf("0. Exit\n");
}

// Collect the information needed to add a new item
void ui_add_item(Inventory *inv) {
    char name[NAME_LEN];

    // Ask the user for the item's information
    int id = read_nonneg_int("Item ID: ");
    read_line("Item name: ", name, sizeof name);
    int qty = read_nonneg_int("Quantity in stock: ");
    double price = read_nonneg_double("Price: ");

    // Add the item and display the result
    report_status(inv_add(inv, id, name, qty, price), "Item added.");
}

// Ask the user which item they want to remove
void ui_remove_item(Inventory *inv) {
    int id = read_int("ID of item to remove: ");

    // Remove the item and display the result
    report_status(inv_remove(inv, id), "Item removed.");
}

// Allow the user to search for an item by ID or name
void ui_search_item(const Inventory *inv) {
    printf("Search by (1) ID or (2) name\n");
    int choice = read_int("Choice: ");

    // Search using the item's ID
    if (choice == 1) {
        int id = read_int("ID: ");
        int idx = inv_find_by_id(inv, id);

        // Check if the requested item exists
        if (idx == -1) {
            printf("No item with ID %d.\n", id);
            return;
        }

        // Display the matching item
        print_header();
        print_item(&inv->items[idx]);

    // Search using the item's name
    } else if (choice == 2) {
        char name[NAME_LEN];
        read_line("Name (or part of name): ", name, sizeof name);

        // Allocate memory to store matching item indices
        int *matches = malloc((inv->count > 0 ? inv->count : 1) * sizeof(int));

        // Check if memory allocation failed
        if (matches == NULL) {
            printf("Out of memory.\n");
            return;
        }

        // Search the inventory for matching names
        int n = inv_search_name(inv, name, matches);

        // Display the search results
        if (n == 0) {
            printf("No matching items.\n");
        } else {
            print_header();

            // Display each matching item
            for (int i = 0; i < n; i++)
                print_item(&inv->items[matches[i]]);
        }

        // Free the temporary memory used for searching
        free(matches);

    } else {
        printf("Invalid choice.\n");
    }
}

// Allow the user to update an item's quantity
void ui_update_quantity(Inventory *inv) {
    int id = read_int("ID of item: ");
    int qty = read_nonneg_int("New quantity: ");

    // Update the quantity and display the result
    report_status(inv_set_quantity(inv, id, qty), "Quantity updated.");
}

// Allow the user to update an item's price
void ui_update_price(Inventory *inv) {
    int id = read_int("ID of item: ");
    double price = read_nonneg_double("New price: ");

    // Update the price and display the result
    report_status(inv_set_price(inv, id, price), "Price updated.");
}

// Display all items currently stored in the inventory
void ui_display_all(const Inventory *inv) {

    // Check if the inventory is empty
    if (inv->count == 0) {
        printf("Inventory is empty.\n");
        return;
    }

    // Display the inventory headers
    print_header();

    // Loop through and display every item
    for (int i = 0; i < inv->count; i++)
        print_item(&inv->items[i]);
}

// Display items that are running low in stock
void ui_display_low_stock(const Inventory *inv) {

    // Ask the user for the low-stock threshold
    int threshold = read_nonneg_int("Show items with quantity at or below: ");

    // Allocate memory to store matching item indices
    int *matches = malloc((inv->count > 0 ? inv->count : 1) * sizeof(int));

    // Check if memory allocation failed
    if (matches == NULL) {
        printf("Out of memory.\n");
        return;
    }

    // Find all items at or below the threshold
    int n = inv_low_stock(inv, threshold, matches);

    // Check if any low-stock items were found
    if (n == 0) {
        printf("No items at or below %d.\n", threshold);
    } else {
        print_header();

        // Display each low-stock item
        for (int i = 0; i < n; i++)
            print_item(&inv->items[matches[i]]);
    }

    // Free the temporary allocated memory
    free(matches);
}