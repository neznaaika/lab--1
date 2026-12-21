#include "entity.h"
#include "map.h"
#include <stdlib.h>

int generateEntities(struct Map* map)
{
    int count = 0;

    // Подсчитываем количество деревьев и камней
    for (int y = 0; y < map->height; y++)
    {
        for (int x = 0; x < map->width; x++)
        {
            if (map->cells[y][x] == CHAR_TREE ||
                map->cells[y][x] == CHAR_ROCK || 
                map->cells[y][x] == CHAR_MONSTER ||
                map->cells[y][x] == CHAR_HEAL)
            {
                count++;
            }
        }
    }

    if (count == 0)
    {
        return 1;
    }

    map->entities = malloc(count * sizeof(struct Entity));

    if (map->entities == NULL)
    {
        return 0;
    }

    map->entity_count = count;

    int i = 0;

    // Заполняем массив сущностей
    for (int y = 0; y < map->height; y++)
    {
        for (int x = 0; x < map->width; x++)
        {
            char cell = map->cells[y][x];
            int multiplier = 1 + (map->floor - 1) * FLOOR_GROWTH;

            if (cell != CHAR_TREE &&
                cell != CHAR_ROCK &&
                cell != CHAR_MONSTER &&
                cell != CHAR_HEAL)
            {
                continue;
            }

            map->entities[i].x = x;
            map->entities[i].y = y;
            map->entities[i].symbol = cell;
            map->entities[i].is_alive = 1;
            map->entities[i].attack = 0;
            map->entities[i].defense = 0;

            if (cell == CHAR_TREE)
            {
                map->entities[i].type = ENT_TREE;
                map->entities[i].hp = TREE_HP * multiplier;
                map->entities[i].drop_item_id = TREE_ITEM_ID;
            }
            else if (cell == CHAR_ROCK)
            {
                map->entities[i].type = ENT_ROCK;
                map->entities[i].hp = ROCK_HP * multiplier;
                map->entities[i].drop_item_id = ROCK_ITEM_ID;
            }
            else if (cell == CHAR_MONSTER)
            {
               map->entities[i].type = ENT_MONSTER;
               map->entities[i].hp = MONSTER_HP * multiplier;
               map->entities[i].attack = MONSTER_ATTACK * multiplier;
               map->entities[i].defense = MONSTER_DEFENSE * multiplier;
               map->entities[i].drop_item_id = EMPTY_SLOT;
            }
            else if (cell == CHAR_HEAL)
            {
                map->entities[i].type = ENT_HEAL;
                map->entities[i].hp = HEAL_HP;
                map->entities[i].drop_item_id = EMPTY_SLOT;
            }

            map->entities[i].max_hp = map->entities[i].hp;
            clearEffects(&map->entities[i].effects);
            i++;
        }
    }

    return 1;
}

void freeEntities(struct Map* map)
{
    if (map->entities != NULL)
    {
        printf("Память массива сущностей по адресу %p освобождена\n",
               (void*)map->entities);

        free(map->entities);

        map->entities = NULL;
        map->entity_count = 0;
    }
}