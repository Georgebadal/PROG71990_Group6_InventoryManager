#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "functions.h"

#define LINE_LEN 128

//Core Logic
InvStatus inv_init(Inventory *inv) {
    inv->items = malloc(INITIAL_CAPACITY * sizeof(Item));
    inv->count = 0;
    inv->capacity = 0;
    if (inv->items == NULL) return INV_ERR_MEMORY;
    inv->capacity = INITIAL_CAPACITY;
    return INV_OK;
}

void inv_free(Inventory *inv) {
    free(inv->items);
    inv->items = NULL;
    inv->count = 0;
    inv->capacity = 0;
}

int inv_find_by_id(const Inventory *inv, int id) {
    for (int i = 0; i < inv->count; i++)
        if (inv->items[i].id == id) return i;
    return -1;
}

InvStatus inv_add(Inventory *inv, int id, const char *name, int quantity, double price) {
    if (id < 0 || name == NULL || name[0] == '\0' || quantity < 0 || price < 0)
        return INV_ERR_INVALID;
    if (inv_find_by_id(inv, id) != -1) return INV_ERR_DUPLICATE;

    if (inv->count == inv->capacity) {
        int new_cap = inv->capacity > 0 ? inv->capacity * 2 : INITIAL_CAPACITY;
        Item *tmp = realloc(inv->items, new_cap * sizeof(Item));
        if (tmp == NULL) return INV_ERR_MEMORY;
        inv->items = tmp;
        inv->capacity = new_cap;
    }

    Item *it = &inv->items[inv->count];
    it->id = id;
    snprintf(it->name, sizeof it->name, "%s", name);
    it->quantity = quantity;
    it->price = price;
    inv->count++;
    return INV_OK;
}

InvStatus inv_remove(Inventory *inv, int id) {
    int idx = inv_find_by_id(inv, id);
    if (idx == -1) return INV_ERR_NOT_FOUND;
    for (int i = idx; i < inv->count - 1; i++) inv->items[i] = inv->items[i + 1];
    inv->count--;
    return INV_OK;
}

int contains_ignore_case(const char *text, const char *pattern) {
    size_t tl = strlen(text), pl = strlen(pattern);
    if (pl == 0) return 1;
    for (size_t i = 0; i + pl <= tl; i++) {
        size_t j = 0;
        while (j < pl &&
               tolower((unsigned char)text[i + j]) == tolower((unsigned char)pattern[j]))
            j++;
        if (j == pl) return 1;
    }
    return 0;
}

int inv_search_name(const Inventory *inv, const char *pattern, int *indices) {
    int found = 0;
    for (int i = 0; i < inv->count; i++) {
        if (contains_ignore_case(inv->items[i].name, pattern)) {
            if (indices != NULL) indices[found] = i;
            found++;
        }
    }
    return found;
}

InvStatus inv_set_quantity(Inventory *inv, int id, int quantity) {
    if (quantity < 0) return INV_ERR_INVALID;
    int idx = inv_find_by_id(inv, id);
    if (idx == -1) return INV_ERR_NOT_FOUND;
    inv->items[idx].quantity = quantity;
    return INV_OK;
}

InvStatus inv_set_price(Inventory *inv, int id, double price) {
    if (price < 0) return INV_ERR_INVALID;
    int idx = inv_find_by_id(inv, id);
    if (idx == -1) return INV_ERR_NOT_FOUND;
    inv->items[idx].price = price;
    return INV_OK;
}

int inv_low_stock(const Inventory *inv, int threshold, int *indices) {
    int found = 0;
    for (int i = 0; i < inv->count; i++) {
        if (inv->items[i].quantity <= threshold) {
            if (indices != NULL) indices[found] = i;
            found++;
        }
    }
    return found;
}

//UI
static void read_line(const char *prompt, char *buf, size_t size) {
    printf("%s", prompt);
    if (fgets(buf, (int)size, stdin) == NULL) {
        buf[0] = '\0';
        return;
    }
    buf[strcspn(buf, "\n")] = '\0';
}

int read_int(const char *prompt) {
    char line[LINE_LEN];
    char *end;
    while (1) {
        read_line(prompt, line, sizeof line);
        long v = strtol(line, &end, 10);
        if (end != line && *end == '\0') return (int)v;
        printf("Invalid number, try again.\n");
    }
}

static double read_double(const char *prompt) {
    char line[LINE_LEN];
    char *end;
    while (1) {
        read_line(prompt, line, sizeof line);
        double v = strtod(line, &end);
        if (end != line && *end == '\0') return v;
        printf("Invalid number, try again.\n");
    }
}

static int read_nonneg_int(const char *prompt) {
    int v;
    while ((v = read_int(prompt)) < 0) printf("Value cannot be negative.\n");
    return v;
}

static double read_nonneg_double(const char *prompt) {
    double v;
    while ((v = read_double(prompt)) < 0) printf("Value cannot be negative.\n");
    return v;
}

static void print_header(void) {
    printf("%-8s %-30s %10s %12s\n", "ID", "Name", "Quantity", "Price");
    printf("------------------------------------------------------------------\n");
}

static void print_item(const Item *it) {
    printf("%-8d %-30s %10d %12.2f\n", it->id, it->name, it->quantity, it->price);
}

static void report_status(InvStatus s, const char *success_msg) {
    switch (s) {
        case INV_OK:            printf("%s\n", success_msg); break;
        case INV_ERR_DUPLICATE: printf("An item with that ID already exists.\n"); break;
        case INV_ERR_NOT_FOUND: printf("No item with that ID.\n"); break;
        case INV_ERR_INVALID:   printf("Invalid input.\n"); break;
        case INV_ERR_MEMORY:    printf("Out of memory.\n"); break;
    }
}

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

void ui_add_item(Inventory *inv) {
    char name[NAME_LEN];
    int id = read_nonneg_int("Item ID: ");
    read_line("Item name: ", name, sizeof name);
    int qty = read_nonneg_int("Quantity in stock: ");
    double price = read_nonneg_double("Price: ");
    report_status(inv_add(inv, id, name, qty, price), "Item added.");
}

void ui_remove_item(Inventory *inv) {
    int id = read_int("ID of item to remove: ");
    report_status(inv_remove(inv, id), "Item removed.");
}

void ui_search_item(const Inventory *inv) {
    printf("Search by (1) ID or (2) name\n");
    int choice = read_int("Choice: ");
    if (choice == 1) {
        int id = read_int("ID: ");
        int idx = inv_find_by_id(inv, id);
        if (idx == -1) {
            printf("No item with ID %d.\n", id);
            return;
        }
        print_header();
        print_item(&inv->items[idx]);
    } else if (choice == 2) {
        char name[NAME_LEN];
        read_line("Name (or part of name): ", name, sizeof name);
        int *matches = malloc((inv->count > 0 ? inv->count : 1) * sizeof(int));
        if (matches == NULL) {
            printf("Out of memory.\n");
            return;
        }
        int n = inv_search_name(inv, name, matches);
        if (n == 0) {
            printf("No matching items.\n");
        } else {
            print_header();
            for (int i = 0; i < n; i++) print_item(&inv->items[matches[i]]);
        }
        free(matches);
    } else {
        printf("Invalid choice.\n");
    }
}

void ui_update_quantity(Inventory *inv) {
    int id = read_int("ID of item: ");
    int qty = read_nonneg_int("New quantity: ");
    report_status(inv_set_quantity(inv, id, qty), "Quantity updated.");
}

void ui_update_price(Inventory *inv) {
    int id = read_int("ID of item: ");
    double price = read_nonneg_double("New price: ");
    report_status(inv_set_price(inv, id, price), "Price updated.");
}

void ui_display_all(const Inventory *inv) {
    if (inv->count == 0) {
        printf("Inventory is empty.\n");
        return;
    }
    print_header();
    for (int i = 0; i < inv->count; i++) print_item(&inv->items[i]);
}

void ui_display_low_stock(const Inventory *inv) {
    int threshold = read_nonneg_int("Show items with quantity at or below: ");
    int *matches = malloc((inv->count > 0 ? inv->count : 1) * sizeof(int));
    if (matches == NULL) {
        printf("Out of memory.\n");
        return;
    }
    int n = inv_low_stock(inv, threshold, matches);
    if (n == 0) {
        printf("No items at or below %d.\n", threshold);
    } else {
        print_header();
        for (int i = 0; i < n; i++) print_item(&inv->items[matches[i]]);
    }
    free(matches);
}
