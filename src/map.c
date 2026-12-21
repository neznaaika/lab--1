#include "map.h"
#include <stdlib.h> // malloc, free, rand
#include <ctype.h>  // toupper
#include <string.h> // strlen

void pickUpHeal(struct Map* map, struct Player* player,
                struct Entity* entity);

struct Entity* findEntity(struct Map* map, int x, int y)
{
    for (int i = 0; i < map->entity_count; i++)
    {
        if (map->entities[i].x == x &&
            map->entities[i].y == y &&
            map->entities[i].is_alive)
        {
            return &map->entities[i];
        }
    }

    return NULL;
}

// создаем структуру карты и двумерный массив
struct Map* createMap(int height, int width, int floor)
{
    struct Map* map = malloc(sizeof(struct Map));

    if (map == NULL)
    {
        return NULL;
    }

    map->height = height;
    map->width = width;
    map->floor = floor;

    map->entities = NULL;//lab 6
    map->entity_count = 0;// lab 6

    map->cells = malloc(height * sizeof(char*));

    if (map->cells == NULL)
    {
        printf("Память структуры по адресу %p освобождена\n", (void*)map);
        free(map);
        return NULL;
    }

    for (int y = 0; y < height; y++)
    {
        map->cells[y] = malloc(width * sizeof(char));

        if (map->cells[y] == NULL)
        {
            // освобождаем все, что успели выделить
            for (int i = 0; i < y; i++)
            {
                free(map->cells[i]);
            }

            free(map->cells);

            printf("Память структуры по адресу %p освобождена\n", (void*)map);
            free(map);
            return NULL;
        }
    }

    return map;
}

// освобождаем память карты
void freeMap(struct Map* map)
{
    if (map == NULL)
    {
        return;
    }

    freeEntities(map);

    for (int y = 0; y < map->height; y++)
    {
        free(map->cells[y]);
    }

    free(map->cells);

    printf("Память структуры по адресу %p освобождена\n", (void*)map);
    free(map);
}

// случайное число от min до max включительно
int randomInRange(int min, int max)
{
    return min + rand() % (max - min + 1);
}

// создаем и заполняем новый этаж
struct Map* generateFloor(struct Player* player, int floor)
{
    int height = randomInRange(MAP_MIN_SIZE, MAP_MAX_SIZE);
    int width = randomInRange(MAP_MIN_SIZE, MAP_MAX_SIZE);

    struct Map* map = createMap(height, width, floor);

    if (map == NULL)
    {
        return NULL;
    }

    // стены по краям, пол внутри
    for (int y = 0; y < map->height; y++)
    {
        for (int x = 0; x < map->width; x++)
        {
            if (y == 0 || y == map->height - 1 ||
                x == 0 || x == map->width - 1)
            {
                map->cells[y][x] = CHAR_WALL;
            }
            else
            {
                map->cells[y][x] = CHAR_FLOOR;
            }
        }
    }

    // выбираем позицию героя
    player->x = randomInRange(1, map->width - 2);
    player->y = randomInRange(1, map->height - 2);

    // выбираем позицию лестницы вверх
    int up_x, up_y;

    do
    {
        up_x = randomInRange(1, map->width - 2);
        up_y = randomInRange(1, map->height - 2);
    } while (up_x == player->x && up_y == player->y);

    // случайные препятствия: деревья и камни
    int percent = randomInRange(OBSTACLE_MIN_PERCENT,
                                OBSTACLE_MAX_PERCENT);

    for (int y = 1; y < map->height - 1; y++)
    {
        for (int x = 1; x < map->width - 1; x++)
        {
            if (rand() % PERCENT_TOTAL < percent)
            {
                map->cells[y][x] = (rand() % 2 == 0)
                    ? CHAR_TREE : CHAR_ROCK;
            }
        }
    }

    // размещаем лестницы
    map->cells[player->y][player->x] = CHAR_STAIRS_DOWN;
    map->cells[up_y][up_x] = CHAR_STAIRS_UP;

    for (int y = 1; y < map->height - 1; y++)
    {
      for (int x = 1; x < map->width - 1; x++)
      {
        if (map->cells[y][x] == CHAR_FLOOR)
        {
            int chance = rand() % 100;

            if (chance < MONSTER_CHANCE)
            {
                map->cells[y][x] = CHAR_MONSTER;
            }
            else if (chance < MONSTER_CHANCE + HEAL_CHANCE)
            {
                map->cells[y][x] = CHAR_HEAL;
            }
        }
      }
    }

    if (!generateEntities(map))
    {
      freeMap(map);
      return NULL;
    }

    return map;
}

// выводим карту и положение героя
void printMap(struct Map* map, struct Player* player, int moves)
{
    printf("\nЭтаж: %d | Ходов до обрушения: %d\n",
           map->floor,
           COLLAPSE_PERIOD - moves % COLLAPSE_PERIOD);

    for (int y = 0; y < map->height; y++)
    {
        for (int x = 0; x < map->width; x++)
        {
            if (x == player->x && y == player->y)
            {
                printf("%c", CHAR_HERO);
            }
            else
            {
                printf("%c", map->cells[y][x]);
            }
        }

        printf("\n");
    }
}
// по клетке такого типа можно ходить?
int isWalkable(char cell)
{
    return cell == CHAR_FLOOR ||
           cell == CHAR_STAIRS_UP ||
           cell == CHAR_STAIRS_DOWN;
}

// проверяем, можно ли встать на клетку
int canMoveTo(struct Map* map, int x, int y)
{
    if (x < 0 || x >= map->width ||
        y < 0 || y >= map->height)
    {
        return 0;
    }

    return isWalkable(map->cells[y][x]);
}
int canMoveOrHit(struct Map* map, int x, int y)
{
    if (canMoveTo(map, x, y))
    {
        return 1;
    }

    struct Entity* target = findEntity(map, x, y);

    return target != NULL &&
           (target->type == ENT_TREE || 
            target->type == ENT_ROCK ||
            target->type == ENT_HEAL ||
            target->type == ENT_MONSTER);
}

int calculateDamage(int attack, int defense)
{
    int damage = attack - defense;

    if (damage < 1)
    {
        damage = 1;
    }

    return damage;
}
void fightMonster(struct Map* map, struct Player* player,
                  struct Entity* monster)
{
    int damage;

    // Ход игрока
    if (player->effects.stunned)
    {
        printf("Вы оглушены! Пропуск удара.\n");
        player->effects.stunned = 0;
    }
    else
    {
        damage = calculateDamage(player->attack,
                                 monster->defense);

        monster->hp -= damage;

        printf("Вы нанесли монстру %d урона!\n", damage);

        if (monster->hp <= 0)
        {
            monster->hp = 0;
            monster->is_alive = 0;

            map->cells[monster->y][monster->x] = CHAR_FLOOR;

            printf("Монстр побежден!\n");
            return;
        }

        applyBleeding(&monster->effects, damage);
        if (rand() % 100 < STUN_CHANCE)
        {
            monster->effects.stunned = 1;
        }
        if (player->hp > 0)
        {
          applyBleeding(&player->effects, damage);
        }
    }

    // Ход монстра
    if (monster->effects.stunned)
    {
        printf("Монстр оглушен! Пропуск удара.\n");
        monster->effects.stunned = 0;
        return;
    }

    damage = calculateDamage(monster->attack,
                             player->defense);

    player->hp -= damage;

    if (player->hp < 0)
    {
        player->hp = 0;
    }

    printf("Монстр нанес вам %d урона!\n", damage);

    if (player->hp > 0 && rand() % 100 < STUN_CHANCE)
    {
        player->effects.stunned = 1;
        printf("Вы оглушены!\n");
    }
}
void applyBleeding(struct StatusEffects* effects, int damage)
{
    if (effects->bleed_turns == 0 &&
        rand() % 100 < BLEED_CHANCE)
    {
        effects->bleed_turns = BLEED_TURNS;
        effects->bleed_damage = damage * BLEED_PERCENT / 100;

        if (effects->bleed_damage < 1)
        {
            effects->bleed_damage = 1;
        }

        printf("Наложено кровотечение!\n");
    }
}
void tickBleeding(struct StatusEffects* effects, int* hp)
{
    if (effects->bleed_turns > 0)
    {
        *hp -= effects->bleed_damage;

        if (*hp < 0)
        {
            *hp = 0;
        }

        effects->bleed_turns--;

        printf("Урон от кровотечения: %d\n",
               effects->bleed_damage);

        if (effects->bleed_turns == 0)
        {
            effects->bleed_damage = 0;
        }
    }
}
// проверяем, заперт ли герой
int heroIsTrapped(struct Map* map, struct Player* player)
{
    if (map->cells[player->y][player->x] == CHAR_STAIRS_DOWN)
    {
        return 0;
    }

    return !canMoveOrHit(map, player->x, player->y - 1)
        && !canMoveOrHit(map, player->x, player->y + 1)
        && !canMoveOrHit(map, player->x - 1, player->y)
        && !canMoveOrHit(map, player->x + 1, player->y);
}
// читаем ход игрока
char readDirection()
{
    char text[DIR_INPUT_LEN];
    while (1)
    {
        readString("Ход (W/A/S/D, Q - уйти домой): ", text, DIR_INPUT_LEN);
        if (strlen(text) == 1)
        {
            char c = (char)toupper((unsigned char)text[0]);
            if (c == 'W' || c == 'A' || c == 'S' || c == 'D' || c == 'Q')
            {
                return c;
            }
        }
        printf("Нужна одна буква: W, A, S, D или Q!\n");
    }
}
// делаем сдвиг по координатам(ход)
void directionToShift(char dir, int* dx, int* dy)
{
    *dx = 0;
    *dy = 0;
    switch (dir)
    {
    case 'W': *dy = -1; break;
    case 'S': *dy = 1; break;
    case 'A': *dx = -1; break;
    case 'D': *dx = 1; break;
    }
}
// создаем кольцо
int getRing(int x, int y, int height, int width)
{
    int ring = x;

    if (y < ring)
    {
        ring = y;
    }

    if (width - 1 - x < ring)
    {
        ring = width - 1 - x;
    }

    if (height - 1 - y < ring)
    {
        ring = height - 1 - y;
    }

    return ring;
}


// превращаем кольцо пола в Бездну
int collapseRing(struct Map* map, int ring)
{
    int count = 0;

    for (int y = 0; y < map->height; y++)
    {
        for (int x = 0; x < map->width; x++)
        {
            if (getRing(x, y, map->height, map->width) == ring
                && map->cells[y][x] != CHAR_STAIRS_DOWN)
            {
                struct Entity* target = findEntity(map, x, y);

                if (target != NULL)
                {
                 target->is_alive = 0;
                }
                map->cells[y][x] = CHAR_ABYSS;
                count++;
            }
        }
    }

    return count;
}

// проверяем наличие лестницы вверх
int hasStairsUp(struct Map* map)
{
    for (int y = 0; y < map->height; y++)
    {
        for (int x = 0; x < map->width; x++)
        {
            if (map->cells[y][x] == CHAR_STAIRS_UP)
            {
                return 1;
            }
        }
    }

    return 0;
}

// обрушение очередного кольца
int handleCollapse(struct Map* map, struct Player* player, int ring)
{
    if (collapseRing(map, ring) == 0)
    {
        return 0;
    }

    printf("Пол по краю башни обрушился в Бездну!\n");

    if (map->cells[player->y][player->x] == CHAR_ABYSS)
    {
        printf("Вы стояли на краю и упали! Приключение окончено.\n");
        return 1;
    }

    if (!hasStairsUp(map))
    {
        printf("Лестница вверх провалилась! Срочно эвакуируйтесь (Q) с лестницы вниз %c!\n",
               CHAR_STAIRS_DOWN);
    }

    return 0;
}

// отображение характеристик героя в башне
void printHUD(struct Player* player, int day, int hour)
{
    printf("\nHP: %d/%d | Выносливость: %d/%d | Золото: %d\n",
           player->hp, player->max_hp,
           player->stamina, player->max_stamina,
           player->gold);

    printTime(day, hour);
}

// проверка обморока и экстренная эвакуация
int emergencyEvacuation(struct Player* player, int hour)
{
    if (player->stamina <= 0 || hour == NIGHT_HOUR)
    {
        player->stamina = 0;
        player->gold /= 2;

        printf("\nВы потеряли сознание!\n");
        printf("Спасательная служба доставила вас домой.\n");
        printf("Половина золота потеряна.\n");

        return 1;
    }

    return 0;
}
void hitResource(struct Map* map, struct Player* player,
                 struct Entity* entity)
{
    entity->hp -= player->attack;

    printf("Нанесено урона: %d\n", player->attack);

    if (entity->hp <= 0)
    {
        entity->hp = 0;
        entity->is_alive = 0;

        map->cells[entity->y][entity->x] = CHAR_FLOOR;

        if (addItem(player, entity->drop_item_id))
        {
            printf("Ресурс добавлен в инвентарь!\n");
        }
        else
        {
            printf("Инвентарь заполнен! Ресурс потерян.\n");
        }
    }
    else
    {
        printf("Осталось здоровья: %d\n", entity->hp);
    }
}
// приключение в башне
void doAdventure(struct Player* player,int* day, int* hour)
{
    int floor = 1, moves = 0, ring = 0;

    struct Map* map = generateFloor(player, floor);

    if (map == NULL)
    {
        printf("Ошибка: не хватило памяти для карты!\n");
        return;
    }

    int playing = 1;

    while (playing)
    {
        printHUD(player, *day, *hour);
        printMap(map, player, moves);

        if (heroIsTrapped(map, player))
        {
            printf("Вы зажаты со всех сторон! Вас эвакуировали домой.\n");
            break;
        }

        char dir = readDirection();

        if (dir == 'Q')
        {
            if (map->cells[player->y][player->x] == CHAR_STAIRS_DOWN)
            {
                printf("Вы вернулись домой.\n");
                playing = 0;
            }
            else
            {
                printf("Уйти домой можно только с лестницы вниз (%c)!\n",
                       CHAR_STAIRS_DOWN);
            }

            continue;
        }

        int dx, dy;
        directionToShift(dir, &dx, &dy);
        
        if (!canMoveOrHit(map, player->x + dx, player->y + dy))
        {
            printf("Туда не пройти!\n");
            continue;
        }

        processBleeding(map, player);

        if (player->hp <= 0)
        {
            printf("Вы погибли от кровотечения!\n");
            break;
        }

        struct Entity* target = findEntity(map,
         player->x + dx, player->y + dy);

        if (target != NULL &&
            (target->type == ENT_TREE || target->type == ENT_ROCK))
        {
           hitResource(map, player, target);
        }
        else if (target != NULL && target->type == ENT_HEAL)
        {
          pickUpHeal(map, player, target);

          player->x += dx;
          player->y += dy;
        }
        else if (target != NULL && target->type == ENT_MONSTER)
        {
          fightMonster(map, player, target);

          if (player->hp <= 0)
          {
           printf("Вы проиграли бой!\n");
           break;
          }
        }
        else
        {
          if (!canMoveTo(map, player->x + dx, player->y + dy))
           {
             printf("Туда не пройти!\n");
             continue;
           }
           player->x += dx;
           player->y += dy;
        }
        moves++;

        if (player->relic.effect == RELIC_GREED_RING)
        {
            player->stamina -= GREED_RING_STEP_COST;
        }
        else
        {
            player ->stamina -= STEP_COST;
        }

        if (player->relic.effect == RELIC_TROLL_STONE)
        {
            if (player -> hp < player->max_hp)
            {
                player->hp += TROLL_STONE_HP_RESTORE;
            }
        }

        if(emergencyEvacuation(player,*hour))
        {
            playing = 0;
            break;
        }

        if (map->cells[player->y][player->x] == CHAR_STAIRS_UP)
        {
            if (player ->relic.effect == RELIC_SPEED_BOOTS)
            {
                player -> stamina -= FLOOR_COST_RELIC;
                printf("Сапоги-скороходы облегчили переход!\n");
            }
            else
            {
                player ->stamina -= FLOOR_COST;
            }
        addHours(day,hour,FLOOR_HOURS);
            
            if (emergencyEvacuation(player, *hour))
            {
                playing = 0;
                break;
            }
            // удаляем старую карту и создаем новый этаж
            freeMap(map);

            floor++;
            int reward = BASE_GOLD_MULTIPLIER * floor;
            if (player->relic.effect == RELIC_GREED_RING)
            {
                reward *= GREED_RING_GOLD_MULTIPLIER;
                printf("Кольцо жадности удвоило вашу награду!\n");
            }

            player->gold += reward;

            printf("Вы получили %d золота за исследование этажа!\n", reward);
            
            enum RelicEffect foundRelic = generateRelicEffect();
            if (foundRelic != RELIC_NONE)
            {
                printf("\nВы нашли реликвию!\n");

                switch (foundRelic)
                {
                case RELIC_GREED_RING:
                    printf("Кольцо жадности!\n");
                    break;
                 case RELIC_SPEED_BOOTS:
                    printf("Сапоги-скороходы!\n");
                    break;

                case RELIC_TROLL_STONE:
                    printf("Камень тролля!\n");
                    break;

                default:
                    break;

                }

                printf("\nЧто хотите сделать?\n");
                printf("\n[1] Надеть реликвию\n");
                printf("\n[2] Продать за 25 золота\n");

                int choice = readInRange("Ваш выбор: ",1,2);

                if (choice == 1)
                {
                    player ->relic.effect = foundRelic;
                    printf("Вы надели новую реликвию!\n");
                }
                else
                {
                    player->gold += 25;
                    printf("Вы продали реликвию за 25 золота!\n");
                }
            }
            moves = 0;
            ring = 0;

            map = generateFloor(player, floor);

            if (map == NULL)
            {
                printf("Ошибка: не хватило памяти для карты!\n");
                return;
            }

            printf("Вы поднялись на этаж %d!\n", floor);
            continue;
        }

        if (moves % COLLAPSE_PERIOD == 0)
        {
            ring++;

            if (handleCollapse(map, player, ring))
            {
                playing = 0;
            }
        }
    }

    freeMap(map);
}


