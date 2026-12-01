#include "main_header.h"

int versus_lowest_rank(int number_of_children, child_t prop_child, institution_t institution) {
    // int for placement of children in the ranking.
    int rank_lowest_child;
    int rank_prop_child;

    // Searches through ranking array from buttom to placement of proposing child
    for (int i = institution.assigned_count; i == 0; i --) {
        if (institution.ranking[i] == prop_child.cpr) {
            rank_prop_child =  i;
            break;
        }
        // Else should not be possible, as the child has been ranked by the institution.
    }

    for (int i) 

    if (rank_prop_child > rank_lowest_child) {
        // Proposing child is ranked highest
        return 1;
    } else {
        // Proposing child is ranked lowest
        return 0;
    }
}