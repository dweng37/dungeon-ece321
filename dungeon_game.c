#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Enumerations
typedef enum { EMPTY, MONSTER, TREASURE } RoomType;

// Structures
typedef struct Room {
    RoomType type;
    int value;
    struct Room *next;
    int level;
} Room;

typedef struct {
    char* name;
    int strength;
    int health;
    int coins;
} Player;

// Function Prototypes
Room* createRoom(int index);
Room* createDungeon(int numRooms);
void deleteDungeon(Room *dungeon);
void displayRoom(const Room* room);
void playerAction(Player* player, Room* room);
void handleMonster(Player* player, Room* room);
void fightMonster(Player* player, int monsterStrength);
void gameLoop(Player* player, Room *dungeonHead);
void playGame(int numRooms);

// Main Function
int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <number_of_rooms>\n", argv[0]);
        return 1;
    }

    int numRooms = atoi(argv[1]);
    if (numRooms <= 0) {
        printf("Number of rooms should be a positive integer.\n");
        return 1;
    }

    playGame(numRooms);

    return 0;
}

// Function Implementations
Room* createRoom(int index) {
    Room *room = malloc(sizeof(Room));
    if (room == NULL) {
        printf("Out of memory\n");
        return NULL;
    }
    // Room depth
    int level = index + 1; 

    room->type = rand() % 3; // Randomly assign room type
    // Randomly assign room value based on room type 
    // (10-60 for coins treasure, 10-50 strength for monster)

    room->level = level;
    if (room->type == MONSTER) {
        // Linear progression so Room N's weakest monster (5+4N) is stronger than
        // Room N-1's strongest (5+4(N-1)+3), difficult steadily rises
        room->value = 5 + 4 * level + rand() % 4;
    }
    else {
        room->value = 10 * level + rand() % 10;
    }
    room->next = NULL;
    return room;
}

Room* createDungeon(int numRooms) {
    Room *head = NULL, *current = NULL;
    for(int i = 0; i < numRooms; ++i) {
        if (i == 0) {
            head = current = createRoom(i);
        } else {
            current->next = createRoom(i);
            current = current->next;
        }
    }
    return head;
}

void deleteDungeon(Room *dungeon) {
    while (dungeon != NULL) {
        Room *temp = dungeon;
        dungeon = dungeon->next;
        free(temp);
    }
}

void displayRoom(const Room* room) {
    const char* roomType = room->type == EMPTY ? "an empty room"
                             : room->type == MONSTER ? "a room with a monster"
                             : "a room with treasure";
    printf("You enter %s.\n", roomType);
}

void playerAction(Player* player, Room* room) {
    switch (room->type) {
        case MONSTER:
            handleMonster(player, room);
            break;
        case TREASURE:
            player->coins += room->value;
            printf("You found a treasure worth %d coins! (Total coins: %d)\n", room->value, player->coins);
            break;
        case EMPTY:
            printf("There's nothing here...\n");
            break;
    }
}

// Lets player choose to fight or flee from monster
void handleMonster(Player* player, Room* room) {
    // Fleeing costs (room level * 10) coins 
    int fee = room->level * 10;
    printf("A monster appears! It has a strength of %d!\n", room->value);
    printf("You have %d coins, %d health, %d strength\n",
            player->coins, player->health, player->strength);

    // Case 1: cannot afford to flee        
    if (player->coins < fee) {
        printf("You cannot afford the %d coin fee to flee. You must fight.\n", fee);
        fightMonster(player, room->value);
        return;
    }
    
    // Case 2: can afford it, keep asking until valid answer is reached
    while (1) {
        printf("Fight or flee? Fleeing costs %d coins. (f = fight, r = flee): ", fee);
        int c = getchar();
        if (c == EOF) {
            fightMonster(player, room->value);
            return;
        }

        int ch = c;
        while (ch != '\n' && ch != EOF) {
            ch = getchar();
        }
        
        if (c == 'f' || c == 'F') {
            fightMonster(player, room->value);
            return;
        }
            
        if (c == 'r' || c == 'R') {
            player->coins -= fee;
            printf("You paid %d coins and fled from the monster. Coins left: %d\n", fee, player->coins);
            return;
        }
        
        // Any other case prints error, loop goes around again
        printf("Invalid choice. Please enter 'f' or 'r'.\n");
    }
}

void fightMonster(Player* player, int monsterStrength) {
    // Simple fight mechanism: if player's strength is higher, they win.
    if (player->strength >= monsterStrength) {
        printf("You defeated the monster!\n");
    } else {
        printf("The monster overpowers you.\n");
        player->health -= monsterStrength;
        if (player->health <= 0) {
            printf("You have died...\n");
            return;
        } else {
            printf("You survived the encounter, but you are wounded.\n");
        }
    }
}

void gameLoop(Player* player, Room *dungeonHead) {
    Room *currentRoom = dungeonHead;
    int roomIndex = 0;
    while (currentRoom != NULL && player->health > 0) {
        printf("You are in room %d.\n", roomIndex + 1);
        displayRoom(currentRoom);
        playerAction(player, currentRoom);
        if (player->health <= 0) {
            printf("%s has fallen in battle...\n", player->name);
            break;
        }
        currentRoom = currentRoom->next;
        roomIndex++;
    }
    if (player->health > 0) {
        printf("Congratulations, %s! You've cleared the dungeon with %d coins!\n", player->name, player->coins);
    }
}

void playGame(int numRooms) {
    srand((unsigned int)time(NULL)); // Seed the random number generator

    Room *dungeonHead = createDungeon(numRooms); // Create the dungeon

    Player player = {"Adventurer", 20, 100, 0}; // Create a player with 20 strength and 100 health

    gameLoop(&player, dungeonHead); // Start the game loop

    deleteDungeon(dungeonHead); // Cleanup
}
