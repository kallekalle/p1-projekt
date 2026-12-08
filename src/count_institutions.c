#include "main_header.h"

// Counts the number of institutions in a given dataset.
int count_institutions(FILE *fi) {
    char line[1024];
    int count = 0;

    while (fgets(line, sizeof line, fi) != NULL) {
        if (strcmp(line, "\n") != 0 && strcmp(line, "\r\n") != 0) {
            count++;
        }
    }
    count--; // It also counts the headers in the file, so we need to subtract one from the count
    return count;
}
