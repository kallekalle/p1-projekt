#include "main_header.h"

int main(void) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    FILE *input_file = file_choice();

    char header[1024];
    // Checks if the headers are readable - exits if not
    if (fgets(header, sizeof header, input_file) == NULL) {
        fprintf(stderr, "Could not read the header\n");
        fclose(input_file);
        return EXIT_FAILURE;
    }
    child_t children[MAX_NUMBER_OF_CHILDREN];
    read_from_file(input_file, children);

    // Test line:
    printf("%s\n", children[49].name);

    printf("Name\tCPR-number\tSibling institution index (-1 = none)\tPreferences 1-5\tSpecial needs (true or false)\tApplication date "
           "(DDMMYYYY)\n");


    // Prints the first 10 children to test that it works
    // for (int i = 0; i < 10; i++) {
    //     read_from_file(input_file);
    //     print_child(input_child);
    // }
    // printf("%d", );

    fclose(input_file);
    return 0;
}
