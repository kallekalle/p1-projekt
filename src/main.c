#include "main_header.h"

int main(void) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    FILE *input_file_children = file_choice();
    FILE *input_file_institutions = fopen("institutions.tsv", "r");

    // Calls the count_children function with the selected input file to declare number_of_children with the current
    int number_of_children = count_children(input_file_children);
    // When count_children is called, the entire file gets run-through, therefore we need to rewind it before reading from it
    rewind(input_file_children);

    // Same principle here...
    int number_of_institutions = count_institutions(input_file_institutions);
    rewind(input_file_institutions);

    char header[1024]; // Checks if the headers are readable - exits if not
    if (fgets(header, sizeof header, input_file_children) == NULL) {
        fprintf(stderr, "Could not read the header in children dataset\n");
        fclose(input_file_children);
        return EXIT_FAILURE;
    }
    if (fgets(header, sizeof header, input_file_institutions) == NULL) {
        fprintf(stderr, "Could not read the header in institutions dataset\n");
        fclose(input_file_institutions);
        return EXIT_FAILURE;
    }

    static child_t children[MAX_CHILDREN];
    static institution_t institutions[MAX_INSTITUTIONS];

    // Initiates the file reading with the selected child file and the institutions file, along with the children and institutions struct
    // and the given number of kids and institutions
    read_from_file(input_file_children, input_file_institutions, children, institutions, number_of_children, number_of_institutions);

    // Prints the headers of the data file
    printf("Name\tCPR-number\tSibling institution index (-1 = none)\tPreferences 1-5\tSpecial needs (true or false)\tApplication date "
           "(DDMMYYYY)\n");

    // Closes the files
    fclose(input_file_children);
    fclose(input_file_institutions);

    point_system(institutions, number_of_institutions, children, number_of_children);
    /*
    for (int i = 0; i < number_of_institutions; i++) {
        printf("\n\n%s\n", institutions[i].name);
        for (int j = 0; j < institutions[i].number_of_applicants; j++) {
            printf("%d\n", institutions[i].child_with_points[j].points);
        }
    }
    */
    // Call sorting function
    /*
    institution_list_child(institutions, number_of_institutions, number_of_children);
    for (int i = 0; i < number_of_institutions; i++) {
        printf("\n\n%s\n", institutions[i].name);
        for (int j = 0; j < institutions[i].number_of_applicants; j++) {
            printf("%010lld %d\n", institutions[i].ranking[j].cpr, institutions[i].ranking[j].points);
        }
    }
    */
    // Make loop with accept_or_reject with rounds that check for all not_assigned does their next choice match the round +1
    while (all_assigned(children, institutions, number_of_children, number_of_institutions) == false) {
    int i = 0;
        while (i < number_of_institutions) {
            int j = 0;
            while (j < number_of_children) {
                accept_or_reject(children[j], institutions[i]) {

                }
            }
        }
    }


    // Call functions for print_output at the end of each round


    return 0;
}
