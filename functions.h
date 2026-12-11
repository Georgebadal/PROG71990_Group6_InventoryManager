#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#define NAME_LEN 50
#define INITIAL_CAPACITY 4

typedef struct {
    int id;
    char name[NAME_LEN];
    int quantity;
    double price;
} Item;

typedef struct {
    Item *items;
    int count;
    int capacity;
} Inventory;

typedef enum {
    INV_OK = 0,
    INV_ERR_DUPLICATE,
    INV_ERR_NOT_FOUND,
    INV_ERR_INVALID,
    INV_ERR_MEMORY
} InvStatus;

//Core logic
InvStatus inv_init(Inventory *inv);
void inv_free(Inventory *inv);

//Adds or removes item
InvStatus inv_add(Inventory *inv, int id, const char *name, int quantity, double price);
InvStatus inv_remove(Inventory *inv, int id);

//Returns item index or -1 if it is not found
int inv_find_by_id(const Inventory *inv, int id);
int inv_search_name(const Inventory *inv, const char *pattern, int *indices);

//Sets quantity / price of item
InvStatus inv_set_quantity(Inventory *inv, int id, int quantity);
InvStatus inv_set_price(Inventory *inv, int id, double price);

//Checks for items bellow the given number
int inv_low_stock(const Inventory *inv, int threshold, int *indices);

int contains_ignore_case(const char *text, const char *pattern);

//UI
void print_menu(void);
void ui_add_item(Inventory *inv);
void ui_remove_item(Inventory *inv);
void ui_search_item(const Inventory *inv);
void ui_update_quantity(Inventory *inv);
void ui_update_price(Inventory *inv);
void ui_display_all(const Inventory *inv);
void ui_display_low_stock(const Inventory *inv);
int read_int(const char *prompt);

#endif
