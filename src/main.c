#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>

#include "player.h"
#include "map.h"
#include "utils.h"
#include "save.h"


// выводим главное меню
void printMenu(struct Player* player)
{
    printf("\n===== Веселый фермер =====\n");

    if (player == NULL)
    {
        printf("Персонаж не создан\n");
    }
    else
    {
        printf("Фермер: %s\n", player->name);
    }

    printf("[1] Создать / пересоздать персонажа\n");
    printf("[2] Карточка персонажа\n");
    printf("[3] Посмотреть инвентарь\n");
    printf("[4] Положить предмет в слот\n");
    printf("[5] Выбросить предмет\n");
    printf("[6] Перевернуть инвентарь\n");
    printf("[7] Найти предмет в рюкзаке по названию\n");
    printf("[8] Записать состояние в дневник фермера\n");
    printf("[9] Расписание жителей деревни\n");
    printf("[10] Отправиться в приключение\n");
    printf("[11] Управление временем\n");
    printf("[12] Показать статистику\n");
    printf("[13] Сохранить персонажа\n");
    printf("[14] Загрузить персонажа\n");
    printf("[0] Выход\n");
    printf("Ваш выбор: ");
}

// подменю управления временем
void doTimeMenu(struct Player* player, int* day, int* hour)
{
    int action;

    do
    {
        printf("\n===== Управление временем =====\n");
        printf("[1] Посмотреть на часы\n");
        printf("[2] Пропустить время\n");
        printf("[3] Лечь спать\n");
        printf("[0] Назад\n");

        action = readInRange("Ваш выбор: ", 0, 3);

        switch (action)
        {
        case 1:
            printTime(*day, *hour);
            break;

        case 2:
            doWait(day, hour);
            break;

        case 3:
            doSleep(player, day, hour);
            break;
        }

    } while (action != 0);
}

int main(int argc, char* argv[])
{
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    srand((unsigned)time(NULL));

    struct Player* player = NULL;

    int current_day = START_DAY;
    int current_hour = START_HOUR;
    int action;

    char item_names[MAX_ITEMS][MAX_NAME_LEN];

    fillDefaultNames(item_names);

    if (loadItemNames(item_names) == NOT_FOUND)
    {
        printf("Предупреждение: файл %s не найден. "
               "Используем названия по умолчанию.\n", ITEMS_FILE);
    }

    if (argc > 1)
    {
        player = loadPlayer(argv[1], &current_day, &current_hour);

        if (player != NULL)
        {
            printf("Персонаж загружен из файла %s!\n", argv[1]);
        }
    }
    
    do
    {
        printMenu(player);
        action = readInt();

        if (action < 0 || action > 14)
        {
            printf("Нет такого пункта меню!\n");
            continue;
        }

        if (player == NULL && action != 1 && action != 0 && action != 14)
        {
            printf("Сначала создайте персонажа!\n");
            continue;
        }

        switch (action)

        {

            case 1:
              player = recreatePlayer(player);
              break;
            case 2:
              printPlayer(player, current_day, current_hour, item_names);
              break;
            case 3:
              printInventory(player, item_names);
              break;
            case 4:
              doPutItem(player);
              break;
            case 5:
              doThrowItem(player);
              break;
            case 6:
              doReverse(player, item_names);
              break;
            case 7:
              doSearchItem(player, item_names);
              break;
            case 8:
              doDiary(player, current_day, current_hour, item_names);
              break;
            case 9:
              doSchedule(current_hour);
              break;
            case 10:
              if (canAdventure(player,current_hour))
              {
                doAdventure(player, &current_day, &current_hour, item_names);
              }
              break;
            case 11:
              doTimeMenu(player,&current_day,&current_hour);
              break;
            case 12:
              printStats(player);
              break;
            case 13:
              if (savePlayer(SAVE_FILE, player, current_day, current_hour))
              {
                  printf("Персонаж сохранён в файл %s!\n", SAVE_FILE);
              }
              break; 
            case 14:
            {
                struct Player* loaded_player =
                    loadPlayer(SAVE_FILE, &current_day, &current_hour);

                if (loaded_player != NULL)
                {
                    freePlayer(player);
                    player = loaded_player;

                    printf("Персонаж загружен из файла %s!\n", SAVE_FILE);
                }
                break;
            }   
            case 0:
              printf("Пока-пока!\n");
              break;
        }

    } while (action != 0);

    freePlayer(player);

    return 0;
}