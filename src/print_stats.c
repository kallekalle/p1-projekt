#include "main_header.h"

void print_stats(child_t children[], institution_t institutions[], int number_of_children, int number_of_institutions) {
    FILE *f = fopen("round_results/statistics.txt", "w");
    if (f == NULL) {
        perror("Couldn't create file");
        return;
    }
    fprintf(f,"Average preference of assigned institution: ");
    double average = 0;
    int assigned_count = 0;
    for (int i = 0; i < number_of_children; i++) {
        if (children[i].next_choice != 6) {
            average += children[i].next_choice;
            assigned_count++;
        } 
    }
    average /= assigned_count;
    fprintf(f, "%0.2lf \n", average);
    fclose(f);

    // TODO: Percentage of children who were assigned to their first priority
}
