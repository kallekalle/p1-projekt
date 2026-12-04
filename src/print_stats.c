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
        if (children[i].assigned != -1) {
            average += children[i].next_choice;
            assigned_count++;
        } 
    }
    average /= assigned_count;
    fprintf(f, "%0.2lf \n", average);

    double pref1 = 0;
    double pref2 = 0;
    double pref3 = 0;
    double pref4 = 0;
    double pref5 = 0;
    double unassigned = 0;

    for (int i = 0; i < number_of_children; i++) {
        if (children[i].assigned != -1) {
            switch (children[i].next_choice) {
                case 1:
                    pref1++;
                    break;
                case 2:
                    pref2++;
                    break;
                case 3:
                    pref3++;
                    break;
                case 4:
                    pref4++;
                    break;
                case 5:
                    pref5++;
                    break;
                default:
                    perror("Child with incorrect next_choice");
                    exit(EXIT_FAILURE);
            }
        }
    }
    unassigned = number_of_children - assigned_count;
    pref1 =pref1/number_of_children*100;
    pref2 =pref2/number_of_children*100;
    pref3 =pref3/number_of_children*100;
    pref4 =pref4/number_of_children*100;
    pref5 =pref5/number_of_children*100;
    unassigned =unassigned/number_of_children*100;



    printf("Percentages:\n");
    printf("%.2lf %%\n %.2lf %%\n %.2lf %%\n %.2lf %%\n %.2lf %%\n %.2lf %%\n", pref1, pref2, pref3, pref4, pref5, unassigned);

    // TODO: Percentage of children print to file

    // TODO: How much capacity does each institution have left

    fclose(f);
}
