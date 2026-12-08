# Online Shopping Cart System (C)

A menu-driven console application demonstrating a simple online shopping cart using a **singly linked list**.

## Features
- Display available products
- Add a product to the cart
- View cart and total amount
- Remove a product from the cart
- Checkout and generate a bill

## Data structure
Each cart node stores a product name, price, quantity, and a pointer to the next node.

## Requirements
- GCC compiler (or any standard C compiler)

## Compile and run
```bash
gcc online_shopping_cart.c -o shopping_cart
./shopping_cart
```
On Windows:
```bash
gcc online_shopping_cart.c -o shopping_cart.exe
shopping_cart.exe
```

## Sample workflow
Choose `1` to view products, `2` to add an item, `3` to view the cart, and `5` to checkout.

## Project structure
```text
Online-Shopping-Cart-C/
├── online_shopping_cart.c
└── README.md
```
