#ifndef PLAYER_H
#define PLAYER_H

#include "utils.h"
#include <time.h>

#define INVENTORY_SIZE 10
#define EMPTY_SLOT 0
#define MAX_ITEM_ID 9
#define MAX_ITEMS (MAX_ITEM_ID + 1)
#define ITEMS_FILE "items.txt"
#define DEFAULT_FARMER_NAME "Фермер"

#define START_HP 100
#define START_STAMINA 50
#define START_GOLD 0

#define DIARY_FILE "diary.txt"

// lab 6
#define START_ATTACK 5
#define START_DEFENSE 2



enum RelicEffect
{
    RELIC_NONE,
    RELIC_GREED_RING,
    RELIC_SPEED_BOOTS,
    RELIC_TROLL_STONE
};

struct Relic
{
    enum RelicEffect effect;
};

struct Stats
{
    int steps;              // шаги в походах
    int resources;          // добытые ресурсы
    int heals;              // собранные аптечки
    int monsters;           // побеждённые монстры
    int max_floor;          // максимальный достигнутый этаж
    int max_damage_dealt;   // максимальный нанесённый урон
    int max_damage_taken;   // максимальный полученный урон
    double best_floor_time; // лучшее время прохождения этажа
    double total_time;      // общее время игры
};

struct Player
{
    char name[MAX_NAME_LEN];
    int hp;
    int max_hp;
    int stamina;
    int max_stamina;
    int gold;
    int attack;
    int defense;
    int x;
    int y;
    int inventory[INVENTORY_SIZE];
    struct Relic relic;
    struct Stats stats;
    time_t session_start;
    struct StatusEffects effects;
    int resources_collected;
    int monsters_defeated;
};
int addItem(struct Player* player, int item_id);
struct Player* createPlayer();
void freePlayer(struct Player* player);
void logEvent(const char* message);
void fillDefaultNames(char names[][MAX_NAME_LEN]);
int loadItemNames(char names[][MAX_NAME_LEN]);

void printInventory(struct Player* player, char names[][MAX_NAME_LEN]);
void doPutItem(struct Player* player);
void doThrowItem(struct Player* player);
void reverseInventory(int inv[], int len);
void doReverse(struct Player* player, char names[][MAX_NAME_LEN]);
void doSearchItem(struct Player* player, char names[][MAX_NAME_LEN]);
void printStats(struct Player* player);

void printPlayer(struct Player* player, int day, int hour,
                 char names[][MAX_NAME_LEN]);

void printDiary(FILE* out, struct Player* player, int day,
                int hour, char names[][MAX_NAME_LEN]);

void doDiary(struct Player* player, int day, int hour,
                char names[][MAX_NAME_LEN]);

struct Player* recreatePlayer(struct Player* player);

void restorePlayer(struct Player* player);

void doSleep(struct Player* player, int* day, int* hour);

int canAdventure(struct Player* player, int hour);

enum RelicEffect generateRelicEffect(void);

#endif