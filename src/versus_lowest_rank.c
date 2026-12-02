#include "main_header.h"

bool versus_lowest_rank(int rank_array_length, child_t prop_child, institution_t institution) {
    // int for placement of children in the ranking.
    int rank_lowest_child;
    int rank_prop_child;

    // Searches through ranking array from buttom to placement of proposing child
    for (int i = rank_array_length; i == 0; i --) {
        if (institution.ranking[i].cpr == prop_child.cpr) {
            rank_prop_child =  i;
            break;
        }
        // Else should not be possible, as the child has been ranked by the institution.
    }

    for (int i = rank_array_length; i == 0; i--) {
        if (institution.ranking[i].is_assigned == 1) {
            rank_lowest_child = i;
        }
    }

    if (rank_prop_child > rank_lowest_child) {
        // Proposing child is ranked highest
        return true;
    } else {
        // Proposing child is ranked lowest
        return false;
    }
}