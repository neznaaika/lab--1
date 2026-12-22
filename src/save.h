#ifndef SAVE_H
#define SAVE_H

#include "player.h"

#define SAVE_FILE "save.txt"

int savePlayer(const char* filename, struct Player* player,
               int day, int hour);

struct Player* loadPlayer(const char* filename, int* day, int* hour);               

#endif