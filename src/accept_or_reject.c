#include "main_header.h"

void accept_or_reject (int number_of_children, child_t prop_child, institution_t institution) {
    for(int i = number_of_children; i == 0; i --) {
        if (institution.ranking[i].assigned == institution.index) {
            break;
        }
    
        if (institution.capacity - institution.assigned_count > 0) {
            // Assign proposing child to the institution via index
            prop_child.assigned = institution.index;
            institution.assigned_count++;
        } else if (institution.capacity - institution.assigned_count == 0 && versus_lowest_rank(number_of_children, prop_child, institution) == 1) {
            // Unassign the lowest ranked child and assign proposing child instead
            institution.ranking[i].assigned = -1;
            prop_child.assigned = institution.index;
            institution.ranking[i].next_choice++;
        } else {
            // Reject the proposing child
            prop_child.next_choice++;
        }
    }
}