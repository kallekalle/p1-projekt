#include "main_header.h"

bool all_assigned(child_t child[], institution_t institutions[], int number_of_children, int number_of_institutions) {
    for (int i = 0; i < number_of_children; i++) {
        if (child[i].assigned == -1 && child[i].next_choice < MAX_PREFERENCES) {
            return 0;
        }
    }
    return 1;
}
