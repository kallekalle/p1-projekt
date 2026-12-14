#include "main_header.h"
#ifdef _WIN32
#include <direct.h>
#endif

int main(void) {
    srand(67); // Uses a fixed seed so distribution outcomes are reproducable.

// Deletes the previous round results. 0755 gives read/write/execute perms.
#ifdef _WIN32
    system("rmdir /s /q round_results");
    _mkdir("round_results");
#else
    system("rm -r round_results");
    mkdir("round_results", 0755);
#endif

    FILE *input_file_children = file_choice();
    if (input_file_children == NULL) { // Checking if input dataset was found
        fprintf(stderr, "Error: Invalid file choice\n");
        exit(EXIT_FAILURE);
    }

    // Starts a timer, so we can calculate how long the algorithm takes to
    // complete.
    clock_t start = clock();

    FILE *input_file_institutions = fopen("institutions.tsv", "r");
    if (input_file_institutions ==
        NULL) { // Checking if input dataset was found
        fprintf(stderr,
                "Error: institutions.tsv is unreadable/does not exist\n");
        exit(EXIT_FAILURE);
    }

    int number_of_children = count_children(input_file_children);
    int number_of_institutions = count_institutions(input_file_institutions);
    // When count_children is called, the entire file gets run-through,
    // therefore we need to rewind it before reading from it.
    rewind(input_file_children);
    rewind(input_file_institutions);

    // Check if amount of children or institutions exceed constant caps.
    if (number_of_children > MAX_CHILDREN ||
        number_of_institutions > MAX_INSTITUTIONS) {
        printf("Stack overflow: Dataset too large");
        exit(EXIT_FAILURE);
    }

    char header[1024]; // Checks if the headers are readable - exits with a
                       // failure if not.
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
    //Memory allocation to the arrays of children and institutions
    child_t *children = calloc(number_of_children, sizeof(child_t));
    institution_t *institutions = calloc(number_of_institutions, sizeof(institution_t));
    if (children == NULL || institutions == NULL) {
        fprintf(stderr, "Error: Not enough memory\n");
        exit(EXIT_FAILURE);
    }

    // Initiates the file reading with the selected child file and the
    // institutions file, along with the children and institutions struct and
    // the given number of kids and institutions.
    read_from_file(input_file_children, input_file_institutions, children,
                   institutions, number_of_children, number_of_institutions);
    fclose(input_file_children);
    fclose(input_file_institutions);

    check_preferences(children, number_of_children, institutions,
                      number_of_institutions);
    point_system(institutions, number_of_institutions, children,
                 number_of_children);
    institution_list_child(institutions, number_of_institutions,
                           number_of_children);
    deferred_acceptance(children, number_of_children, institutions,
                        number_of_institutions);
    print_stats(children, institutions, number_of_children,
                number_of_institutions);

    // Stops the timer and calculates the time spent.
    clock_t end = clock();
    double time_spent = (double)(end - start) / CLOCKS_PER_SEC;

    printf("\n\n\nChild assignment finished in %.5f seconds!\nCheck the "
           "\033[4mround_results\033[0m folder\n\n",
           time_spent);
    if (run_tests)
    testing();

    free(children);
    free(institutions);
    return 0;
}
