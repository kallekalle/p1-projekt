#include "main_header.h"

bool versus_lowest_rank(child_t children[], int number_of_children, child_t *prop_child, institution_t *institution) {
    // int for placement of children in the ranking.
    int rank_lowest_child = -1; //Assigned -1 so an institution with 0 capacity doesn't create unassigned behaviour.
    int rank_prop_child = -1; // --//--
    long long lowest_child_cpr;


    // Searches through ranking array from bottom to placement of proposing child
    for (int i = institution->number_of_applicants - 1; i >= 0; i --) {
        if (institution->ranking[i].cpr == prop_child->cpr) {
            rank_prop_child = i;
            break;
        }
        // Else should not be possible, as the child has been ranked by the institution.
    }

    for (int i = institution->number_of_applicants - 1; i >= 0; i--) {
        if (institution->ranking[i].is_assigned == true) {
            rank_lowest_child = i;
            break;
        }
    }

    if (rank_prop_child < rank_lowest_child) {
        // Proposing child is ranked highest and thereby the lowest placement in the array
        // Change lowest ranked child is_assigned to false
        institution->ranking[rank_lowest_child].is_assigned = false;
        lowest_child_cpr = institution->ranking[rank_lowest_child].cpr;
        for (int i = 0; i < number_of_children; i++) {
            if (children[i].cpr == lowest_child_cpr) {
                children[i].assigned = -1;
                break;
            }
        }
        return true;
    } else {
        // Proposing child is ranked lowest
        return false;
    }
}