#include "main_header.h"

/*
This function checks whether or not a child's preferences actually are valid indexes in the institutions list
If not, it exits with an error message.
*/

void check_preferences(child_t children[], int number_of_children, institution_t institution[], int number_of_institutions) {
    for (int i = 0; i < number_of_children; i++) {
        for (int j = 0; j < MAX_PREFERENCES;j++ ) {
            int found = 0;
            for (int k = 0; k < number_of_institutions; k++) {
            if (children[i].preferences[j] == institution[k].index) {
                found = 1;
                break;
            }
            }
            if (found != 1) {
                printf("Error in preferences of child with CPR: %010lld\nInvalid preference index\n",children[i].cpr);
                exit(EXIT_FAILURE);
            }
        }
    }
}