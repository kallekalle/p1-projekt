#include "main_header.h"

void institution_list_child(institution_t institutions[], int number_of_institutions, child_assigned_t children[], int number_of_children) {
    for (int k = 0; k < number_of_institutions; k++) {
        int currently_ranked = 0;
        // In the part below, child index 'i' gets copied in to institution 'i's
        // list
        for (int i = 0; i < institutions[k].number_of_applicants; i++) {

            institutions[k].ranking[currently_ranked].cpr = institutions[k].child_with_points[i].cpr;
            institutions[k].ranking[currently_ranked].points = institutions[k].child_with_points[i].points;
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
                    if (tiebreaker() == 1) {
                        // Tie breaker runs and picks a child
                        child_assigned_t temp = institutions[k].ranking[a];
                        institutions[k].ranking[a] = institutions[k].ranking[b];
                        institutions[k].ranking[b] = temp;
                    }
                }
            }
        }
    }
}