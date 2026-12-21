#include "utils.h"
#ifndef ENTITY_H
#define ENTITY_H

#define TREE_HP 10
#define ROCK_HP 15

#define TREE_ITEM_ID 1
#define ROCK_ITEM_ID 2

#define MONSTER_HP 10
#define MONSTER_ATTACK 3
#define MONSTER_DEFENSE 1
#define HEAL_HP 1
#define HEAL_AMOUNT 20
#define FLOOR_GROWTH 1

enum EntityType
{
    ENT_TREE,
    ENT_ROCK,
    ENT_HEAL,
    ENT_MONSTER
};

struct Entity
{
    enum EntityType type;
    char symbol;
    int x;
    int y;
    int hp;
    int max_hp;
    int attack;
    int defense;
    int drop_item_id;
    int is_alive;
    struct StatusEffects effects;
};


struct Map;

int generateEntities(struct Map* map);
void freeEntities(struct Map* map);

#endif