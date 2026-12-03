/*
 * utilities.c
 * Input and display helpers. Built into libutilities.a
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include "utilities.h"

#define LINE_SIZE 200

/* Throw away whatever is left on the current input line */
void clearInputBuffer(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* keep reading until the end of the line */
    }
}

/*
 * Reads one line from the keyboard (without the newline).
 * Returns:  1 = ok,  0 = input ended,  -1 = line was too long
 */
static int readLine(char *line, int size)
{
    if (fgets(line, size, stdin) == NULL) {
        return 0;
    }
    if (strchr(line, '\n') == NULL) {
        clearInputBuffer();          /* line did not fit, drop the rest */
        return -1;
    }
    line[strcspn(line, "\n")] = '\0';
    return 1;
}

/* Asks until the user types a whole number between min and max */
int readInt(const char *message, int min, int max)
{
    char line[LINE_SIZE];
    char *end;
    long value;
    int status;

    while (1) {
        printf("%s", message);
        status = readLine(line, LINE_SIZE);

        if (status == 0) {
            printf("\nInput ended. Exiting.\n");
            exit(1);
        }
        if (status < 0) {
            printf("Invalid input. Please enter a whole number.\n");
            continue;
        }

        value = strtol(line, &end, 10);
        if (end == line) {                       /* no digits at all */
            printf("Invalid input. Please enter a whole number.\n");
            continue;
        }
        while (isspace((unsigned char)*end)) {   /* allow trailing spaces */
            end++;
        }
        if (*end != '\0') {                      /* something like 12abc */
            printf("Invalid input. Please enter a whole number.\n");
            continue;
        }
        if (value < min || value > max) {
            printf("Please enter a number between %d and %d.\n", min, max);
            continue;
        }
        return (int)value;
    }
}

/* Asks until the user types a number that is at least min */
float readFloat(const char *message, float min)
{
    char line[LINE_SIZE];
    char *end;
    double value;
    int status;

    while (1) {
        printf("%s", message);
        status = readLine(line, LINE_SIZE);

        if (status == 0) {
            printf("\nInput ended. Exiting.\n");
            exit(1);
        }
        if (status < 0) {
            printf("Invalid input. Please enter a number.\n");
            continue;
        }

        value = strtod(line, &end);
        if (end == line) {
            printf("Invalid input. Please enter a number.\n");
            continue;
        }
        while (isspace((unsigned char)*end)) {
            end++;
        }
        if (*end != '\0') {
            printf("Invalid input. Please enter a number.\n");
            continue;
        }
        if (value < min) {
            printf("The value must be at least %.2f.\n", min);
            continue;
        }
        return (float)value;
    }
}

/*
 * Asks until the user types a valid text.
 * 'size' is the size of the 'value' array, so we never write past its end.
 * The text must not be empty and must not contain the '|' character
 * (because '|' is used as a separator in our data files).
 */
void readString(const char *message, char *value, int size)
{
    char line[LINE_SIZE];
    char *start;
    char *finish;
    int status;

    while (1) {
        printf("%s", message);
        status = readLine(line, LINE_SIZE);

        if (status == 0) {
            printf("\nInput ended. Exiting.\n");
            exit(1);
        }
        if (status < 0) {
            printf("Input is too long. Please try again.\n");
            continue;
        }

        /* remove spaces at the start and at the end */
        start = line;
        while (isspace((unsigned char)*start)) {
            start++;
        }
        finish = start + strlen(start);
        while (finish > start && isspace((unsigned char)*(finish - 1))) {
            finish--;
        }
        *finish = '\0';

        if (*start == '\0') {
            printf("This field cannot be empty.\n");
            continue;
        }
        if ((int)strlen(start) >= size) {
            printf("Too long. Maximum %d characters.\n", size - 1);
            continue;
        }
        if (strchr(start, '|') != NULL) {
            printf("The '|' character is not allowed.\n");
            continue;
        }

        strcpy(value, start);
        return;
    }
}

/*
 * Looks for 'id' in an array of ints (for example a list of slot numbers).
 * Returns the position of the id, or -1 if it is not there.
 */
int findRecordById(const void *records, int count, int id)
{
    const int *ids = (const int *)records;
    int i;

    for (i = 0; i < count; i++) {
        if (*(ids + i) == id) {
            return i;
        }
    }
    return -1;
}

/* Prints a line made of 'symbol' repeated 'length' times */
void printLine(char symbol, int length)
{
    int i;
    for (i = 0; i < length; i++) {
        putchar(symbol);
    }
    putchar('\n');
}

/* Prints a text progress bar such as:  Occupancy  [####........] 4/10 */
void displayProgressBar(const char *label, int value, int maximum)
{
    const int width = 20;
    int filled = 0;
    int i;

    if (maximum > 0) {
        filled = value * width / maximum;
    }
    if (filled > width) {
        filled = width;
    }
    if (filled < 0) {
        filled = 0;
    }

    printf("%-12s [", label);
    for (i = 0; i < width; i++) {
        putchar(i < filled ? '#' : '.');
    }
    printf("] %d/%d\n", value, maximum);
}

/* Changes every letter to capital letters */
void toUpperCase(char *text)
{
    while (*text != '\0') {
        *text = (char)toupper((unsigned char)*text);
        text++;
    }
}

/* Writes a time like 24-11-2026 14:30 into 'buffer' */
void formatTime(time_t t, char *buffer, int size)
{
    struct tm *info;

    if (t == 0) {
        snprintf(buffer, size, "-");
        return;
    }
    info = localtime(&t);
    if (info == NULL) {
        snprintf(buffer, size, "-");
        return;
    }
    strftime(buffer, size, "%d-%m-%Y %H:%M", info);
}
