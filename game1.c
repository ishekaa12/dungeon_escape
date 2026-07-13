#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAP_ROWS 3
#define MAP_COLS 1

/* -------- Item Struct -------- */
typedef struct Item {
    char name[50];
    int weight;
    struct Item *next;
} Item;

/* -------- Room Struct -------- */
typedef struct Room {
    char name[50];
    char description[200];
    int is_visited;
    int map_row;       // position in ASCII map grid
    int map_col;

    struct Room *north;
    struct Room *south;
    struct Room *east;
    struct Room *west;

    Item *items;
} Room;

/* -------- Player Struct -------- */
typedef struct {
    Room *current_room;
    Item *inventory;
    int health;
} Player;

/* -------- All rooms array for map -------- */
Room *all_rooms[MAP_ROWS][MAP_COLS];


/* ================================================================
   INVENTORY FUNCTIONS
   ================================================================ */

void add_item(Item **head, char *name, int weight) {
    Item *new_item = malloc(sizeof(Item));
    strcpy(new_item->name, name);
    new_item->weight = weight;
    new_item->next = *head;
    *head = new_item;
}

void print_inventory(Item *head) {
    if (head == NULL) {
        printf("  (empty)\n");
        return;
    }
    Item *current = head;
    while (current) {
        printf("  - %s (weight: %d)\n", current->name, current->weight);
        current = current->next;
    }
}

/* Move item between two lists WITHOUT freeing */
void move_item(Item **from, Item **to, char *name) {
    Item *current = *from;
    Item *prev = NULL;

    while (current) {
        if (strcmp(current->name, name) == 0) {
            if (prev == NULL)
                *from = current->next;
            else
                prev->next = current->next;

            current->next = *to;
            *to = current;
            return;
        }
        prev = current;
        current = current->next;
    }
    printf("  '%s' not found.\n", name);
}

/* Check if item exists in a list */
int has_item(Item *head, char *name) {
    while (head) {
        if (strcmp(head->name, name) == 0) return 1;
        head = head->next;
    }
    return 0;
}

/* Free entire item list */
void free_items(Item *head) {
    while (head) {
        Item *temp = head;
        head = head->next;
        free(temp);
    }
}


/* ================================================================
   ROOM FUNCTIONS
   ================================================================ */

void look(Room *room) {
    printf("\n");
    printf("=== %s ===\n", room->name);

    if (!room->is_visited) {
        printf("%s\n", room->description);
        room->is_visited = 1;
    } else {
        printf("(You've been here before.)\n");
    }

    if (room->items) {
        printf("You see on the floor:\n");
        Item *i = room->items;
        while (i) {
            printf("  - %s\n", i->name);
            i = i->next;
        }
    } else {
        printf("The floor is bare.\n");
    }

    /* Show available exits */
    printf("Exits: ");
    int any = 0;
    if (room->north) { printf("[north] "); any = 1; }
    if (room->south) { printf("[south] "); any = 1; }
    if (room->east)  { printf("[east] ");  any = 1; }
    if (room->west)  { printf("[west] ");  any = 1; }
    if (!any) printf("none");
    printf("\n");
}


/* ================================================================
   ASCII MAP
   ================================================================ */

void print_map(Player *player) {
    printf("\n--- DUNGEON MAP ---\n");

    for (int r = 0; r < MAP_ROWS; r++) {
        /* Room row */
        for (int c = 0; c < MAP_COLS; c++) {
            Room *room = all_rooms[r][c];
            if (room == NULL) {
                printf("      ");
                continue;
            }

            int is_here = (room == player->current_room);
            int visited = room->is_visited;

            if (is_here)
                printf("[YOU] ");
            else if (visited)
                printf("[ X ] ");
            else
                printf("[ ? ] ");
        }
        printf("\n");

        /* Room name row */
        for (int c = 0; c < MAP_COLS; c++) {
            Room *room = all_rooms[r][c];
            if (room == NULL) { printf("      "); continue; }
            /* Print truncated room name (max 6 chars) */
            printf("%-6.6s", room->name);
        }
        printf("\n");

        /* Vertical connector row (north-south passage) */
        if (r < MAP_ROWS - 1) {
            for (int c = 0; c < MAP_COLS; c++) {
                Room *room = all_rooms[r][c];
                if (room && room->south != NULL)
                    printf("  |   ");
                else
                    printf("      ");
            }
            printf("\n");
        }
    }
    printf("-------------------\n");
    printf("  [YOU]=you are here  [X]=visited  [?]=unknown\n\n");
}


/* ================================================================
   HELP
   ================================================================ */

void print_help(void) {
    printf("\n--- COMMANDS ---\n");
    printf("  look              - describe current room\n");
    printf("  go <direction>    - move (north / south / east / west)\n");
    printf("  take <item>       - pick up an item\n");
    printf("  drop <item>       - drop an item\n");
    printf("  inventory         - show carried items\n");
    printf("  map               - show dungeon map\n");
    printf("  help              - show this list\n");
    printf("  quit              - exit game\n");
    printf("----------------\n\n");
}


/* ================================================================
   MAIN
   ================================================================ */

int main(void) {

    /* --- Create rooms --- */
    Room *entrance = malloc(sizeof(Room));
    Room *corridor  = malloc(sizeof(Room));
    Room *chamber   = malloc(sizeof(Room));

    /* Initialize all fields */
    entrance->north = entrance->south = entrance->east = entrance->west = NULL;
    corridor->north  = corridor->south  = corridor->east  = corridor->west  = NULL;
    chamber->north  = chamber->south  = chamber->east  = chamber->west  = NULL;

    entrance->items = corridor->items = chamber->items = NULL;
    entrance->is_visited = corridor->is_visited = chamber->is_visited = 0;

    /* Names and descriptions */
    strcpy(entrance->name,      "Dungeon Entrance");
    strcpy(entrance->description,
           "A cold stone doorway leading underground. "
           "Moss clings to the walls. The air smells of damp earth.");

    strcpy(corridor->name,      "Dark Corridor");
    strcpy(corridor->description,
           "A narrow hallway lined with flickering torches. "
           "Shadows dance on the walls.");

    strcpy(chamber->name,       "Ancient Chamber");
    strcpy(chamber->description,
           "A vast chamber. In the centre sits a stone altar. "
           "On it rests a glowing AMULET. This is what you came for.");

    /* Map grid positions (row 0 = top) */
    chamber->map_row  = 0; chamber->map_col  = 0;
    corridor->map_row = 1; corridor->map_col = 0;
    entrance->map_row = 2; entrance->map_col = 0;

    all_rooms[0][0] = chamber;
    all_rooms[1][0] = corridor;
    all_rooms[2][0] = entrance;

    /* Connect rooms */
    entrance->north = corridor;
    corridor->south = entrance;
    corridor->north = chamber;
    chamber->south  = corridor;

    /* Place items */
    add_item(&entrance->items, "Torch",  1);
    add_item(&entrance->items, "Sword",  10);
    add_item(&corridor->items, "Key",    1);
    add_item(&chamber->items,  "Amulet", 0);   /* win item */

    /* --- Player --- */
    Player player;
    player.current_room = entrance;
    player.inventory    = NULL;
    player.health       = 100;

    /* --- Intro --- */
    printf("╔══════════════════════════════╗\n");
    printf("║   DUNGEON OF THE LOST KING   ║\n");
    printf("╚══════════════════════════════╝\n");
    printf("Your quest: find the Ancient Amulet.\n");
    printf("Type 'help' for commands.\n");

    look(player.current_room);

    char command[100];
    int running = 1;

    /* ---- GAME LOOP ---- */
    while (running) {

        printf("> ");
        if (!fgets(command, sizeof(command), stdin)) break;
        command[strcspn(command, "\n")] = 0;

        /* -- quit -- */
        if (strcmp(command, "quit") == 0) {
            printf("You flee the dungeon. Farewell.\n");
            running = 0;
        }

        /* -- help -- */
        else if (strcmp(command, "help") == 0) {
            print_help();
        }

        /* -- look -- */
        else if (strcmp(command, "look") == 0) {
            look(player.current_room);
        }

        /* -- inventory -- */
        else if (strcmp(command, "inventory") == 0) {
            printf("You are carrying:\n");
            print_inventory(player.inventory);
        }

        /* -- map -- */
        else if (strcmp(command, "map") == 0) {
            print_map(&player);
        }

        /* -- movement -- */
        else if (strncmp(command, "go ", 3) == 0) {
            char dir[20];
            sscanf(command + 3, "%s", dir);

            Room *next = NULL;
            if      (strcmp(dir, "north") == 0) next = player.current_room->north;
            else if (strcmp(dir, "south") == 0) next = player.current_room->south;
            else if (strcmp(dir, "east")  == 0) next = player.current_room->east;
            else if (strcmp(dir, "west")  == 0) next = player.current_room->west;
            else { printf("Unknown direction '%s'.\n", dir); continue; }

            if (next) {
                player.current_room = next;
                look(player.current_room);
            } else {
                printf("No exit to the %s.\n", dir);
            }
        }

        /* -- take -- */
        else if (strncmp(command, "take ", 5) == 0) {
            char item_name[50];
            sscanf(command + 5, "%49s", item_name);
            move_item(&player.current_room->items, &player.inventory, item_name);

            /* Check WIN condition */
            if (has_item(player.inventory, "Amulet")) {
                printf("\n");
                printf("★★★★★★★★★★★★★★★★★★★★★★★★★★★★\n");
                printf("  The Amulet pulses with ancient power.\n");
                printf("  YOU HAVE WON THE DUNGEON!\n");
                printf("★★★★★★★★★★★★★★★★★★★★★★★★★★★★\n\n");
                running = 0;
            } else if (has_item(player.inventory, item_name)) {
                printf("  Picked up %s.\n", item_name);
            }
        }

        /* -- drop -- */
        else if (strncmp(command, "drop ", 5) == 0) {
            char item_name[50];
            sscanf(command + 5, "%49s", item_name);
            move_item(&player.inventory, &player.current_room->items, item_name);
            if (!has_item(player.inventory, item_name))
                printf("  Dropped %s.\n", item_name);
        }

        else {
            printf("Unknown command. Type 'help' for a list.\n");
        }
    }

    /* --- Cleanup --- */
    free_items(player.inventory);
    free_items(entrance->items);
    free_items(corridor->items);
    free_items(chamber->items);
    free(entrance);
    free(corridor);
    free(chamber);

    return 0;
}