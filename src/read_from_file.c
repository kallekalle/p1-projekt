#include "main_header.h"

void read_from_file(FILE *fc, FILE *fi, child_t children[], institution_t institutions[], int number_of_children) {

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
        fgets(line, sizeof line, fc);

        int fields = sscanf(line,
                            "%63[^\t\r\n]%*1[\t]%10[0-9]%*1[\t]%d%*1[\t]"
                            "%d%*1[\t]%d%*1[\t]%d%*1[\t]%d%*1[\t]%d%*1[\t]%d%*1[\t]%d",
                            children[i].name, children[i].cpr, &children[i].siblings, &children[i].preferences[0],
                            &children[i].preferences[1], &children[i].preferences[2], &children[i].preferences[3],
                            &children[i].preferences[4], &children[i].specialneeds, &children[i].application_date);
        // Test print:
        printf("%d %s\n", i, children[i].cpr);
        if (fields != 10) {
            fprintf(stderr, "Could not read all fields for the child\n");
            exit(EXIT_FAILURE);
        }
    }

    for (int i = 0; i < MAX_INSTITUTIONS; i++) {
        fgets(line2, sizeof line2, fi);

        int fields = sscanf(line2,
                            "%d[^!0-9]%*1[\t]%63[^\t\r\n]%*1[\t]%d[^!0-9]",
                            &institutions[i].index, institutions[i].name, &institutions[i].capacity);
        // Test print:
        printf("%d %d\n", i, institutions[i].index);
        // if (fields != 3) {
        //     fprintf(stderr, "Could not read all fields for the institution\n");
        //     exit(EXIT_FAILURE);
        // }
    }

    // sidste test
    printf("SIDSTE TEST: hugo nguyens cpr nr %s \n\n", children[33].cpr);


}
