#include "player.h"
#include <stdlib.h> // malloc, free
#include <string.h> // strlen, strcpy

// создаем персонажа
struct Player* createPlayer()
{
    struct Player* player = malloc(sizeof(struct Player));

    if (player == NULL)
    {
        printf("Ошибка выделения памяти!\n");
        return NULL;
    }

    readString("Как вас зовут, фермер? ", player->name, MAX_NAME_LEN);

    if (strlen(player->name) == 0)
    {
        strcpy(player->name, DEFAULT_FARMER_NAME);
    }

    player->max_hp = START_HP;
    player->hp = player->max_hp;

    player->max_stamina = START_STAMINA;
    player->stamina = player->max_stamina;

    player->gold = START_GOLD;
    player->attack = START_ATTACK;//lab 6
    player->defense = START_DEFENSE;// lab 6

    player->relic.effect = RELIC_NONE;

    player->x = 0;
    player->y = 0;

    // заполняем инвентарь как в лабе 4
    for (int i = 0; i < MAX_ITEM_ID; i++)
    {
        player->inventory[i] = i + 1;
    }

    player->inventory[INVENTORY_SIZE - 1] = EMPTY_SLOT;

    clearEffects(&player->effects);

    player->stats.steps = 0;
    player->stats.resources = 0;
    player->stats.heals = 0;
    player->stats.monsters = 0;
    player->stats.max_floor = 0;
    player->stats.max_damage_dealt = 0;
    player->stats.max_damage_taken = 0;
    player->stats.best_floor_time = 0;
    player->stats.total_time = -1;
    player->resources_collected = 0;
    player->monsters_defeated = 0;
    player->session_start = time(NULL);
    return player;
}

// освобождаем память персонажа
void freePlayer(struct Player* player)
{
    if (player != NULL)
    {
        printStats(player);
        
        printf("Память структуры по адресу %p освобождена\n", (void*)player);
        free(player);
    }
}

void fillDefaultNames(char names[][MAX_NAME_LEN])
{
    char defaults[MAX_ITEMS][MAX_NAME_LEN] = {"Пусто", "Дерево", "Камень", "Семена_пшеницы", "Лейка", "Мотыга", "Топор", "Кирка", "Морковь", "Пшеница"};
    for (int i = 0;i < MAX_ITEMS;i++)
    {
        strcpy(names[i],defaults[i]);
    }
}

int loadItemNames(char names[][MAX_NAME_LEN])
{
    FILE* file = fopen(ITEMS_FILE,"r");
    if (file == NULL)
    {
        return NOT_FOUND;
    }
    char line[LINE_LEN];
    int count = 0;
    while(count < MAX_ITEMS && fgets(line,LINE_LEN,file) != NULL)
    {
        int len = strlen(line);
        if (len > 0 && line[len - 1] == '\n')
        {
            line[len - 1 ] = '\0';
        }
        strncpy(names[count], line, MAX_NAME_LEN -1);
        names[count][MAX_NAME_LEN - 1] = '\0';
        count++;
    }
    fclose(file);
    return 0;
}

void reverseInventory(int inv[], int len)
{
    for (int i = 0; i < len / 2; i++)
    {
        int temp = inv[i];
        inv[i] = inv[len - 1 - i];
        inv[len - 1 - i] = temp;
    }

}

void printInventory(struct Player* player, char names[][MAX_NAME_LEN])
{
    for (int i = 0; i < INVENTORY_SIZE; i++)
    {
        printf("Слот %d: [%d] - %s\n", i,
               player->inventory[i],
               names[player->inventory[i]]);
    }
}

void doPutItem(struct Player* player)
{
    int slot = readInRange("Номер слота", 0, INVENTORY_SIZE - 1);
    int item = readInRange("ID предмета", 0, MAX_ITEM_ID);

    player->inventory[slot] = item;

    printf("Готово! В слоте %d теперь предмет %d\n", slot, item);
}

void doThrowItem(struct Player* player)
{
    int slot = readInRange("Номер слота", 0, INVENTORY_SIZE - 1);

    player->inventory[slot] = EMPTY_SLOT;

    printf("Слот %d очищен\n", slot);
}

void doReverse(struct Player* player, char names[][MAX_NAME_LEN])
{
    printf("--- До переворота ---\n");
    printInventory(player, names);

    reverseInventory(player->inventory, INVENTORY_SIZE);

    printf("--- После переворота ---\n");
    printInventory(player, names);
}

void doSearchItem(struct Player* player, char names[][MAX_NAME_LEN])
{
    char name[MAX_NAME_LEN];
    readString("Введите название предмета: ", name, MAX_NAME_LEN);

    int id = findName(names, MAX_ITEMS, name);

    if (id == NOT_FOUND)
    {
        printf("Предмета \"%s\" нет в каталоге.\n", name);
        return;
    }

    int found = 0;

    for (int i = 0; i < INVENTORY_SIZE; i++)
    {
        if (player->inventory[i] == id)
        {
            printf("Предмет \"%s\" лежит в слоте %d\n", name, i);
            found++;
        }
    }

    if (found == 0)
    {
        printf("Предмета \"%s\" нет в рюкзаке.\n", name);
    }
}

void printStats(struct Player* player)
{
    printf("\n--- Статистика героя ---\n");
    printf("Шагов: %d\n", player->stats.steps);
    printf("Добыто ресурсов: %d\n", player->stats.resources);
    printf("Собрано аптечек: %d\n", player->stats.heals);
    printf("Побеждено монстров: %d\n", player->stats.monsters);
    printf("Максимальный этаж: %d\n", player->stats.max_floor);
    printf("Максимальный нанесённый урон: %d\n",
           player->stats.max_damage_dealt);
    printf("Максимальный полученный урон: %d\n",
           player->stats.max_damage_taken);
    if (player->stats.best_floor_time < 0)
    {
        printf("Лучшее время этажа: пока нет рекорда\n");
    }
    else
    {
        printf("Лучшее время этажа: %.0f сек.\n",
               player->stats.best_floor_time);
    }

    double current_session = difftime(time(NULL),
                                      player->session_start);

    printf("Общее время игры: %.0f сек.\n",
           player->stats.total_time + current_session);
}

void printPlayer(struct Player* player, int day, int hour,
                 char names[][MAX_NAME_LEN])
{
    printf("\n--- Карточка персонажа ---\n");
    printf("Имя: %s\n", player->name);
    printf("Здоровье: %d/%d\n", player->hp, player->max_hp);
    printf("Выносливость: %d/%d\n", player->stamina, player->max_stamina);
    printf("Золото: %d\n", player->gold);
    printf("Атака: %d\n", player->attack);// lab 6
    printf("Защита: %d\n", player->defense);// lab 6
    printEffects(stdout, &player->effects);

    printTime(day, hour);

    printf("\n--- Инвентарь ---\n");
    printInventory(player, names);
}

void printDiary(FILE* out, struct Player* player, int day,
                int hour, char names[][MAX_NAME_LEN])
{
    fprintf(out, "Фермер: %s, День %d, %02d:00\n",
            player->name, day, hour);
    fprintf(out, "Здоровье: %d/%d\n",
            player->hp, player->max_hp);

    fprintf(out, "Атака: %d\n", player->attack);
    fprintf(out, "Защита: %d\n", player->defense);

    printEffects(out, &player->effects);
    for (int i = 0; i < INVENTORY_SIZE; i++)
    {
        fprintf(out, " Слот %d: %s\n",
                i, names[player->inventory[i]]);
    }
}
void logEvent(const char* message)
{
    FILE* file = fopen(DIARY_FILE, "a");

    if (file == NULL)
    {
        printf("Ошибка открытия дневника!\n");
        return;
    }

    fprintf(file, "[Событие] %s\n", message);

    fclose(file);
}
void doDiary(struct Player* player, int day, int hour,
             char names[][MAX_NAME_LEN])
{
    printDiary(stdout, player, day, hour, names);

    FILE* diary = fopen(DIARY_FILE, "a");

    if (diary == NULL)
    {
        printf("Ошибка: не удалось открыть файл %s!\n", DIARY_FILE);
        return;
    }

    printDiary(diary, player, day, hour, names);
    fclose(diary);
}

// создание или пересоздание персонажа
struct Player* recreatePlayer(struct Player* player)
{
    if (player != NULL)
    {
        int answer = readInRange(
            "Пересоздать персонажа? 1 - да, 0 - нет", 0, 1);

        if (answer == 0)
        {
            return player;
        }
    }

    struct Player* new_player = createPlayer();

    if (new_player == NULL)
    {
        return player;
    }

    freePlayer(player);

    return new_player;
}

// восстановление здоровья и выносливости
void restorePlayer(struct Player* player)
{
    player->hp = player->max_hp;
    player->stamina = player->max_stamina;
    clearEffects(&player->effects);
}

// сон персонажа
void doSleep(struct Player* player, int* day, int* hour)
{
    (*day)++;
    *hour = START_HOUR;

    restorePlayer(player);

    printf("Вы хорошо выспались!\n");
    printf("Здоровье и выносливость восстановлены.\n");

    printTime(*day, *hour);
}

// проверка возможности отправиться в приключение
int canAdventure(struct Player* player, int hour)
{
    if (player->hp <= 0)
    {
     printf("Сначала восстановите здоровье!\n");
     return 0;
    }
    if (player->stamina <= 0)
    {
        printf("Недостаточно выносливости! Нужно отдохнуть.\n");
        return 0;
    }

    if (hour == NIGHT_HOUR)
    {
        printf("Уже слишком поздно! Пора спать.\n");
        return 0;
    }

    return 1;
}

// случайная генерация реликвии
enum RelicEffect generateRelicEffect(void)
{
    int chance = rand() % 100;

    if (chance >= 20)
    {
        return RELIC_NONE;
    }

    int type = rand() % 3;

    switch (type)
    {
    case 0:
        return RELIC_GREED_RING;

    case 1:
        return RELIC_SPEED_BOOTS;

    case 2:
        return RELIC_TROLL_STONE;
    }

    return RELIC_NONE;
}

int addItem(struct Player* player, int item_id)
{
    for (int i = 0; i < INVENTORY_SIZE; i++)
    {
        if (player->inventory[i] == EMPTY_SLOT)
        {
            player->inventory[i] = item_id;
            return 1;
        }
    }

    return 0;
}