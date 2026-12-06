#include "main_header.h"


/*
Vi skal bruge det her library: #include <dirent.h>
noget a la det her...


#include <dirent.h>

int main(void) {
    DIR *dir = opendir(".");
    struct dirent *entry;

    if (dir == NULL) {
        perror("Could not open directory");
        return 1;
    }

    while ((entry = readdir(dir)) != NULL) {
        printf("%s\n", entry->d_name);
    }

    closedir(dir);

    return 0;
}

.. og så printer den en liste over alle filer i en given mappe.

*/



FILE *file_choice(void) {
    int choice;
    FILE *input_file;

    // Prints the different options, and reads the user's input
    printf("Select a dataset:\n");
    printf("'1' for dataset no. 1\n");
    printf("'2' for dataset no. 2\n");
    printf("'3' for dataset no. 3\n");

    scanf("%d", &choice);

    // Switch-case that opens a specific file based on user input
    switch (choice) {
    case 1:
        input_file = fopen("children.tsv", "r");
        break;

    case 2:
        input_file = fopen("children/children1000.tsv", "r");
        break;

    case 3:
        input_file = fopen("children/children3.tsv", "r");
        break;

    default:
        printf("Invalid dataset\n");
        return 0;
    }

    if (input_file == NULL) {
        printf("Error: Could not open file\n");
        exit(EXIT_FAILURE);
    }

    return input_file;
}
