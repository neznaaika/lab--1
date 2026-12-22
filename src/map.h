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
#define CHAR_HEAL '+'

#define MONSTER_CHANCE 5
#define HEAL_CHANCE 3
#define STUN_CHANCE 20
#define BLEED_CHANCE 20
#define BLEED_PERCENT 20
#define BLEED_TURNS 3
#define MONSTER_GOLD_PER_FLOOR 10
#define TROPHY_CHANCE 20
#define MONSTER_TROPHY_ID 1

#define LOGS_DIR "logs"
#define LOG_PATH_LEN 256
#define LOG_NAME_LEN 64

void applyBleeding(struct StatusEffects* effects, int damage);
void tickBleeding(struct StatusEffects* effects, int* hp);
struct Entity* findEntity(struct Map* map, int x, int y);

struct Map
{
    char** cells;
    int height;
    int width;
    int floor;
    struct Entity* entities;// массив сущностей
    int entity_count;// их колво
    char last_event[256];
};

int calculateDamage(int attack, int defense);
void fightMonster(struct Map* map, struct Player* player,
                  struct Entity* monster);

struct Map* createMap(int height, int width, int floor);

void hitResource(struct Map* map, struct Player* player,
                 struct Entity* entity,
                 char names[][MAX_NAME_LEN]);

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

void doAdventure(struct Player* player, int* day, int* hour,
                 char names[][MAX_NAME_LEN]);
int emergencyEvacuation(struct Player* player, int* day, int* hour);
void processBleeding(struct Map* map, struct Player* player);
void pickUpHeal(struct Map* map, struct Player* player,
                struct Entity* entity);
#endif