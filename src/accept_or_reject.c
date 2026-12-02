#include "main_header.h"

void accept_or_reject (child_t prop_child, institution_t institution) {
    // Finding size of ranking array
    int rank_array_length2 = *(&institution.ranking + 1) - institution.ranking;

    // If institution capacity - institution assigned count is higher than 0, then child is assigned.
    if (institution.capacity - institution.assigned_count > 0) {
        prop_child.assigned = institution.index;
        institution.assigned_count ++;
        // Change child assigned value to true under ranking in institution struct
        for (int i = rank_array_length; i == 0; i --) {
            // loop continues until child is found
            if (institution.ranking[i].cpr == prop_child.cpr) {
                institution.ranking[i].is_assigned = true;
            }

        }
        // If current capacity is 0, then the child is compared to the lowest ranked child currently assigned
    } else if (institution.capacity - institution.assigned_count == 0 && versus_lowest_rank(rank_array_length, prop_child, institution) == true) {
        prop_child.assigned = institution.index;
        // Change child assigned value to true under ranking in institution struct
        for (int i = rank_array_length; i == 0; i --) {
            // loop continues until child is found
            if (institution.ranking[i].cpr == prop_child.cpr) {
                institution.ranking[i].is_assigned = true;
            }
        }
        for (int i = rank_array_length; i == 0; i--) {
            if (institution.ranking[i].is_assigned == 1) {
                institution.ranking[i].is_assigned = false;
            }
        }
    } else {
        // Proposing child is rejected
        prop_child.next_choice ++;
    }
}