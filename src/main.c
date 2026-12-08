#include "main_header.h"

int main(void) {
    // srand skal seedes til et specifikt tal i endelig aflevering, grundet at kunne genskabe resultater.
    srand(67); // Seeds the tiebreaker function - done in main to actually be random.

    // Remove the round_results folder and remake it
    system("rm -r round_results");
    mkdir("round_results", 0755); // 0755 gives read/write/execute to the owner.

    FILE *input_file_children = file_choice();
    if (input_file_children == NULL) { // Checking if input dataset was found
        fprintf(stderr, "Error: Invalid file choice\n");
        exit(EXIT_FAILURE);
    }

    // As soon as the user selects a children file, the timer starts
    clock_t start = clock();

    FILE *input_file_institutions = fopen("institutions.tsv", "r");
    if (input_file_institutions == NULL) { // Checking if input dataset was found
        fprintf(stderr, "Error: Invalid file choice\n");
        exit(EXIT_FAILURE);
    }  
    // Calls the count functions with the selected input file to declare number_of_children and number_of_institutions.
    // When count_children is called, the entire file gets run-through, therefore we need to rewind it before reading from it.
    int number_of_children = count_children(input_file_children);
    int number_of_institutions = count_institutions(input_file_institutions);
    rewind(input_file_children);
    rewind(input_file_institutions);
    // Check if amount of children or institutions exceed constant caps.
    if (number_of_children > MAX_CHILDREN || number_of_institutions > MAX_INSTITUTIONS) {
        printf("Stack overflow: dataset too large");
        exit(EXIT_FAILURE);
    }

    char header[1024]; // Checks if the headers are readable - exits with a failure if not.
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
    // Skal størrelsen på arrays eventuelt ændres til number_of variablerne?
    static child_t children[MAX_CHILDREN];
    static institution_t institutions[MAX_INSTITUTIONS];

    // Initiates the file reading with the selected child file and the institutions file, along with the children and institutions struct
    // and the given number of kids and institutions
    read_from_file(input_file_children, input_file_institutions, children, institutions, number_of_children, number_of_institutions);

    fclose(input_file_children);
    fclose(input_file_institutions);

    //Check that all children's preferences are valid
    check_preferences(children, number_of_children, institutions, number_of_institutions);

    point_system(institutions, number_of_institutions, children, number_of_children);

    institution_list_child(institutions, number_of_institutions, number_of_children);

    deferred_acceptance(children, number_of_children, institutions, number_of_institutions);

    print_stats(children, institutions, number_of_children, number_of_institutions);

    // Stops the timer and calculates the time spent
    clock_t end = clock();
    double time_spent = (double)(end - start) / CLOCKS_PER_SEC;

    printf("\n\n\nChild assignment finished in %.5f seconds!\nCheck the \033[4mround_results\033[0m folder\n\n", time_spent);

    return 0;
}
