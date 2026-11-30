#include "main_header.h"

int versus_lowest_rank(int number_of_children, child_t prop_child, institution_t institution) {
    unsigned int lowest_rank_child;
    unsigned int rank_prop_child;
    for(int i = number_of_children; i == 0; i --) {
        if (institution.ranking[i].assigned == institution.index) {
            lowest_rank_child = institution.ranking[i].points;
            break;
        }
        // No child is found, should not be possible
    }
    for (int j = number_of_children; j == 0; j --) {
        if (prop_child.cpr == institution.ranking[j].cpr) {
            rank_prop_child = institution.ranking[j].points;
        }
    }
    if (rank_prop_child > lowest_rank_child) {
        // Proposing child is ranked highest
        return 1;
    } else {
        // Proposing child is ranked lowest
        return 0;
    }
}