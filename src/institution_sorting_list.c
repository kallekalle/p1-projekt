#include "main_header.h"

void institution_list_child(institution_t institutions[], int number_of_institutions, child_t children[], int number_of_children) {
    for (int k = 0; k < number_of_institutions; k++) {
        int currently_ranked = 0;
        // In the part below, child index 'i' gets copied in to institution 'i's
        // list
        for (int i = 0; i < number_of_children; i++) {
            int r = currently_ranked;
            int temp_rank;

            institutions[k].ranking[r].cpr = children[i].cpr;
            currently_ranked++;
        }
        for (int round = 0; round < currently_ranked - 1; round++) {
            for (int a = 0; a < currently_ranked - 1 - round; a++) {
                int b = a + 1;

                if (institutions[k].ranking[b].points > institutions[k].ranking[a].points) {
                    child_assigned_t temp = institutions[k].ranking[a];
                    institutions[k].ranking[a] = institutions[k].ranking[b];
                    institutions[k].ranking[b] = temp;
                }

                else if (institutions[k].ranking[b].points == institutions[k].ranking[a].points) {
                    child_assigned_t child_1 = institutions[k].ranking[a];
                    child_assigned_t child_2 = institutions[k].ranking[b];

                    child_assigned_t winner = tiebreaker(child_1, child_2);

                    if (strcmp(winner.cpr, child_1.cpr) != 0) {
                        // If child 2 wins, then child 2 has to be ranked before
                        // child 1
                        child_t temp = institutions[k].ranking[a];
                        institutions[k].ranking[a] = institutions[k].ranking[b];
                        institutions[k].ranking[b] = temp;
                    }
                }
            }
        }
    }
}