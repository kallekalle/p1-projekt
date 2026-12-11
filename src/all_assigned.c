#include "main_header.h"

bool all_assigned(child_t child[], int number_of_children) {
    for (int i = 0; i < number_of_children; i++) {
        if (child[i].assigned == -1 && child[i].next_choice < MAX_PREFERENCES) {
            return 0;
        }
    }
    return 1;
}
