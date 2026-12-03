/*
 * utilities.h
 * Small helper functions for input and display.
 * These are built into the static library libutilities.a
 */

#ifndef UTILITIES_H
#define UTILITIES_H

#include <time.h>

int readInt(const char *message, int min, int max);
float readFloat(const char *message, float min);
void readString(const char *message, char *value, int size);
void clearInputBuffer(void);
int findRecordById(const void *records, int count, int id);
void printLine(char symbol, int length);
void displayProgressBar(const char *label, int value, int maximum);

/* extra helpers */
void toUpperCase(char *text);
void formatTime(time_t t, char *buffer, int size);

#endif
