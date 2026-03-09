#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Room struct
typedef struct Room {
    char name[50];
    char description[200];
    int is_visited;

    struct Room *north;
    struct Room *south;
    struct Room *east;
    struct Room *west;

} Room;

int main() {

    // allocate two rooms
    Room *entrance = malloc(sizeof(Room));
    Room *corridor = malloc(sizeof(Room));

    // set room data
    strcpy(entrance->name, "Dungeon Entrance");
    strcpy(entrance->description, "A cold stone doorway leading into darkness.");
    entrance->is_visited = 0;

    strcpy(corridor->name, "Dark Corridor");
    strcpy(corridor->description, "A narrow hallway with flickering torches.");
    corridor->is_visited = 0;

    // set all directions to NULL first
    entrance->north = entrance->south = entrance->east = entrance->west = NULL;
    corridor->north = corridor->south = corridor->east = corridor->west = NULL;

    // connect rooms
    entrance->north = corridor;
    corridor->south = entrance;

    // print room names
    printf("Room 1: %s\n", entrance->name);
    printf("Room 2: %s\n", corridor->name);

    // prove connection works
    printf("North of entrance: %s\n", entrance->north->name);

    // free memory
    free(entrance);
    free(corridor);

    return 0;
}