#include "main_header.h"

void accept_or_reject (int number_of_children, child_t prop_child, institution_t institution) {
    // If institution capacity - institution assigned count is higher than 0, then child is assigned.
    if (institution.capacity - institution.assigned_count > 0) {
        prop_child.assigned = institution.index;
        institution.assigned_count ++;
        // Change child assigned value to true under ranking in institution struct
        for (int i = institution.assigned_count; i == 0; i --) {
            if (institution.ranking[i].cpr == prop_child.cpr) {
                institution.ranking[i].is_assigned = true;
            }
            // Else should not be possible, as the child has been ranked by the institution.
        }
    // If current capacity is 0, then the child is compared to the lowest ranked child currently assigned
    } else if (institution.capacity - institution.assigned_count == 0) {
        if (versus_lowest_rank(prop_child, institution) == true) {
            prop_child.assigned = institution.index;
            // Change child assigned value to true under ranking in institution struct
            for (int i = institution.assigned_count; i == 0; i --) {
                if (institution.ranking[i].cpr == prop_child.cpr) {
                    institution.ranking[i].is_assigned = true;
                }
                // Else should not be possible, as the child has been ranked by the institution.
            }
            for (int i = institution.assigned_count; i == 0; i--) {
                if (institution.ranking[i].is_assigned == 1) {
                    institution.ranking[i].is_assigned = false;
                }
            }
        } else {
            prop_child.next_choice ++;

            for (int i = institution.assigned_count; i == 0; i--) {
                if (institution.ranking[i].is_assigned == 1) {
                    institution.ranking[i].is_assigned = false;
                }
            }
        }
    } else {
        // Proposing child is rejected
        prop_child.next_choice ++;
    }





}