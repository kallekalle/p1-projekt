#include "main_header.h"

// DA-loop, that runs until everyone is either assigned or has applied to all their preferences.
void deferred_acceptance(child_t children[], int number_of_children, institution_t institutions[], int number_of_institutions) {
    int round_count = 0;

    while (all_assigned(children, institutions, number_of_children, number_of_institutions) == false) {
        for (int i = 0; i < number_of_children; i++) {
            // Verify child i is not assigned and has not already applied to all their preferences.
            if (children[i].assigned == -1 && children[i].next_choice < MAX_PREFERENCES) {
                for (int j = 0; j < number_of_institutions; j++) {
                    if (children[i].preferences[children[i].next_choice] ==
                        institutions[j].index) { // finds institution that matches child's preference
                        accept_or_reject(children, number_of_children, &children[i], &institutions[j]);
                        break;
                    }
                }
            }
        }
        round_count++;
        print_rounds_results(institutions, number_of_institutions, round_count);
    }
    print_unassigned(children, number_of_children);
}
