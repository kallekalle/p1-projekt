#include "main_header.h"

// Picks a random winner between two children, if they are tied in points.
bool tiebreaker(child_assigned_t *child1, child_assigned_t *child2) {
    if (child1->tiebreaker_value < child2->tiebreaker_value) {
        return 0;
    }
    if (child1->tiebreaker_value == child2->tiebreaker_value) {
        int tiebreaker_value = rand() % 2;
        if (tiebreaker_value == 0) {
            return 0;
        }
        return 1;
    }
    return 1;
}