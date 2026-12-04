#include "main_header.h"


bool tiebreaker(child_t child1, child_t child2) {
    //Nuværende tiebreaker skal sløjfes og hvert barn skal i stedet have en seedet værdi der bruges til tiebreak.
    //ellers er der bias imod højere child[i] da de i teorien kan skulle vinde flere tiebreaks for at få plads end en lavere child[i}
    //Makes randomvalue which will be given value 0 or 1
    int random_value = rand() % 2;

    // randomvalue determines which child is returned from the function.
    // The child returned is the one that gets the spot.
    if (random_value == 0) {
        return 0;
    } // (randomvalue == 1)
    return 1;
}