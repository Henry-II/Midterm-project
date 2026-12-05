#ifndef INVENTORY_H
#define INVENTORY_H


typedef struct node{
    char item;
    struct node *next;
} Node;

extern Node *head;


void addItem(Node *head, char item);
void createHead();
void printList(Node *head);

#endif