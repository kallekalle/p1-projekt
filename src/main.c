#include "main_header.h"

int main(void) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    FILE *input_file_children = file_choice();
    FILE *input_file_institutions = fopen("institutions.tsv", "r");

    char header[1024];
    // Checks if the headers are readable - exits if not
    int number_of_children = count_children(input_file_children);

    rewind(input_file_children);
    if (fgets(header, sizeof header, input_file_children) == NULL) {
        fprintf(stderr, "Could not read the header\n");
        fclose(input_file_children);
        return EXIT_FAILURE;
    }
    child_t children[MAX_CHILDREN];
    institution_t institutions[MAX_INSTITUTIONS];

    /*
    lav en int i main der kalder count children funktionen og får antallet af børn
    så modificer read_from_file så det antal børn sendes med videre og for-løkken der i
    så læser det antal børn
    */


    read_from_file(input_file_children, input_file_institutions, children, institutions, number_of_children);

    // Test line:
    // printf("%s\n", children[49].name);

    // printf("%d\n", childcount);

    printf("Name\tCPR-number\tSibling institution index (-1 = none)\tPreferences 1-5\tSpecial needs (true or false)\tApplication date "
           "(DDMMYYYY)\n");


    // Prints the first 10 children to test that it works
    // for (int i = 0; i < 10; i++) {
    //     read_from_file(input_file);
    //     print_child(input_child);
    // }
    // printf("%d", );

    fclose(input_file_children);
    fclose(input_file_institutions);
    return 0;
}
