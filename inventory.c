#include "inventory.h"
#include "memory_tracker.h"
#include "engine.h"
#include "map.h"
#include <stdio.h>
#include <stdlib.h>

Node *head = NULL;
Node *current;
int max_item = 0;
int BOOL = 0;

void createHead(void){
    head = MALLOC3(sizeof(Node));
    head->item = 'H';
    head->next = NULL;
}

void freeHead(void){
    Node *current = head;
    while(current != NULL){
        Node *temp = current;
        current = current->next;
        FREE3(temp);
    }
    /* BUG FIX: Reset the inventory globals after releasing the linked list so
       a later initialization cannot retain a stale item count or head pointer. */
    head = NULL;
    max_item = 0;
}

void addItem(Node *head, char item){
    BOOL = 0;
    max_item++;
    if (max_item > 5) {
        Node *oldest = head->next;
        /* Existing map-squeezing behavior: put the oldest item on the tile
           being picked up, then remove its old linked-list node. */
        grid[projected_y][projected_x] = oldest->item;
        BOOL = 1;
        printf("Inventory full! Dropped oldest item: %c\n", oldest->item);
        head->next = oldest->next;
        FREE3(oldest);
        max_item--;
    }

    current = head;
    while(current->next != NULL){
        current = current->next;
    }
    current->next = MALLOC3(sizeof(Node));
    current->next->item = item;
    current->next->next = NULL;
}

void printInventory(Node *head){
    int number;
    number = 1;
    current = head;
    
    printf("[INVENTORY] (Capacity: %d/5)\n", max_item);
    while(current != NULL){
        if (current->item != 'H') {
            printf("%d. %c\n", number, current->item);
            number++;
        }
        current = current->next;
    }
    printf("\n");
}

void pickupItem(Node *head, char item){
    addItem(head, item);
    printf("Picked up item: %c\n", item);
}

void defaultInventory(Node *head){
    addItem(head, 'S');
    addItem(head, 'A');
}

/* COMBAT INTEGRATION: Search only real item nodes; the 'H' sentinel is not an
   item and must not be offered as something the player can consume. */
int inventory_has_item(Node *list, char item){
    Node *node;

    if(list == NULL){
        return 0;
    }

    node = list->next;
    while(node != NULL){
        if(node->item == item){
            return 1;
        }
        node = node->next;
    }

    return 0;
}

/* COMBAT INTEGRATION: Remove and free the first matching item after its effect
   succeeds. Updating max_item keeps the displayed 5-item capacity accurate. */
int inventory_remove_item(Node *list, char item){
    Node *previous;
    Node *node;

    if(list == NULL){
        return 0;
    }

    previous = list;
    node = list->next;

    while(node != NULL){
        if(node->item == item){
            previous->next = node->next;
            FREE3(node);
            if(max_item > 0){
                max_item--;
            }
            return 1;
        }
        previous = node;
        node = node->next;
    }

    return 0;
}
