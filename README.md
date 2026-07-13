#  Dungeon of the Lost King

A classic text-based adventure game written in **C**. Navigate a mysterious dungeon, manage your inventory, and recover the legendary Ancient Amulet.


##  Description

You stand at the entrance of a forgotten dungeon. Your mission is to find the **Ancient Amulet** hidden deep within the chambers. 

Explore dark corridors, collect useful items, and keep track of your surroundings using the built-in ASCII map. The game features a dynamic world where rooms are connected via pointers, and your inventory is managed using custom linked lists.

##  Features

- **Room Navigation**: Move freely using `north`, `south`, `east`, and `west` commands.
- **Inventory System**: Pick up and drop items using a fully implemented **singly linked list**.
- **Interactive Map**: Toggle an ASCII map that shows:
  - `[YOU]` = Your current location
  - `[X]` = Rooms you have visited
  - `[?]` = Unexplored areas
- **Item Management**: Every room can hold unique items (Torch, Sword, Key, Amulet).
- **Win Condition**: Claim the Amulet and win the game instantly!
- **Memory Safety**: All allocated memory (items and rooms) is properly freed upon exit.

##  How to Compile & Run

### Prerequisites
- A C compiler (GCC recommended)
- Make (optional)

### Compilation
Open your terminal and navigate to the project directory. Compile the program using:

```bash
gcc -o dungeon dungeon.c
```
### Execution
- Run the compiled executable:

```bash
./dungeon
```
### Dungeon Layout 
```text

[Ancient Chamber]   <- (Contains the Amulet)
        |
[ Dark Corridor ]   <- (Contains a Key)
        |
[Dungeon Entrance]  <- (Contains a Torch and a Sword)
```
### Code Structure
The project is built using core C concepts:

-Structs: Room (with pointers to other rooms), Item (linked list nodes), and Player.

-Dynamic Memory: malloc and free are used for all game objects.

-Linked Lists: The inventory system (Item *next) handles adding, moving, and searching for items in O(n) time.

-2D Rendering: The print_map function translates room coordinates into a visual ASCII grid.

### Happy Dungeoneering! 