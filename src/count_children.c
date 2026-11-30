#include "main_header.h"

int count_children(child_t child[]) {
    int count = 0;

    while (count < MAX_NUMBER_OF_CHILDREN && child[count].name[0] != '\0') {
        count++;
    }
    return count;
}
