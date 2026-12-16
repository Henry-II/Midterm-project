#ifndef INVENTORY_H
#define INVENTORY_H


typedef struct node{
    char item;
    struct node *next;
} Node;

extern Node *head;
extern int BOOL;

void addItem(Node *head, char item);
void createHead();
void printList(Node *head);
void freeHead();
void printInventory(Node *head);
void pickupItem(Node *head, char item);
void defaultInventory(Node *head);

#endif