#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME 50

typedef struct CartNode {
    int product_id;
    char name[MAX_NAME];
    float price;
    int quantity;
    struct CartNode *next;
} CartNode;

typedef struct {
    int id;
    char name[MAX_NAME];
    float price;
} Product;

Product products[] = {
    {1, "Notebook", 50.00f},
    {2, "Pen", 10.00f},
    {3, "Backpack", 650.00f},
    {4, "Water Bottle", 120.00f}
};
const int PRODUCT_COUNT = sizeof(products) / sizeof(products[0]);

CartNode *find_item(CartNode *head, int id) {
    while (head != NULL) {
        if (head->product_id == id) return head;
        head = head->next;
    }
    return NULL;
}

void show_products(void) {
    int i;
    printf("\n--- AVAILABLE PRODUCTS ---\n");
    printf("ID   Product              Price\n");
    for (i = 0; i < PRODUCT_COUNT; i++)
        printf("%-4d %-20s Rs. %.2f\n",
               products[i].id, products[i].name, products[i].price);
}

void add_to_cart(CartNode **head) {
    int id, qty, i;
    CartNode *item, *node;
    show_products();
    printf("Enter product ID: ");
    if (scanf("%d", &id) != 1) return;

    for (i = 0; i < PRODUCT_COUNT && products[i].id != id; i++);
    if (i == PRODUCT_COUNT) {
        printf("Invalid product ID.\n");
        return;
    }

    printf("Enter quantity: ");
    if (scanf("%d", &qty) != 1 || qty <= 0) {
        printf("Quantity must be greater than zero.\n");
        return;
    }

    item = find_item(*head, id);
    if (item != NULL) {
        item->quantity += qty;
    } else {
        node = (CartNode *)malloc(sizeof(CartNode));
        if (node == NULL) {
            printf("Memory allocation failed.\n");
            return;
        }
        node->product_id = products[i].id;
        strcpy(node->name, products[i].name);
        node->price = products[i].price;
        node->quantity = qty;
        node->next = *head;
        *head = node;
    }
    printf("%s added to cart.\n", products[i].name);
}

void view_cart(CartNode *head) {
    float total = 0.0f;
    if (head == NULL) {
        printf("\nYour cart is empty.\n");
        return;
    }

    printf("\n--- YOUR CART ---\n");
    printf("%-20s %-8s %-8s %-10s\n", "Product", "Qty", "Price", "Amount");
    while (head != NULL) {
        float amount = head->price * head->quantity;
        printf("%-20s %-8d %-8.2f %-10.2f\n",
               head->name, head->quantity, head->price, amount);
        total += amount;
        head = head->next;
    }
    printf("Total: Rs. %.2f\n", total);
}

void remove_from_cart(CartNode **head) {
    int id;
    CartNode *current = *head, *previous = NULL;
    printf("Enter product ID to remove: ");
    if (scanf("%d", &id) != 1) return;

    while (current != NULL && current->product_id != id) {
        previous = current;
        current = current->next;
    }
    if (current == NULL) {
        printf("Product not found in cart.\n");
        return;
    }
    if (previous == NULL) *head = current->next;
    else previous->next = current->next;

    printf("%s removed from cart.\n", current->name);
    free(current);
}

void checkout(CartNode **head) {
    if (*head == NULL) {
        printf("Cart is empty. Add products before checkout.\n");
        return;
    }
    view_cart(*head);
    printf("Thank you for shopping!\n");
    while (*head != NULL) {
        CartNode *temp = *head;
        *head = (*head)->next;
        free(temp);
    }
}

void free_cart(CartNode *head) {
    while (head != NULL) {
        CartNode *temp = head;
        head = head->next;
        free(temp);
    }
}

int main(void) {
    CartNode *cart = NULL;
    int choice;

    do {
        printf("\n===== ONLINE SHOPPING CART =====\n");
        printf("1. View products\n");
        printf("2. Add to cart\n");
        printf("3. View cart\n");
        printf("4. Remove from cart\n");
        printf("5. Checkout\n");
        printf("6. Exit\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Exiting.\n");
            break;
        }

        switch (choice) {
            case 1: show_products(); break;
            case 2: add_to_cart(&cart); break;
            case 3: view_cart(cart); break;
            case 4: remove_from_cart(&cart); break;
            case 5: checkout(&cart); break;
            case 6: printf("Exiting program.\n"); break;
            default: printf("Invalid choice. Try again.\n");
        }
    } while (choice != 6);

    free_cart(cart);
    return 0;
}
