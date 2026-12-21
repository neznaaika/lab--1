#ifndef MAP_H
#define MAP_H

#include "player.h"
#include "entity.h"

#define MAP_MIN_SIZE 5
#define MAP_MAX_SIZE 30
#define OBSTACLE_MIN_PERCENT 15
#define OBSTACLE_MAX_PERCENT 30
#define PERCENT_TOTAL 100
#define COLLAPSE_PERIOD 5
#define DIR_INPUT_LEN 8

#define CHAR_WALL '#'
#define CHAR_FLOOR '.'
#define CHAR_TREE 'T'
#define CHAR_ROCK 'R'
#define CHAR_HERO '@'
#define CHAR_STAIRS_UP 'U'
#define CHAR_STAIRS_DOWN 'D'
#define CHAR_ABYSS ' '

#define STEP_COST 1

#define FLOOR_COST 5
#define FLOOR_COST_RELIC 1
#define FLOOR_HOURS 1
#define GREED_RING_STEP_COST 2

#define BASE_GOLD_MULTIPLIER 10
#define GREED_RING_GOLD_MULTIPLIER 2

#define TROLL_STONE_HP_RESTORE 1
#define CHAR_MONSTER 'M'
#define CHAR_HEAL 'H'

#define MONSTER_CHANCE 5
#define HEAL_CHANCE 3
#define STUN_CHANCE 20
#define BLEED_CHANCE 20
#define BLEED_PERCENT 20
#define BLEED_TURNS 3
void applyBleeding(struct StatusEffects* effects, int damage)
void tickBleeding(struct StatusEffects* effects, int* hp);;
struct Entity* findEntity(struct Map* map, int x, int y);

struct Map
{
    char** cells;
    int height;
    int width;
    int floor;
    struct Entity* entities;// массив сущностей
    int entity_count;// их колво
};

int calculateDamage(int attack, int defense);
void fightMonster(struct Map* map, struct Player* player,
                  struct Entity* monster);

struct Map* createMap(int height, int width, int floor);

void hitResource(struct Map* map, struct Player* player,
                 struct Entity* entity);

void freeMap(struct Map* map);

int randomInRange(int min, int max);

struct Map* generateFloor(struct Player* player, int floor);

void printMap(struct Map* map, struct Player* player, int moves);

int isWalkable(char cell);
int canMoveTo(struct Map* map, int x, int y);
int heroIsTrapped(struct Map* map, struct Player* player);

char readDirection();
void directionToShift(char dir, int* dx, int* dy);

int getRing(int x, int y, int height, int width);
int collapseRing(struct Map* map, int ring);
int hasStairsUp(struct Map* map);
int handleCollapse(struct Map* map, struct Player* player, int ring);

void doAdventure(struct Player* player,int* day, int* hour);
int emergencyEvacuation(struct Player* player, int hour);
#endif