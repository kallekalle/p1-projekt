#include "main_header.h"

void print_stats(child_t children[], institution_t institutions[], int number_of_children, int number_of_institutions) {
    //Printing the average preference.
    FILE *f = fopen("round_results/statistics.tsv", "w");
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

    //Printing the count and percentage of preferences in final assignment.
    int pref1_count = 0;
    int pref2_count = 0;
    int pref3_count = 0;
    int pref4_count = 0;
    int pref5_count = 0;
    int unassigned_count = 0;

    for (int i = 0; i < number_of_children; i++) {
        if (children[i].assigned != -1) {
            switch (children[i].next_choice) {
                case 1:
                    pref1_count++;
                    break;
                case 2:
                    pref2_count++;
                    break;
                case 3:
                    pref3_count++;
                    break;
                case 4:
                    pref4_count++;
                    break;
                case 5:
                    pref5_count++;
                    break;
                default:
                    perror("Child with incorrect next_choice");
                    exit(EXIT_FAILURE);
            }
        }
    }
    unassigned_count = number_of_children - assigned_count;
    double pref1_percent =pref1_count*100.0/number_of_children;
    double pref2_percent =pref2_count*100.0/number_of_children;
    double pref3_percent =pref3_count*100.0/number_of_children;
    double pref4_percent =pref4_count*100.0/number_of_children;
    double pref5_percent =pref5_count*100.0/number_of_children;
    double unassigned_percent = unassigned_count*100.0/number_of_children;



    fprintf(f,"\nCount and percentages:\n");
    fprintf(f,"First preference: %d, %.2lf%%\n"
              "Second preference: %d, %.2lf%%\n"
              "Third preference: %d, %.2lf%%\n"
              "Fourth preference: %d, %.2lf%%\n"
              "Fifth preference: %d, %.2lf%%\n"
              "Unassigned: %d, %.2lf%%\n",
              pref1_count, pref1_percent, pref2_count, pref2_percent,
              pref3_count, pref3_percent, pref4_count, pref4_percent,
              pref5_count, pref5_percent, unassigned_count, unassigned_percent);

    // TODO: Percentage of children print to file

    // TODO: How much capacity does each institution have left

    fprintf(f,"\nCapacity left at each institution that was applied to:\n");
    fprintf(f, "Index	Name	Count\n");
    for (int i = 0; i < number_of_institutions; i++) {
        if (institutions[i].assigned_count != 0) {
            fprintf(f,"%d	%s	%d\n",institutions[i].index, institutions[i].name, institutions[i].capacity - institutions[i].assigned_count);
        }
    }

    fprintf(f,"\nInstitutions that didn't get any assignments:\n");
    fprintf(f, "Index	Name\n");
    for (int i = 0; i < number_of_institutions; i++) {
        if (institutions[i].assigned_count == 0) {
            fprintf(f,"%d	%s\n",institutions[i].index, institutions[i].name);
        }
    }

    fprintf(f,"\nNumber of applicants per institution:\n");
    fprintf(f, "Index	Name	Count\n");
    for (int i = 0; i < number_of_institutions; i++) {
        fprintf(f,"%d	%s	%d\n",institutions[i].index, institutions[i].name, institutions[i].number_of_applicants);
    }

    fclose(f);
}