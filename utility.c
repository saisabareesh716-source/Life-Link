#include "bloodbank.h"
#include <stdlib.h>
#include <string.h>

int readInt(const char *prompt)
{
    char line[100];
    char *end;
    long value;

    while (1) {
        printf("%s", prompt);
        if (fgets(line, sizeof(line), stdin) == NULL) {
            return 0;
        }

        value = strtol(line, &end, 10);
        if (end != line) {
            while (*end == ' ' || *end == '\t' || *end == '\n' || *end == '\r') {
                end++;
            }
            if (*end == '\0' && value >= -2147483647L && value <= 2147483647L) {
                return (int)value;
            }
        }
        printf("Please enter a valid whole number.\n");
    }
}

void readLine(const char *prompt, char *buffer, int size)
{
    size_t length;

    printf("%s", prompt);
    if (fgets(buffer, size, stdin) == NULL) {
        buffer[0] = '\0';
        return;
    }

    length = strlen(buffer);
    if (length > 0 && buffer[length - 1] == '\n') {
        buffer[length - 1] = '\0';
    } else {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
            /* Discard extra characters. */
        }
    }
}
