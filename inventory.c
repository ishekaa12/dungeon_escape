#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Item struct
typedef struct Item {
    char name[50];
    int weight;
    struct Item *next;
} Item;


// function to add item to inventory (linked list)
void add_item(Item **head, char *name, int weight) {

    // allocate new item
    Item *new_item = malloc(sizeof(Item));

    // set values
    strcpy(new_item->name, name);
    new_item->weight = weight;

    // link new item to current head
    new_item->next = *head;

    // update head to new item
    *head = new_item;
}


// function to print inventory
void print_inventory(Item *head) {

    Item *current = head;

    while (current != NULL) {
        printf("Item: %s | Weight: %d\n", current->name, current->weight);
        current = current->next;
    }
}


int main() {

    Item *inventory = NULL;   // start with empty inventory

    // add items
    add_item(&inventory, "Sword", 10);
    add_item(&inventory, "Shield", 15);
    add_item(&inventory, "Potion", 2);

    // print inventory
    printf("Inventory:\n");
    print_inventory(inventory);

    // free memory
    Item *current = inventory;
    while (current != NULL) {
        Item *temp = current;
        current = current->next;
        free(temp);
    }

    return 0;
}