#include "main_header.h"

void accept_or_reject (child_t prop_child, institution_t institution) {


    if (institution.capacity - institution.assigned_count > 0) {
        // Assign proposing child to the institution via index
        prop_child.assigned = institution.index;
        institution.assigned_count++;
    } else if (institution.capacity - institution.assigned_count == 0 && versus_lowest_rank(prop_child, institution) == 1) {
        // Unassign the lowest ranked child and assign proposing child instead
        lowest_rank_child.assigned = -1;
        prop_child.assigned = institution.index;
        lowest_rank_child.next_choice++;
    } else {
       // Reject the proposing child
       prop_child.next_choice++;
    }
}