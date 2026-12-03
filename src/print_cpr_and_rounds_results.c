#include "main_header.h"

void print_rounds_results(institution_t institutions[], int number_of_institutions, int round_count) {
    char filename[50];
    sprintf(filename, "round_results/round_%d_results.txt", round_count);
    FILE *f = fopen (filename, "w");
    if (f == NULL) {
        perror ("Couldn't create file");
        return;
    }
    for (int i = 0; i < number_of_institutions; i++) {
        fprintf (f, "Name: %s\n", institutions[i].name);
        for (int j = 0; j < institutions[i].number_of_applicants; j++) {
            if (!institutions[i].ranking[j].is_assigned) { //Note: Added this check to verify that j child getting written is assigned to k institution
                continue; //Note: Continue just runs the loop again but j++
            }
            long long new_cpr = institutions[i].ranking[j].cpr;
            int digit_counter = 0;
            int divider = 10;
            while (new_cpr > 0) { //Note: Changed <= 9 to > 0, because mesteren said so
                new_cpr /= divider;
                digit_counter++;
            }
            if (digit_counter == 9) {
                fprintf (f, "CPR-Number: 0%lld, Points: %d\n", institutions[i].ranking[j].cpr, institutions[i].ranking[j].points);
            } else
                fprintf (f, "CPR-Number: %lld, Points: %d\n", institutions[i].ranking[j].cpr, institutions[i].ranking[j].points);
        }
    }
fclose(f);
}
