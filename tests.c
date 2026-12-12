#include <stdio.h>
#include <string.h>
#include <math.h>
#include "functions.h"

static int tests_run = 0;
static int tests_failed = 0;

#define CHECK(cond)                                                        \
    do {                                                                   \
        tests_run++;                                                       \
        if (!(cond)) {                                                     \
            tests_failed++;                                                \
            printf("  FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);       \
        }                                                                  \
    } while (0)

#define RUN(test)                                                          \
    do {                                                                   \
        int before = tests_failed;                                         \
        test();                                                            \
        printf("[%s] %s\n", tests_failed == before ? "PASS" : "FAIL", #test); \
    } while (0)

/* Builds an inventory with three known items. */
static void setup(Inventory *inv) {
    inv_init(inv);
    inv_add(inv, 1, "Hammer", 10, 12.50);
    inv_add(inv, 2, "Screwdriver", 3, 7.25);
    inv_add(inv, 3, "Hammock", 5, 40.00);
}

static void test_init_and_free(void) {
    Inventory inv;
    CHECK(inv_init(&inv) == INV_OK);
    CHECK(inv.count == 0);
    CHECK(inv.capacity == INITIAL_CAPACITY);
    inv_free(&inv);
    CHECK(inv.items == NULL);
    CHECK(inv.count == 0);
}

static void test_add_valid(void) {
    Inventory inv;
    inv_init(&inv);
    CHECK(inv_add(&inv, 7, "Wrench", 4, 9.99) == INV_OK);
    CHECK(inv.count == 1);
    CHECK(inv.items[0].id == 7);
    CHECK(strcmp(inv.items[0].name, "Wrench") == 0);
    CHECK(inv.items[0].quantity == 4);
    CHECK(fabs(inv.items[0].price - 9.99) < 1e-9);
    inv_free(&inv);
}

static void test_add_duplicate_id(void) {
    Inventory inv;
    setup(&inv);
    CHECK(inv_add(&inv, 1, "Another", 1, 1.0) == INV_ERR_DUPLICATE);
    CHECK(inv.count == 3);
    inv_free(&inv);
}

static void test_add_invalid(void) {
    Inventory inv;
    inv_init(&inv);
    CHECK(inv_add(&inv, -1, "Bad", 1, 1.0) == INV_ERR_INVALID);
    CHECK(inv_add(&inv, 1, "", 1, 1.0) == INV_ERR_INVALID);
    CHECK(inv_add(&inv, 1, NULL, 1, 1.0) == INV_ERR_INVALID);
    CHECK(inv_add(&inv, 1, "Bad", -5, 1.0) == INV_ERR_INVALID);
    CHECK(inv_add(&inv, 1, "Bad", 1, -0.01) == INV_ERR_INVALID);
    CHECK(inv.count == 0);
    inv_free(&inv);
}

static void test_add_long_name_truncated(void) {
    Inventory inv;
    inv_init(&inv);
    char long_name[200];
    memset(long_name, 'a', sizeof long_name - 1);
    long_name[sizeof long_name - 1] = '\0';
    CHECK(inv_add(&inv, 1, long_name, 1, 1.0) == INV_OK);
    CHECK(strlen(inv.items[0].name) == NAME_LEN - 1);
    inv_free(&inv);
}

static void test_growth_past_capacity(void) {
    Inventory inv;
    inv_init(&inv);
    for (int i = 0; i < 50; i++)
        CHECK(inv_add(&inv, i, "Item", i, 1.0) == INV_OK);
    CHECK(inv.count == 50);
    CHECK(inv.capacity >= 50);
    CHECK(inv.items[49].id == 49);
    inv_free(&inv);
}

static void test_find_by_id(void) {
    Inventory inv;
    setup(&inv);
    CHECK(inv_find_by_id(&inv, 1) == 0);
    CHECK(inv_find_by_id(&inv, 3) == 2);
    CHECK(inv_find_by_id(&inv, 99) == -1);
    inv_free(&inv);
}

static void test_remove(void) {
    Inventory inv;
    setup(&inv);
    CHECK(inv_remove(&inv, 2) == INV_OK);
    CHECK(inv.count == 2);
    CHECK(inv_find_by_id(&inv, 2) == -1);
    CHECK(inv.items[0].id == 1 && inv.items[1].id == 3);
    CHECK(inv_remove(&inv, 2) == INV_ERR_NOT_FOUND);
    CHECK(inv_remove(&inv, 1) == INV_OK);
    CHECK(inv_remove(&inv, 3) == INV_OK);
    CHECK(inv.count == 0);
    inv_free(&inv);
}

static void test_search_name(void) {
    Inventory inv;
    setup(&inv);
    int idx[3];
    CHECK(inv_search_name(&inv, "hamm", idx) == 2);
    CHECK(idx[0] == 0 && idx[1] == 2);
    CHECK(inv_search_name(&inv, "SCREW", idx) == 1);
    CHECK(idx[0] == 1);
    CHECK(inv_search_name(&inv, "nothing", idx) == 0);
    CHECK(inv_search_name(&inv, "hammer", NULL) == 1);
    CHECK(inv_search_name(&inv, "", NULL) == 3);
    inv_free(&inv);
}

static void test_contains_ignore_case(void) {
    CHECK(contains_ignore_case("Hammer", "mmE") == 1);
    CHECK(contains_ignore_case("Hammer", "hammers") == 0);
    CHECK(contains_ignore_case("", "a") == 0);
    CHECK(contains_ignore_case("abc", "") == 1);
}

static void test_set_quantity(void) {
    Inventory inv;
    setup(&inv);
    CHECK(inv_set_quantity(&inv, 1, 42) == INV_OK);
    CHECK(inv.items[0].quantity == 42);
    CHECK(inv_set_quantity(&inv, 1, 0) == INV_OK);
    CHECK(inv.items[0].quantity == 0);
    CHECK(inv_set_quantity(&inv, 1, -1) == INV_ERR_INVALID);
    CHECK(inv.items[0].quantity == 0);
    CHECK(inv_set_quantity(&inv, 99, 5) == INV_ERR_NOT_FOUND);
    inv_free(&inv);
}

static void test_set_price(void) {
    Inventory inv;
    setup(&inv);
    CHECK(inv_set_price(&inv, 2, 8.75) == INV_OK);
    CHECK(fabs(inv.items[1].price - 8.75) < 1e-9);
    CHECK(inv_set_price(&inv, 2, -1.0) == INV_ERR_INVALID);
    CHECK(fabs(inv.items[1].price - 8.75) < 1e-9);
    CHECK(inv_set_price(&inv, 99, 1.0) == INV_ERR_NOT_FOUND);
    inv_free(&inv);
}

static void test_low_stock(void) {
    Inventory inv;
    setup(&inv); /* quantities: 10, 3, 5 */
    int idx[3];
    CHECK(inv_low_stock(&inv, 2, idx) == 0);
    CHECK(inv_low_stock(&inv, 3, idx) == 1);
    CHECK(idx[0] == 1);
    CHECK(inv_low_stock(&inv, 5, idx) == 2);
    CHECK(idx[0] == 1 && idx[1] == 2);
    CHECK(inv_low_stock(&inv, 100, NULL) == 3);
    inv_free(&inv);
}

static void test_empty_inventory(void) {
    Inventory inv;
    inv_init(&inv);
    CHECK(inv_find_by_id(&inv, 1) == -1);
    CHECK(inv_search_name(&inv, "x", NULL) == 0);
    CHECK(inv_low_stock(&inv, 10, NULL) == 0);
    CHECK(inv_remove(&inv, 1) == INV_ERR_NOT_FOUND);
    inv_free(&inv);
}

int main(void) {
    RUN(test_init_and_free);
    RUN(test_add_valid);
    RUN(test_add_duplicate_id);
    RUN(test_add_invalid);
    RUN(test_add_long_name_truncated);
    RUN(test_growth_past_capacity);
    RUN(test_find_by_id);
    RUN(test_remove);
    RUN(test_search_name);
    RUN(test_contains_ignore_case);
    RUN(test_set_quantity);
    RUN(test_set_price);
    RUN(test_low_stock);
    RUN(test_empty_inventory);

    printf("\n%d checks, %d failed\n", tests_run, tests_failed);
    return tests_failed == 0 ? 0 : 1;
}