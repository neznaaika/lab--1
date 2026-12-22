#include "save.h"
#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

int savePlayer(const char* filename, struct Player* player,
               int day, int hour)
{
    FILE* file = fopen(filename, "w");

    if (file == NULL)
    {
        printf("Не удалось открыть файл сохранения!\n");
        return 0;
    }

    double total_time = player->stats.total_time +
                        difftime(time(NULL), player->session_start);

    fprintf(file, "%s\n", player->name);

    fprintf(file, "%d %d %d %d\n",
            player->hp, player->max_hp,
            player->stamina, player->max_stamina);

    fprintf(file, "%d %d %d %d\n",
            player->gold, player->attack,
            player->defense, player->relic.effect);

    fprintf(file, "%d %d\n", day, hour);

    for (int i = 0; i < INVENTORY_SIZE; i++)
    {
        fprintf(file, "%d ", player->inventory[i]);
    }
    fprintf(file, "\n");

    fprintf(file, "%d %d %d %d %d\n",
            player->stats.steps,
            player->stats.resources,
            player->stats.heals,
            player->stats.monsters,
            player->stats.max_floor);

    fprintf(file, "%d %d\n",
            player->stats.max_damage_dealt,
            player->stats.max_damage_taken);

    fprintf(file, "%.0f %.0f\n",
            player->stats.best_floor_time,
            total_time);

    if (ferror(file))
    {
        printf("Ошибка записи сохранения!\n");
        fclose(file);
        return 0;
    }

    if (fclose(file) != 0)
    {
        printf("Ошибка закрытия файла сохранения!\n");
        return 0;
    }

    return 1;
}



struct Player* loadPlayer(const char* filename, int* day, int* hour)
{
    FILE* file = fopen(filename, "r");

    if (file == NULL)
    {
        printf("Не удалось открыть файл сохранения!\n");
        return NULL;
    }

    struct Player* player = malloc(sizeof(struct Player));

    if (player == NULL)
    {
        printf("Не удалось выделить память!\n");
        fclose(file);
        return NULL;
    }

    int loaded_day;
    int loaded_hour;
    int relic;

    if (fgets(player->name, sizeof(player->name), file) == NULL)
    {
        free(player);
        fclose(file);
        printf("Ошибка чтения имени!\n");
        return NULL;
    }

    player->name[strcspn(player->name, "\n")] = '\0';

    int fields = 0;

    fields += fscanf(file, "%d %d %d %d",
                     &player->hp, &player->max_hp,
                     &player->stamina, &player->max_stamina);

    fields += fscanf(file, "%d %d %d %d",
                     &player->gold, &player->attack,
                     &player->defense, &relic);

    fields += fscanf(file, "%d %d", &loaded_day, &loaded_hour);

    for (int i = 0; i < INVENTORY_SIZE; i++)
    {
        fields += fscanf(file, "%d", &player->inventory[i]);
    }

    fields += fscanf(file, "%d %d %d %d %d",
                     &player->stats.steps,
                     &player->stats.resources,
                     &player->stats.heals,
                     &player->stats.monsters,
                     &player->stats.max_floor);

    fields += fscanf(file, "%d %d",
                     &player->stats.max_damage_dealt,
                     &player->stats.max_damage_taken);

    fields += fscanf(file, "%lf %lf",
                     &player->stats.best_floor_time,
                     &player->stats.total_time);

    fclose(file);

    if (fields != 19 + INVENTORY_SIZE)
    {
        printf("Файл сохранения повреждён!\n");
        free(player);
        return NULL;
    }

    int valid = 1;

    if (player->name[0] == '\0' ||
        loaded_day < 1 ||
        loaded_hour < 0 || loaded_hour >= HOURS_IN_DAY ||
        player->max_hp <= 0 ||
        player->hp < 0 || player->hp > player->max_hp ||
        player->max_stamina <= 0 ||
        player->stamina < 0 || player->stamina > player->max_stamina ||
        player->gold < 0 ||
        player->attack < 0 ||
        player->defense < 0 ||
        relic < RELIC_NONE || relic > RELIC_TROLL_STONE)
    {
        valid = 0;
    }

    for (int i = 0; i < INVENTORY_SIZE; i++)
    {
        if (player->inventory[i] < EMPTY_SLOT ||
            player->inventory[i] > MAX_ITEM_ID)
        {
            valid = 0;
        }
    }

    if (player->stats.steps < 0 ||
        player->stats.resources < 0 ||
        player->stats.heals < 0 ||
        player->stats.monsters < 0 ||
        player->stats.max_floor < 0 ||
        player->stats.max_damage_dealt < 0 ||
        player->stats.max_damage_taken < 0 ||
        !isfinite(player->stats.best_floor_time) ||
        (player->stats.best_floor_time < 0 &&
         player->stats.best_floor_time != -1) ||
        !isfinite(player->stats.total_time) ||
        player->stats.total_time < 0)
    {
        valid = 0;
    }

    if (!valid)
    {
        printf("В файле сохранения недопустимые значения!\n");
        free(player);
        return NULL;
    }

    player->relic.effect = relic;
    player->x = 0;
    player->y = 0;
    player->resources_collected = 0;
    player->monsters_defeated = 0;
    clearEffects(&player->effects);

    player->session_start = time(NULL);

    *day = loaded_day;
    *hour = loaded_hour;

    return player;
}