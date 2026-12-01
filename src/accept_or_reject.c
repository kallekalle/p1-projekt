#include "main_header.h"

void accept_or_reject (int number_of_children, child_t prop_child, institution_t institution) {
    // if institution capacity - institution assigned count is higher than 0, then child is assigned.
    if (institution.capacity - institution.assigned_count > 0) {
        prop_child.assigned = institution.index;
        institution.assigned_count ++;
    } else if (institution.capacity - institution.assigned_count == 0) {
        // if it is 0, then the child is compared to the lowest ranked child currently assigned
        // if that function returns one value the child is assigned, if it returns another it is rejected.
        if (versus_lowest_rank(prop_child, institution) == 0) {
            prop_child.assigned = institution.index;
        } else {
            // Proposing child is rejected
            prop_child.next_choice ++;
        }
    } else {
        // Proposing child is rejected
        prop_child.next_choice ++;
    }





}