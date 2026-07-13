#include<stdio.h>
#include<string.h>
#include<stdlib.h>

typedef struct Item{
    char name[50];
    int weight;
    struct Item *next;

}Item;
void add_item(Item **head, char *name, int weight){
    Item *new_item =malloc(sizeof(Item));
    strcpy(new_item->name, name);
    new_item->weight = weight;
    new_item->next = NULL;

    *head = new_item;
}
void print_inventory(Item *head){
    Item *current= head;
    while(current != NULL){
        printf("Item: %s | Weight: %d\n", current->name, current->weight);
        current = current->next;
    }
}
// drop item from inventory
void drop_item(Item **head, char *name){
    Item *current = *head;
    Item *prev = NULL;
    while (current != NULL) {
        if (strcmp(current->name, name) == 0) {
            // Case 1: removing head
            if (prev == NULL) {
                *head = current->next;
            }
            // Case 2: removing middle/end
            else {
                prev->next = current->next;
            }
            free(current);
            printf("%s dropped.\n", name);
            return;
        }
        prev = current;
        current = current->next;
    }
    // Case 3: item not found
    printf("%s not found in inventory.\n", name);
}
int main(){
    Item *inventory = NULL;
    add_item(&inventory, "Sword", 5);
    add_item(&inventory, "Shield", 10);
    add_item(&inventory, "Potion", 1);

    print_inventory(inventory);
    drop_item(&inventory, "Sword");
    print_inventory(inventory);
    Item *current = inventory;
    while(current != NULL){
        Item *temp = current;
        current = current->next;
        free(temp);
    }
    return 0;
}