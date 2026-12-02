#include "main_header.h"

int count_institutions(FILE *fi) {
    char line[1024];
    int count = 0;

    while (fgets(line, sizeof line, fi) != NULL) {
        count++;
    }
    count--;
    return count;
}
