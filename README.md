# Capistone-project-using-C
Canteen management system developed using C programming.
# Campus Canteen Order and Inventory Management System

## 1. Project Title and Problem Statement

**Project Title:** Campus Canteen Order and Inventory Management System

Manual canteen operations make it difficult to manage menu stock, customer orders, billing and sales records together. This project provides a C-based console system to manage these operations and reduce stock-tracking and calculation errors.

## 2. Team Details

**Team Members:** Piyush, Lakshya, Aditya  
**Programme:** B.Tech CSE  
**Batch:** 16  
**University:** UPES, Dehradun

## 3. Objectives and Features

- Manage food items and available stock.
- Add, search, modify and delete food items.
- Place customer orders with stock validation.
- Generate itemised bills.
- Support Cash, Card and UPI payments.
- Automatically update stock after billing.
- Display low-stock items.
- Display sales summary and canteen dashboard.
- Save and load records using files.

## 4. Algorithm / Program Flow

1. Start the program and load saved records.
2. Display the main menu.
3. Accept the user's choice.
4. Perform the selected inventory, ordering, billing or dashboard operation.
5. While placing an order, check whether sufficient stock is available.
6. Generate the bill and accept payment.
7. Update stock and save the completed order.
8. Return to the main menu.
9. Save records and free allocated memory before exiting.

## 5. C Programming Concepts Used

- Structures and Union
- Enums
- Functions
- Arrays and Strings
- Pointers and Double Pointers
- Dynamic Memory Allocation (`malloc`, `realloc`, `free`)
- File Handling
- `static`, `const` and `register`
- Modular Programming
- Input Validation

## 6. Compilation and Execution

Compile the program using GCC:

```bash
gcc main.c inventory.c orders.c billing.c dashboard.c file_handler.c -o canteen
```

Run on Windows:

```bash
canteen.exe
```

Run on Linux:

```bash
./canteen
```

## 7. Sample Test Cases

**Test 1: Add Food Item**  
Expected: Valid food item should be added.  
Actual: Item added successfully.

**Test 2: Duplicate Item Code**  
Expected: Duplicate code should be rejected.  
Actual: Code already exists.

**Test 3: Order More Than Available Stock**  
Expected: Order should not be accepted.  
Actual: Insufficient stock message displayed.

**Test 4: Generate Bill**  
Expected: Bill total should be calculated and payment accepted.  
Actual: Bill generated successfully and stock updated.

**Test 5: Low Stock**  
Expected: Items with low quantity should be displayed.  
Actual: Low-stock items displayed correctly.

**Test 6: Save and Restart**  
Expected: Previous records should remain available.  
Actual: Saved records are loaded when the program starts again.

## Conclusion

The Campus Canteen Order and Inventory Management System manages inventory, ordering, billing, payments and sales using C programming. It demonstrates practical use of structures, pointers, dynamic memory allocation, file handling and modular programming.
