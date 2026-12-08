#include "main_header.h"

void read_from_file(FILE *fc, FILE *fi, child_t children[], institution_t institutions[], int number_of_children,
                    int number_of_institutions) {

    /* Todo: Lave et array af børn (vores struct) som alle værdier fra filen bliver skrevet ind i,
     * ved hjælp af et for loop. Vi skal bruge malloc til dette array, så det kan bruges udenfor
     * denne funktion.
     * Todo: scan institutioner ind
     */
    char line[1024];
    char line2[1024];
    /* Checks if the next line in children.tsv is NULL - if it is,
     * it then prints an error message and exits.
     * When this if-statement is evaluated, the variable 'line' already
     * gets assigned the contents of the file. Therefore we can sscanf
     * directly on 'line' thereafter, and assign the data to the other
     * variables.
     */

    for (int i = 0; i < number_of_children; i++) {
        if (fgets(line, sizeof line, fc) == NULL) {
            printf("Could not read next row in children.tsv\n");
            exit(EXIT_FAILURE);
        }
        children[i].assigned = -1;
        children[i].next_choice = 0;
        int fields = sscanf(line,
                            "%63[^\t\r\n]%*1[\t]%10lld%*1[\t]%d%*1[\t]"
                            "%d%*1[\t]%d%*1[\t]%d%*1[\t]%d%*1[\t]%d%*1[\t]%d%*1[\t]%d",
                            children[i].name, &children[i].cpr, &children[i].siblings, &children[i].preferences[0],
                            &children[i].preferences[1], &children[i].preferences[2], &children[i].preferences[3],
                            &children[i].preferences[4], &children[i].specialneeds, &children[i].application_date);
        // Test print:
        if (fields != 10) {
            fprintf(stderr, "Could not read all fields for the child\n");
            exit(EXIT_FAILURE);
        }
    }

    for (int i = 0; i < number_of_institutions; i++) {
        fgets(line2, sizeof line2, fi);
        institutions[i].assigned_count = 0;
        int fields =
            sscanf(line2, "%d%*1[\t]%63[^\t\r\n]%*1[\t]%d", &institutions[i].index, institutions[i].name, &institutions[i].capacity);
        // Test print:
        if (fields != 3) {
            fprintf(stderr, "Could not read all fields for the institution\n");
            exit(EXIT_FAILURE);
        }
    }
}
