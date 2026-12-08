#include "main_header.h"

// Counts the number of children in a given dataset.
int count_children(FILE *fc) {
    char line[1024];
    int count = 0;

    while (fgets(line, sizeof line, fc) != NULL) {
        if (strcmp(line, "\n") != 0 && strcmp(line, "\r\n") != 0) {
            count++;
        }
    }
    count--; // It also counts the headers in the file, so we need to subtract one from the count
    return count;
}
