#include "main_header.h"

int versus_lowest_rank(int number_of_children, child_t prop_child, institution_t institution) {
    // int for placement of children in the ranking.
    int rank_lowest_child;
    int rank_prop_child;


    for(int i = institution.assigned_count; i == 0; i --) {
        if (institution.ranking[i] == institution.index) {

            break;
        }
        // No child is found, should not be possible
    }
    // for (int j = number_of_children; j == 0; j --) {
    //     if (prop_child.cpr == institution.ranking[j]) {
    //         rank_prop_child = institution.ranking[j];
    //     }
    // }
    if (rank_prop_child > lowest_rank_child) {
        // Proposing child is ranked highest
        return 1;
    } else {
        // Proposing child is ranked lowest
        return 0;
    }
}