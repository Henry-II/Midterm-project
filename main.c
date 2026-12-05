#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 8
#define MAX_LENGTH 100

typedef struct {
    int id;
    char name[MAX_LENGTH];
    int quantity;
    float price;
} Item;

Item inventory[MAX_ITEMS];

int itemCount = 0;

void displayMenu() {
    printf("Inventory Management System\n");
    printf("1. Add Item\n");
    printf("2. View Inventory\n");
    printf("3. Update Item\n");
    printf("4. Delete Item\n");
    printf("5. Exit\n");
    printf("Enter your choice: ");
}

void addItem() {
    if (itemCount >= MAX_ITEMS) {
        printf("Inventory is full. Cannot add more items.\n");
        return;
    }

    Item newItem;
    newItem.id = itemCount + 1;

    printf("Enter item name: ");
    scanf("%s", newItem.name);
    printf("Enter item quantity: ");
    scanf("%d", &newItem.quantity);
    printf("Enter item price: ");
    scanf("%f", &newItem.price);

    inventory[itemCount] = newItem;
    itemCount++;
    printf("Item added successfully!\n");
}

void viewInventory() {
    if (itemCount == 0) {
        printf("Inventory is empty.\n");
        return;
    }

    printf("ID\tName\tQuantity\tPrice\n");
    for (int i = 0; i < itemCount; i++) {
        printf("%d\t%s\t%d\t%.2f\n", inventory[i].id, inventory[i].name, inventory[i].quantity, inventory[i].price);
    }
}

void updateItem() {
    int id;
    printf("Enter item ID to update: ");
    scanf("%d", &id);

    for (int i = 0; i < itemCount; i++) {
        if (inventory[i].id == id) {
            printf("Enter new item name: ");
            scanf("%s", inventory[i].name);
            printf("Enter new item quantity: ");
            scanf("%d", &inventory[i].quantity);
            printf("Enter new item price: ");
            scanf("%f", &inventory[i].price);
            printf("Item updated successfully!\n");
            return;
        }
    }
    printf("Item with ID %d not found.\n", id);
}

void deleteItem() {
    int id;
    printf("Enter item ID to delete: ");
    scanf("%d", &id);

    for (int i = 0; i < itemCount; i++) {
        if (inventory[i].id == id) {
            for (int j = i; j < itemCount - 1; j++) {
                inventory[j] = inventory[j + 1];
            }
            itemCount--;
            printf("Item deleted successfully!\n");
            return;
        }
    }
    printf("Item with ID %d not found.\n", id);
}

void exitProgram() {
    printf("Exiting the program. Goodbye!\n");
    exit(0);
}
