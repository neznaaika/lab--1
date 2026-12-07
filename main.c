#pragma warning(disable: 4996) // отключаем ошибку MSVC про "небезопасный" scanf
#include <stdio.h>
#include <windows.h> // нужна для SetConsoleCP (русские буквы в консоли Windows)
#include <string.h>
#include <stdlib.h> // malloc, free, rand
#include <time.h>   // time для srand
#include <ctype.h>  // toupper

#define START_DAY 1
#define START_HOUR 8
#define HOURS_IN_DAY 24
#define MAX_WORK_HOURS 1000 // ограничение, чтобы не получить переполнение int
#define INVENTORY_SIZE 10
#define EMPTY_SLOT 0
#define MAX_ITEM_ID 9 
#define MAX_NAME_LEN 64
#define DEFAULT_FARMER_NAME "Фермер"
#define MAX_ITEMS (MAX_ITEM_ID + 1)
#define LINE_LEN 128
#define NOT_FOUND -1
#define ITEMS_FILE "items.txt"
#define DIARY_FILE "diary.txt"
#define MAX_NPC 20     
#define NPC_FIELDS 4   
#define INPUT_FILE "input.txt"
#define OUTPUT_FILE "output.txt"


// --- лаба 4 ---
#define MAP_MIN_SIZE 5
#define MAP_MAX_SIZE 30
#define OBSTACLE_MIN_PERCENT 15
#define OBSTACLE_MAX_PERCENT 30
#define PERCENT_TOTAL 100
#define COLLAPSE_PERIOD 5 // раз во столько ходов обрушается кольцо пола
#define DIR_INPUT_LEN 8
#define CHAR_WALL '#'
#define CHAR_FLOOR '.'
#define CHAR_TREE 'T'
#define CHAR_ROCK 'R'
#define CHAR_HERO '@'
#define CHAR_STAIRS_UP 'U'
#define CHAR_STAIRS_DOWN 'D'
#define CHAR_ABYSS ' ' // Бездна - пустота


// проверяет,ввели ли число или что то другое
int readInt()
{
    int num;
    while (scanf("%d", &num) != 1)
    {
        printf("Это не число! Введите ещё раз: ");
        while (getchar() != '\n'); // чистим буфер ввода
    }
    while (getchar() != '\n'); // выбрасываем хвост строки, например "5abc"
    return num;
}

// проверяем,в диапазоне ли введеное число 
int readInRange(char* ask, int min, int max)
{
    printf("%s (от %d до %d): ", ask, min, max);
    int num = readInt();
    while (num < min || num > max)
    {
        printf("Вне диапазона! Введите от %d до %d: ", min, max);
        num = readInt();
    }
    return num;
}
// вводим строчку
void readString(char* ask,char* text,int size)
{
    printf("%s", ask);
    text[0] = '\0';
    fgets(text,size,stdin);
    int len = strlen(text);
    if (len > 0 && text[len - 1] == '\n')
    {
      text[len-1] = '\0';
    }
    else if (len == size - 1)
    {
        while(getchar() != '\n');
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

int findName(char names[][MAX_NAME_LEN],int count,char* name)
{
    for(int i = 0;i < count;i++)
    {
        if (strcmp(names[i],name) == 0)
        {
            return i;
        }
    }
    return NOT_FOUND;
}

// задание по варианту
int buildSchedule(FILE* file, int hour, char names[][MAX_NAME_LEN], char places[][MAX_NAME_LEN], int busy[])
{
    char line[LINE_LEN], name[MAX_NAME_LEN], place[MAX_NAME_LEN];
    int start, end;
    int count = 0;
    while (count < MAX_NPC && fgets(line, LINE_LEN, file) != NULL)
    {
        // 63 в формате = MAX_NAME_LEN - 1 (защита от выхода за границы массива)
        if (sscanf(line, "%63[^;];%d;%d;%63[^\n]", name, &start, &end, place) == NPC_FIELDS)
        {
            int index = findName(names, count, name);
            if (index == NOT_FOUND)
            {
                index = count; // новый житель - добавляем в конец списка
                strcpy(names[index], name);
                busy[index] = 0;
                count++;
            }
            if (hour >= start && hour < end)
            {
                strcpy(places[index], place);
                busy[index] = 1;
            }
        }
    }
    return count;
}

void doSearchItem(int inv[], char names[][MAX_NAME_LEN])
{
    char name[MAX_NAME_LEN];
    readString("Введите название предмета: ",name,MAX_NAME_LEN);
    int id = findName(names,MAX_ITEMS,name);
    if (id == NOT_FOUND)
    {
        printf("Предмета \"%s\" нет в каталоге.\n",name);
        return;
    }
    int found = 0;
    for (int i = 0;i < INVENTORY_SIZE;i++)
    {
        if (inv[i] == id)
        {
            printf("Предмет\"%s\" лежит в слоте %d\n",name,i);
            found++;
        }
    }
    if (found == 0)
    {
        printf("Предмета \"%s\" нет в рюкзаке.\n",name);
    }    
    
}

// добавляет часы ,обновляет время. звездочки стоят потому что это указатели
void addHours(int* day, int* hour, int hours)
{
    *hour = *hour + hours;
    *day = *day + *hour / HOURS_IN_DAY; 
    *hour = *hour % HOURS_IN_DAY;       
}

// задание по варианту(переворачиваем массив,цикл на половину повторений из длинны массива потому что он задействует сразу 2 элемента)
void reverseInventory(int inv[], int len)
{
    for (int i = 0; i < len / 2; i++)
    {
        int temp = inv[i];
        inv[i] = inv[len - 1 - i];
        inv[len - 1 - i] = temp;
    }

}

// прост печатаем меню
void printMenu(char* farmer_name)
{
    printf("\n====== Ферма: %s =======\n",farmer_name);
    printf("[1] Посмотреть на часы\n");
    printf("[2] Поработать (промотать время)\n");
    printf("[3] Посмотреть инвентарь\n");
    printf("[4] Положить предмет в слот\n");
    printf("[5] Выбросить предмет\n");
    printf("[6] Перевернуть инвентарь\n");
    printf("[7] Найти предмет в рюкзаке по названию\n");
    printf("[8] Записать состояние в дневник фермера\n");
    printf("[9] Расписание жителей деревни\n");
    printf("[10] Отправиться в приключение\n");
    printf("[0] Выход\n");
    printf("Ваш выбор: ");
}
// печатаем время(если оно не двухзначное,добавляем 0 в начало)
void printTime(int day, int hour)
{
    printf("Текущее время: День %d, ", day);
    if (hour < 10)
    {
        printf("0"); // чтобы получилось 08:00, а не 8:00
    }
    printf("%d:00\n", hour);
}

// выводим инвентарь на экран
void printInventory(int inv[], int len,char names[][MAX_NAME_LEN])
{
    for (int i = 0; i < len; i++)
    {
        printf("Слот %d: [%d] - %s\n", i, inv[i],names[inv[i]]);
    }
}

void printDiary(FILE* out,char* farmer_name,int day,int hour,int inv[],char names[][MAX_NAME_LEN])
{
    fprintf(out, "Фермер: %s, День %d, %02d:00\n",farmer_name,day,hour);
    for (int i = 0;i < INVENTORY_SIZE; i++)
    {
        fprintf(out, " Слот %d: %s\n", i, names[inv[i]]);
    }
}

void doDiary(char* farmer_name,int day,int hour,int inv[],char names[][MAX_NAME_LEN])
{
    printDiary(stdout,farmer_name,day,hour,inv,names);
    FILE* diary = fopen(DIARY_FILE,"a");
    if(diary == NULL)
    {
        printf("Ошибка: не удалось открыть файл %s!\n",DIARY_FILE);
        return;
    }
    printDiary(diary,farmer_name,day,hour,inv,names);
    fclose(diary);
}
// работаем н-е количество часов, используем функцию addhours
void doWork(int* day, int* hour)
{
    int hours = readInRange("Сколько часов работать", 0, MAX_WORK_HOURS);
    addHours(day, hour, hours);
    printTime(*day, *hour);
}
// ложим предмет в слот
void doPutItem(int inv[])
{
    int slot = readInRange("Номер слота", 0, INVENTORY_SIZE - 1);
    int item = readInRange("ID предмета", 0, MAX_ITEM_ID);
    inv[slot] = item;
    printf("Готово! В слоте %d теперь предмет %d\n", slot, item);
}
// выбрасываем предмет из слота
void doThrowItem(int inv[])
{
    int slot = readInRange("Номер слота", 0, INVENTORY_SIZE - 1);
    inv[slot] = EMPTY_SLOT;
    printf("Слот %d очищен\n", slot);
}
// показывает инвентарь до переворота и после 
void doReverse(int inv[], char names[][MAX_NAME_LEN])
{
    printf("--- До переворота ---\n");
    printInventory(inv, INVENTORY_SIZE,names);
    reverseInventory(inv, INVENTORY_SIZE);
    printf("--- После переворота ---\n");
    printInventory(inv, INVENTORY_SIZE,names);
}
// задание по варианту
void printSchedule(FILE* out, int hour, char names[][MAX_NAME_LEN], char places[][MAX_NAME_LEN], int busy[], int count)
{
    fprintf(out, "Жители деревни в %02d:00:\n", hour);
    for (int i = 0; i < count; i++)
    {
        if (busy[i] == 1)
        {
            fprintf(out, "  %s - %s\n", names[i], places[i]);
        }
        else
        {
            fprintf(out, "  %s - [Спит дома]\n", names[i]);
        }
    }
}
// задание по варианту
void doSchedule(int hour)
{
    FILE* input = fopen(INPUT_FILE, "r");
    if (input == NULL)
    {
        printf("Ошибка: не удалось открыть файл %s!\n", INPUT_FILE);
        return;
    }
    char npc_names[MAX_NPC][MAX_NAME_LEN], npc_places[MAX_NPC][MAX_NAME_LEN];
    int npc_busy[MAX_NPC];
    int count = buildSchedule(input, hour, npc_names, npc_places, npc_busy);
    fclose(input);

    printSchedule(stdout, hour, npc_names, npc_places, npc_busy, count);
    
    FILE* output = fopen(OUTPUT_FILE, "w");
    if (output == NULL)
    {
        printf("Ошибка: не удалось записать файл %s!\n", OUTPUT_FILE);
        return;
    }
    printSchedule(output, hour, npc_names, npc_places, npc_busy, count);
    fclose(output);
}


// раздел для 4 лабы //

int randomInRange(int min, int max)
{
    return min + rand() % (max - min + 1);
}

// выделяем память под карту: сначала массив указателей на строки, потом каждую строку
char** createMap(int height, int width)
{
    char** map = (char**)malloc(height * sizeof(char*));
    if (map == NULL)
    {
        return NULL;
    }
    for (int y = 0; y < height; y++)
    {
        map[y] = (char*)malloc(width * sizeof(char));
        if (map[y] == NULL)
        {
            // не хватило памяти: освобождаем всё, что успели выделить
            for (int i = 0; i < y; i++)
            {
                free(map[i]);
            }
            free(map);
            return NULL;
        }
    }
    return map;
}

// освобождаем в обратном порядке: сначала строки, потом массив указателей
void freeMap(char** map, int height)
{
    for (int y = 0; y < height; y++)
    {
        free(map[y]);
    }
    free(map);
}

// создаёт и заполняет новый этаж. 
char** generateFloor(int* height, int* width, int* hero_x, int* hero_y)
{
    *height = randomInRange(MAP_MIN_SIZE, MAP_MAX_SIZE);
    *width = randomInRange(MAP_MIN_SIZE, MAP_MAX_SIZE);
    char** map = createMap(*height, *width);
    if (map == NULL)
    {
        return NULL;
    }

    // стены по краям, пол внутри
    for (int y = 0; y < *height; y++)
    {
        for (int x = 0; x < *width; x++)
        {
            if (y == 0 || y == *height - 1 || x == 0 || x == *width - 1)
            {
                map[y][x] = CHAR_WALL;
            }
            else
            {
                map[y][x] = CHAR_FLOOR;
            }
        }
    }

    // выбираем положение героя и лестницы  вверх(что бы не совпадали)
    *hero_x = randomInRange(1, *width - 2);
    *hero_y = randomInRange(1, *height - 2);
    int up_x, up_y;
    do
    {
        up_x = randomInRange(1, *width - 2);
        up_y = randomInRange(1, *height - 2);
    } while (up_x == *hero_x && up_y == *hero_y);

    // случайные препятствия: деревья и камни
    int percent = randomInRange(OBSTACLE_MIN_PERCENT, OBSTACLE_MAX_PERCENT);
    for (int y = 1; y < *height - 1; y++)
    {
        for (int x = 1; x < *width - 1; x++)
        {
            if (rand() % PERCENT_TOTAL < percent)
            {
                map[y][x] = (rand() % 2 == 0) ? CHAR_TREE : CHAR_ROCK;
            }
        }
    }

    map[*hero_y][*hero_x] = CHAR_STAIRS_DOWN; // лестница вниз - под героем на старте
    map[up_y][up_x] = CHAR_STAIRS_UP;
    return map;
}
 
//  рисуем строку состояния и карту. героя рисуем поверх карты
void printMap(char** map, int height, int width, int hero_x, int hero_y, int floor, int moves)
{
    printf("\nЭтаж: %d | Ходов до обрушения: %d\n", floor, COLLAPSE_PERIOD - moves % COLLAPSE_PERIOD);
    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            if (x == hero_x && y == hero_y)
            {
                printf("%c", CHAR_HERO);
            }
            else
            {
                printf("%c", map[y][x]);
            }
        }
        printf("\n");
    }
}
// можно ли встать на клетку ?
int isWalkable(char cell)
{
    return cell == CHAR_FLOOR || cell == CHAR_STAIRS_UP || cell == CHAR_STAIRS_DOWN;
}
// можно ли встать на клетку с кординатами х у ? (еще проверяет,не за пределами ли эта клетка)
int canMoveTo(char** map, int height, int width, int x, int y)
{
    if (x < 0 || x >= width || y < 0 || y >= height)
    {
        return 0;
    }
    return isWalkable(map[y][x]);
}

// проверяет,заперт ли герой
int heroIsTrapped(char** map, int height, int width, int hero_x, int hero_y)
{
    if (map[hero_y][hero_x] == CHAR_STAIRS_DOWN)
    {
        return 0;
    }
    return !canMoveTo(map, height, width, hero_x, hero_y - 1)
        && !canMoveTo(map, height, width, hero_x, hero_y + 1)
        && !canMoveTo(map, height, width, hero_x - 1, hero_y)
        && !canMoveTo(map, height, width, hero_x + 1, hero_y);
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
    if (y < ring)                  { ring = y; }
    if (width - 1 - x < ring)      { ring = width - 1 - x; }
    if (height - 1 - y < ring)     { ring = height - 1 - y; }
    return ring;
}

int collapseRing(char** map, int height, int width, int ring)
{
    int count = 0;
    for (int y = 0; y < height; y++)
        for (int x = 0; x < width; x++)
            if (getRing(x, y, height, width) == ring && map[y][x] != CHAR_STAIRS_DOWN)
            {
                map[y][x] = CHAR_ABYSS;
                count++;
            }
    return count;
}
// поиск лестницы вверх
int hasStairsUp(char** map, int height, int width)
{
    for (int y = 0; y < height; y++)
        for (int x = 0; x < width; x++)
            if (map[y][x] == CHAR_STAIRS_UP)
            {
                return 1;
            }
    return 0;
}

int handleCollapse(char** map, int height, int width, int ring, int hero_x, int hero_y)
{
    if (collapseRing(map, height, width, ring) == 0)
    {
        return 0; // обрушать уже нечего
    }
    printf("Пол по краю башни обрушился в Бездну!\n");
    if (map[hero_y][hero_x] == CHAR_ABYSS)
    {
        printf("Вы стояли на краю и упали! Приключение окончено.\n");
        return 1;
    }
    if (!hasStairsUp(map, height, width))
    {
        printf("Лестница вверх провалилась! Срочно эвакуируйтесь (Q) с лестницы вниз %c!\n", CHAR_STAIRS_DOWN);
    }
    return 0;
}

// [10] приключение в башне
void doAdventure()
{
    int floor = 1, moves = 0, ring = 0;
    int height, width, hero_x, hero_y;
    char** map = generateFloor(&height, &width, &hero_x, &hero_y);
    if (map == NULL)
    {
        printf("Ошибка: не хватило памяти для карты!\n");
        return;
    }

    int playing = 1;
    while (playing)
    {
        printMap(map, height, width, hero_x, hero_y, floor, moves);
        if (heroIsTrapped(map, height, width, hero_x, hero_y))
        {
            printf("Вы зажаты со всех сторон! Вас эвакуировали домой.\n");
            break;
        }

        char dir = readDirection();
        if (dir == 'Q')
        {
            if (map[hero_y][hero_x] == CHAR_STAIRS_DOWN)
            {
                printf("Вы вернулись домой.\n");
                playing = 0;
            }
            else
            {
                printf("Уйти домой можно только с лестницы вниз (%c)!\n", CHAR_STAIRS_DOWN);
            }
            continue;
        }

        int dx, dy;
        directionToShift(dir, &dx, &dy);
        if (!canMoveTo(map, height, width, hero_x + dx, hero_y + dy))
        {
            printf("Туда не пройти!\n");
            continue;
        }
        hero_x += dx;
        hero_y += dy;
        moves++;

        if (map[hero_y][hero_x] == CHAR_STAIRS_UP)
        {
            // старая карта удаляется, создаётся новая, счётчики этажа обнуляются
            freeMap(map, height);
            floor++;
            moves = 0;
            ring = 0;
            map = generateFloor(&height, &width, &hero_x, &hero_y);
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
            ring++; // первое обрушение - кольцо 1 (пол вдоль стены), потом глубже к центру
            if (handleCollapse(map, height, width, ring, hero_x, hero_y))
            {
                playing = 0;
            }
        }
    }
    freeMap(map, height);
}

int main()
{
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    srand((unsigned)time(NULL)); // чтобы карты каждый раз были разные

    int current_day = START_DAY;
    int current_hour = START_HOUR;
    int inventory[INVENTORY_SIZE] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 0 };
    int action;

    // выводим имя фермера в шапке
    char farmer_name[MAX_NAME_LEN];
    readString("Как вас зовут,фермер? ",farmer_name, MAX_NAME_LEN);
    if (strlen(farmer_name) == 0)
    {
        strcpy(farmer_name,DEFAULT_FARMER_NAME);
    }

    char item_names[MAX_ITEMS][MAX_NAME_LEN];
    fillDefaultNames(item_names);
    if (loadItemNames(item_names)== NOT_FOUND)
    {
        printf("Предупреждение: файл %s не найден. Используем названия по умолчанию.\n", ITEMS_FILE);
    }

    do
    {
        printMenu(farmer_name);
        action = readInt();

        switch (action)
        {
        case 1:
            printTime(current_day, current_hour);
            break;
        case 2:
            doWork(&current_day, &current_hour);
            break;
        case 3:
            printInventory(inventory, INVENTORY_SIZE,item_names);
            break;
        case 4:
            doPutItem(inventory);
            break;
        case 5:
            doThrowItem(inventory);
            break;
        case 6:
            doReverse(inventory,item_names);
            break;
        case 7:
            doSearchItem(inventory,item_names);
            break;
        case 8:
            doDiary(farmer_name,current_day,current_hour,inventory,item_names);
            break;
        case 9:
            doSchedule(current_hour);
            break;
        case 10:
            doAdventure();
            break;
        case 0:
            printf("Пока-пока!\n");
            break;
        default:
            printf("Нет такого пункта меню!\n");
        }
    } while (action != 0);

    return 0;
}