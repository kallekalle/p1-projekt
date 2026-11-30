#include "main_header.h"

void proposal(child_t child[], institution_t institutions[], int number_of_children, int number_of_institutions) {

    // child_t tentative_array[] = institution_t.capacity - institution_t.assigned_count;

    /*
    if child_t.next_choice != round counter && not in tentative array
    THEN reconsider the child

    */

    while (bool all_assigned() == 0)
        for (int k = 0; k < number_of_institutions; k++) {
            for (int i = 0; i < number_of_children; i++) {
                if (child[i].assigned == -1) {
                    accept_or_reject(child[i], insti)
                }
                // if child has an institution, then nothing happens
                // else check if assigned == -1
            }
        }
}

                // for (int j = 0; j < 5; j++) {
                //     if (child[i].preferences[j] == institutions[k].index) {
                //     }
                // }