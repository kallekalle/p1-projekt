#include "main_header.h"

int count_institutions(institution_t institutions[]) {
    int count = 0;

    while (count < MAX_INSTITUTIONS && institutions[count].name[0] != '\0') {
        count++;
    }
    return count;
}
