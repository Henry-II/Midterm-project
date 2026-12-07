#include <stdio.h>
#include <stdlib.h>
#include "inventory.h"
#include "memory_tracker.h"


int main(){

    char item1 = 'S';
    char item2 = 'M';
    char item3 = 'B';
    char item4 = 'A';
    char item5 = 'S';
    char item6 = 'C';
    char item7 = 'D';

    createHead();
    
    addItem(head, item1);
    addItem(head, item2);
    addItem(head, item3);
    addItem(head, item4);
    addItem(head, item5);

    addItem(head, item6);
    addItem(head, item7);
    printList(head);

    return 0;
}