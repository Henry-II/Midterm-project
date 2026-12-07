#include "inventory.h"
#include "memory_tracker.h"
#include "engine.h"
#include "map.h"
#include <stdio.h>
#include <stdlib.h>

Node *head = NULL;
int max_item = 0;

void createHead(){
    head = MALLOC3(sizeof(Node));
    head->item = 'H';
    head->next = NULL;
}
void freeHead(){
    Node *current = head;
    while(current != NULL){
        Node *temp = current;
        current = current->next;
        FREE3(temp);
    }
}
void addItem(Node *head, char item){
    max_item++;
    if (max_item > 5) {
        Node *oldest = head->next;
        grid[projected_y][projected_x] = oldest->item; /* Place the oldest item back on the map */
        printf("Inventory full! Dropped oldest item: %c\n", oldest->item);
        head->next = oldest->next;
        FREE3(oldest);
        max_item--;
    }

    Node *current = head;
    while(current->next != NULL){
        current = current->next;
    }
    current->next = MALLOC3(sizeof(Node));
    current->next->item = item;
    current->next->next = NULL;
}

void printList(Node *head){

    Node *current = head;
    while(current != NULL){
        printf("%c - %p -> ", current->item, current->next);
        current = current->next;
    }
    printf("\n");
}

void printInventory(Node *head){
    Node *current = head;
    printf("Inventory: ");
    while(current != NULL){
        if (current->item != 'H') {
            printf("%c ", current->item);
        }
        current = current->next;
    }
    printf("\n");
}
void pickupItem(Node *head, char item){
    addItem(head, item);
    printf("Picked up item: %c\n", item);
}