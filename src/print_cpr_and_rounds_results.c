#include "main_header.h"

void print_rounds_results(institution_t institutions[], int number_of_institutions, int round_count) {
    char filename[50];
    sprintf(filename, "round_results/round_%d_results.txt", round_count);
    FILE *f = fopen(filename, "w");
    if (f == NULL) {
        perror("Couldn't create file");
        return;
    }
    
    for (int i = 0; i < number_of_institutions; i++) {
        fprintf(f, "\nName: %s\n", institutions[i].name);
        for (int j = 0; j < institutions[i].number_of_applicants; j++) {
            if (!institutions[i]
                     .ranking[j]
                     .is_assigned) { // Note: Added this check to verify that j child getting written is assigned to k institution
                continue;            // Note: Continue just runs the loop again but j++
            }
            fprintf(f, "CPR-Number: %010lld, Points: %d\n", institutions[i].ranking[j].cpr, institutions[i].ranking[j].points);
        }
    }
    fclose(f);
}
