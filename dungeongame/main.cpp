#include <iostream>
#include <conio.h>
#include <string>
#include <math.h>
const int TILE_WALL      = 0;
const int TILE_FLOOR     = 1;
const int TILE_PLAYER    = 2;
const int TILE_DOOR_LVL  = 3;
const int TILE_DOOR_LVL2 = 4;
const int TILE_LEVER     = 5;
const int TILE_DOOR_TO_LVL3 = 6;

bool doorUnlocked = false;

int level[5][10] = {
    {0,0,0,0,0,0,0,0,0,0},
    {0,1,1,1,1,1,1,1,1,0},
    {0,1,1,0,5,1,1,1,1,3},
    {0,1,1,1,2,1,1,1,1,0},
    {0,0,0,0,0,0,0,0,0,0}
};

int level2[5][10] = {
    {0,0,0,0,0,0,0,0,0,0},
    {0,1,1,1,2,1,1,1,1,0},
    {4,1,0,0,0,0,0,0,1,6},
    {0,1,1,1,1,1,1,1,1,0},
    {0,0,0,0,0,0,0,0,0,0}
};

int level3[5][10] = {
    {0,0,0,0,0,0,0,0,0,0},
    {0,1,1,1,1,1,1,1,1,0},
    {0,2,0,0,0,0,0,1,1,0},
    {0,1,1,1,1,1,1,1,1,0},
    {0,0,0,0,0,0,0,0,0,0}
};

int playerX = 4;
int playerY = 3;
bool inLevel1 = true;
bool inLevel2 = false;
bool inLevel3 = false;

void drawLevel(int lvl[5][10]) {
    for (int y = 0; y < 5; y++) {
        for (int x = 0; x < 10; x++) {
            if (lvl[y][x] == TILE_WALL)   std::cout << '#';
            else if (lvl[y][x] == TILE_FLOOR)  std::cout << ' ';
            else if (lvl[y][x] == TILE_PLAYER) std::cout << 'P';
            else if (lvl[y][x] == TILE_DOOR_LVL)   std::cout << '|';
            else if (lvl[y][x] == TILE_DOOR_LVL2)  std::cout << '|';
            else if (lvl[y][x] == TILE_DOOR_TO_LVL3) std::cout << '|';
            else if (lvl[y][x] == TILE_LEVER)  std::cout << 'L';
        }
        std::cout << "\n";
    }
}

void loadLevel1() {
    for (int y = 0; y < 5; y++)
        for (int x = 0; x < 10; x++)
            if (level[y][x] == TILE_PLAYER) level[y][x] = TILE_FLOOR;

    playerX = 4;
    playerY = 3;
    level[playerY][playerX] = TILE_PLAYER;

    inLevel1 = true;
    inLevel2 = false;
    inLevel3 = false;
}

void loadLevel2() {
    for (int y = 0; y < 5; y++)
        for (int x = 0; x < 10; x++)
            if (level2[y][x] == TILE_PLAYER) level2[y][x] = TILE_FLOOR;

    playerX = 4;
    playerY = 3;
    level2[playerY][playerX] = TILE_PLAYER;

    inLevel1 = false;
    inLevel2 = true;
    inLevel3 = false;
}

void loadLevel3() {
    for (int y = 0; y < 5; y++)
        for (int x = 0; x < 10; x++)
            if (level3[y][x] == TILE_PLAYER) level3[y][x] = TILE_FLOOR;

    playerX = 1;
    playerY = 2;
    level3[playerY][playerX] = TILE_PLAYER;

    inLevel1 = false;
    inLevel2 = false;
    inLevel3 = true;
}

void movePlayer(int dx, int dy) {
    int (*currentLevel)[10] =
        inLevel1 ? level :
        (inLevel2 ? level2 : level3);

    int newX = playerX + dx;
    int newY = playerY + dy;

    int tile = currentLevel[newY][newX];

    if (tile == TILE_WALL) return;
    if (tile == TILE_DOOR_LVL && inLevel1 && !doorUnlocked) return;

    if (tile == TILE_DOOR_LVL && inLevel1 && doorUnlocked) {
        loadLevel2();
        return;
    }
    if (tile == TILE_DOOR_TO_LVL3 && inLevel2) {
        loadLevel3();
        return;
    }
    if (tile == TILE_DOOR_LVL2 && inLevel2) {
        loadLevel1();
        return;
    }

    if (tile == TILE_LEVER) {
        doorUnlocked = true;
        std::cout << "You pulled the lever! The door is now unlocked.\n";
    }

    currentLevel[playerY][playerX] = TILE_FLOOR;
    playerX = newX;
    playerY = newY;
    currentLevel[playerY][playerX] = TILE_PLAYER;
}

int main() {
    while (true) {
        system("cls");
        if (inLevel1) drawLevel(level);
        else if (inLevel2) drawLevel(level2);
        else if (inLevel3) drawLevel(level3);

        char input = _getch();
        if (input == -32) input = _getch(); // handle arrow keys

        if (input == 'A') break;
        else if (input == 'z' || input == 'w' || input == 72) movePlayer(0, -1);
        else if (input == 's' || input == 80) movePlayer(0, 1);
        else if (input == 'q' || input == 'a' || input == 75) movePlayer(-1, 0);
        else if (input == 'd' || input == 77) movePlayer(1, 0);
    }
}
