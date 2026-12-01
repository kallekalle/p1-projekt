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
        fprintf(stderr, "Kunne ikke læse overskriften\n");
        fclose(input_file);
        return EXIT_FAILURE;
    }

    printf("Name\tCPR-number\tSibling institution index (-1 = none)\tPreferences 1-5\tSpecial needs (true or false)\tApplication date "
           "(DDMMYYYY)\n");

    read_from_file(input_file);
    // Prints the first 10 children to test that it works
    // for (int i = 0; i < 10; i++) {
    //     read_from_file(input_file);
    //     print_child(input_child);
    // }
    // printf("%d", );

    fclose(input_file);
    return 0;
}
