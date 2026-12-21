#ifndef UTILS_H
#define UTILS_H

#define START_DAY 1
#define START_HOUR 8
#define HOURS_IN_DAY 24
#define MAX_WORK_HOURS 1000

#include <stdio.h>

#define MAX_NAME_LEN 64
#define LINE_LEN 128
#define NOT_FOUND -1
#define MAX_NPC 20
#define NPC_FIELDS 4
#define INPUT_FILE "input.txt"
#define OUTPUT_FILE "output.txt"
#define NIGHT_HOUR 2

int readInt();
int readInRange(char* ask, int min, int max);
void readString(char* ask, char* text, int size);

void addHours(int* day, int* hour, int hours);
void printTime(int day, int hour);
void doWork(int* day, int* hour);

int findName(char names[][MAX_NAME_LEN], int count, char* name);
int buildSchedule(FILE* file, int hour, char names[][MAX_NAME_LEN], char places[][MAX_NAME_LEN], int busy[]);
void printSchedule(FILE* out, int hour, char names[][MAX_NAME_LEN], char places[][MAX_NAME_LEN], int busy[], int count);
void doSchedule(int hour);

int hoursUntilNight(int hour);
void doWait(int* day, int* hour);
struct StatusEffects
{
    int stunned;
    int bleed_turns;
    int bleed_damage;
};
void clearEffects(struct StatusEffects* effects);
void printEffects(FILE* out, struct StatusEffects* effects);
#endif