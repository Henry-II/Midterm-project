#ifndef INVENTORY_H
#define INVENTORY_H

/* Linked-list node used by the inventory module. */
typedef struct node{
    char item;
    struct node *next;
} Node;

extern Node *head;
extern int BOOL;

void addItem(Node *head, char item);
void createHead(void);
void printList(Node *head);
void freeHead(void);
void printInventory(Node *head);
void pickupItem(Node *head, char item);
void defaultInventory(Node *head);

/* COMBAT INTEGRATION: These helpers let main.c check for and consume a potion
   without directly changing linked-list pointers or the inventory count. */
int inventory_has_item(Node *list, char item);
int inventory_remove_item(Node *list, char item);

#endif
