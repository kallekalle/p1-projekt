#include "main_header.h"

void print_unassigned(child_t children[], int number_of_children) {
    FILE *f = fopen("round_results/unassigned_children.txt", "w");
    if (f == NULL) {
        perror("Couldn't create file");
        return;
    }
    fprintf(f, "Unassigned children:\n");
    for (int i = 0; i < number_of_children; i++) {
        if (children[i].assigned == -1) {
            fprintf(f, "CPR-Number: %010lld\n  - Preferences in order: %d, %d, %d, %d, %d\n\n", children[i].cpr, children[i].preferences[0],
                    children[i].preferences[1], children[i].preferences[2], children[i].preferences[3], children[i].preferences[4]);
        }
    }
    fclose(f);
}
