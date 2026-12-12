Inventory Management System:

Work division:
George: Tests and Documentation
Enzo: functions.c and functions.h and Documentation and CMakeLists.txt
Luca: main.c and README and Documentation

Features:
- Add a new inventory item
- Remove an item
- Search for an item by ID or by name (case-insenstive)
- Update item stock
- Update item price
- Display inventory items
- Display low stock items

Project Structure:
main.c: Program main where the menu loops and user runs
functions.h: Struct definitions, status codes, and function definitions
functions.c: Inventory logic and user interface functions
tests.c: Unit tests for the inventory logic
CMakeLists.txt: Build configuration

Notes:
The functions.c has two layers:

Core logic - all the functions that actually do the work are in core logic separate from the UI features so they are easier to test.

User Interface - all the user interface features are in this layer so it is separate from the core functions.

Building and Running:
1. Open the project folder in CLion and reload the CMake project.
2. Choose the inventory run configuration and click run to use the program.
3. Choose inventory_tests and click run to run the unit tests.

Command line:
To run inventory:
gcc -std=c11 -Wall -Wextra -o inventory main.c functions.c
./inventory

To run unit tests:
gcc -std=c11 -Wall -Wextra -o inventory_tests tests.c functions.c -lm
./inventory_tests

Unit Testing:
Each tests will print Pass or Fail, with a summary of total checks and failures.

Example Run:
===== Inventory Management System =====
1. Add a new item
2. Remove an item
3. Search for an item (ID or name)
4. Update item quantity
5. Update item price
6. Display all items
7. Display low-stock items
0. Exit
Choose an option: 1
Item ID: 123456
Item name: Chips
Quantity in stock: 1400
Price: 3.99
Item added.