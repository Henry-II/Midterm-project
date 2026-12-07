#include "inventory.h"
#include <stdio.h>
#include <stdlib.h>
#include "memory_tracker.h"

Node *head = NULL;
int max_item = 0;

void createHead(){
    head = malloc(sizeof(Node));
    head->item = 'H';
    head->next = NULL;
}

void addItem(Node *head, char item){
    max_item++;
    if(max_item > 5){
        // delete first node
        Node *current = head;

        current->next = current->next->next;
        free(current->next);
        max_item--;
        
    }

    Node *current = head;
    while(current->next != NULL){
        current = current->next;
    }
    current->next = malloc(sizeof(Node));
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