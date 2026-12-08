#include "main_header.h"

// Scans the children and institutions from files into structs.
void read_from_file(FILE *fc, FILE *fi, child_t children[], institution_t institutions[], int number_of_children,
                    int number_of_institutions) {
    char line[1024];
    /* Checks if the next line in children.tsv is NULL - if it is,
     * it then prints an error message and exits.
     * When this if-statement is evaluated, the variable 'line' already
     * gets assigned the contents of the file. Therefore we can sscanf
     * directly on 'line' thereafter, and assign the data to the other
     * variables.
     */

    for (int i = 0; i < number_of_children; i++) {
        do { // Keeps reading the file, until it finds a line with actual content (that isn't a newline)
            if (fgets(line, sizeof line, fc) == NULL) {
                printf("Could not read next row in children.tsv\n");
                exit(EXIT_FAILURE);
            }
        } while (strcmp(line, "\n") == 0 || strcmp(line, "\r\n") == 0);

        children[i].assigned = -1;
        children[i].next_choice = 0;

        int fields = sscanf(line,
                            "%63[^\t\r\n]%*1[\t]%10lld%*1[\t]%d%*1[\t]"
                            "%d%*1[\t]%d%*1[\t]%d%*1[\t]%d%*1[\t]%d%*1[\t]%d%*1[\t]%d",
                            children[i].name, &children[i].cpr, &children[i].siblings, &children[i].preferences[0],
                            &children[i].preferences[1], &children[i].preferences[2], &children[i].preferences[3],
                            &children[i].preferences[4], &children[i].specialneeds, &children[i].application_date);

        if (fields != 10) {
            fprintf(stderr, "Could not read all fields for the child\n");
            exit(EXIT_FAILURE);
        }
    }

    for (int i = 0; i < number_of_institutions; i++) {
        do {
            if (fgets(line, sizeof line, fi) == NULL) {
                printf("Could not read next row in institutions.tsv\n");
                exit(EXIT_FAILURE);
            }
        } while (strcmp(line, "\n") == 0 || strcmp(line, "\r\n") == 0);

        institutions[i].assigned_count = 0;

        int fields =
            sscanf(line, "%d%*1[\t]%63[^\t\r\n]%*1[\t]%d", &institutions[i].index, institutions[i].name, &institutions[i].capacity);

        if (fields != 3) {
            fprintf(stderr, "Could not read all fields for the institution\n");
            exit(EXIT_FAILURE);
        }
    }
}
