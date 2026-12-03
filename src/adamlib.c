#include "adamlib.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>
#include <float.h>
#include <math.h>


char *get_text(const char *prompt)
{
    printf("%s", prompt);

    int size = 16;
    int length = 0;

    char *string = malloc(size);

    if (string == NULL)
    {
        return NULL;
    }

    int c;

    while ((c = getchar()) != '\n' && c != EOF)
    {
        if (length + 1 >= size)
        {
            size *= 2;

            char *temp = realloc(string, size);

            if (temp == NULL)
            {
                free(string);
                return NULL;
            }

            string = temp;
        }

        string[length] = c;
        length++;
    }

    string[length] = '\0';

    return string;
}




int get_int(const char *prompt)
{
    char buffer[128];

    while (1)
    {
        printf("%s", prompt);

        if (fgets(buffer, sizeof(buffer), stdin) == NULL)
        {
            return 0;
        }

        char *end;
        errno = 0;

        long num = strtol(buffer, &end, 10);

        if (end == buffer || errno == ERANGE ||
            num < INT_MIN || num > INT_MAX)
        {
            printf("Invalid input. Try again.\n");
            continue;
        }

        while (*end == ' ' || *end == '\t' ||
               *end == '\n' || *end == '\r')
        {
            end++;
        }

        if (*end != '\0')
        {
            printf("Invalid input. Try again.\n");
            continue;
        }

        return (int) num;
    }
}

float get_float(const char *prompt)
{
    char buffer[128];

    while (1)
    {
        printf("%s", prompt);

        if (fgets(buffer, sizeof(buffer), stdin) == NULL)
        {
            return 0.0f;
        }

        char *end;
        errno = 0;

        float num = strtof(buffer, &end);

        if (end == buffer || errno == ERANGE || !isfinite(num))
        {
            printf("Invalid input. Try again.\n");
            continue;
        }

        while (*end == ' ' || *end == '\t' ||
               *end == '\n' || *end == '\r')
        {
            end++;
        }

        if (*end != '\0')
        {
            printf("Invalid input. Try again.\n");
            continue;
        }

        return num;
    }
}