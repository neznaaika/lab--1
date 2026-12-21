#include <stdio.h> // printf scanf getchar fgets fgets stdin
#include <string.h> // strlen
#include "utils.h" // прототипы функций

int readInt()
{
    int num;
    while (scanf("%d", &num) != 1)
    {
        printf("Это не число! Введите ещё раз: ");
        while (getchar() != '\n');
    }
    while (getchar() != '\n');
    return num;
}

// проверяем, в диапазоне ли введенное число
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
void readString(char* ask, char* text, int size)
{
    printf("%s", ask);
    text[0] = '\0';
    fgets(text, size, stdin);
    int len = strlen(text);
    if (len > 0 && text[len - 1] == '\n')
    {
        text[len - 1] = '\0';
    }
    else if (len == size - 1)
    {
        while (getchar() != '\n');
    }
}

// добавляем часы и обновляем время
void addHours(int* day, int* hour, int hours)
{
    *hour = *hour + hours;
    *day = *day + *hour / HOURS_IN_DAY;
    *hour = *hour % HOURS_IN_DAY;
}

// выводим текущее время
void printTime(int day, int hour)
{
    printf("Текущее время: День %d, ", day);
    if (hour < 10)
    {
        printf("0");
    }
    printf("%d:00\n", hour);
}

// работаем определенное количество часов
void doWork(int* day, int* hour)
{
    int hours = readInRange("Сколько часов работать", 0, MAX_WORK_HOURS);
    addHours(day, hour, hours);
    printTime(*day, *hour);
}

// поиск имени
int findName(char names[][MAX_NAME_LEN], int count, char* name)
{
    for (int i = 0; i < count; i++)
    {
        if (strcmp(names[i], name) == 0)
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
        // 63 в формате = MAX_NAME_LEN - 1
        if (sscanf(line, "%63[^;];%d;%d;%63[^\n]", name, &start, &end, place) == NPC_FIELDS)
        {
            int index = findName(names, count, name);

            if (index == NOT_FOUND)
            {
                index = count;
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

// вывод расписания жителей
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

// количество часов до ближайших 02:00
int hoursUntilNight(int hour)
{
    if (hour <= NIGHT_HOUR)
    {
        return NIGHT_HOUR - hour;
    }

    return HOURS_IN_DAY - hour + NIGHT_HOUR;
}
void clearEffects(struct StatusEffects* effects)
{
    effects->stunned = 0;
    effects->bleed_turns = 0;
    effects->bleed_damage = 0;
}
void printEffects(FILE* out, struct StatusEffects* effects)
{
    fprintf(out, "Активные эффекты: ");

    if (effects->stunned == 0 &&
        effects->bleed_turns == 0)
    {
        fprintf(out, "Нет");
    }

    if (effects->stunned)
    {
        fprintf(out, "Оглушение ");
    }

    if (effects->bleed_turns > 0)
    {
        fprintf(out, "Кровотечение (%d хода, %d урона)",
                effects->bleed_turns,
                effects->bleed_damage);
    }

    fprintf(out, "\n");
}
// ожидание до наступления ночи
void doWait(int* day, int* hour)
{
    int max_hours = hoursUntilNight(*hour);

    if (max_hours == 0)
    {
        printf("Уже 02:00 ночи! Пора спать.\n");
        return;
    }

    printf("Можно подождать не более %d ч.\n", max_hours);

    int hours = readInRange("Сколько часов ждать?", 1, max_hours);

    addHours(day, hour, hours);

    printTime(*day, *hour);
}
