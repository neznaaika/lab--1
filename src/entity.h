#ifndef ENTITY_H
#define ENTITY_H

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
};

#endif