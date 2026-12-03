#include "main_header.h"

void accept_or_reject (child_t children[], int number_of_children, child_t *prop_child, institution_t *institution) { //Note: changed to pointer, so the values are stored
    prop_child->next_choice ++; //Note: moved to top, since each proposal a child makes, should move their next_choice, regardless of acceptance or rejection.
    // If institution capacity - institution assigned count is higher than 0, then child is assigned.
    if (institution->capacity - institution->assigned_count > 0) {
        prop_child->assigned = institution->index;
        institution->assigned_count ++;
        // Change child assigned value to true under ranking in institution struct
        for (int i = institution->number_of_applicants - 1; i >= 0; i--) {
            // loop continues until child is found (Note: changed from i == 0 to i >= 0, so the loop actually starts)
            if (institution->ranking[i].cpr == prop_child->cpr) {
                institution->ranking[i].is_assigned = true;
            }
        }
        // If current capacity is 0, then the child is compared to the lowest ranked child currently assigned
    } else if (institution->capacity - institution->assigned_count == 0 && versus_lowest_rank(children, number_of_children, prop_child, institution) == true) {
        prop_child->assigned = institution->index;
        // Change child assigned value to true under ranking in institution struct
        for (int i = institution->number_of_applicants - 1; i >= 0; i--) { //Changed to i >= 0
            // loop continues until child is found
            if (institution->ranking[i].cpr == prop_child->cpr) {
                institution->ranking[i].is_assigned = true;
            }
        }
    }
}







