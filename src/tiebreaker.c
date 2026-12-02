#include "main_header.h"


bool tiebreaker() {
    srand(time(NULL));
    // Makes randomvalue which will be given value 0 or 1
    int random_value = rand() % 2;

    // randomvalue determines which child is returned from the function.
    // The child returned is the one that gets the spot.
    if (random_value == 0) {
        return 0;
    } // (randomvalue == 1)
    return 1;
}