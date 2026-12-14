#include "main_header.h"

#define MAX_FILES 50
#define MAX_NAME 256

bool run_tests = false;

FILE *file_choice(void) {
    DIR *dir = opendir("children");
    struct dirent *entry;
    char files[MAX_FILES][MAX_NAME]; // remembers the names we print

    if (dir == NULL) {
        perror("Could not open directory");
        exit(EXIT_FAILURE);
    }

    printf("\nSelect a dataset:\n\n");
    int count = 0;
    while ((entry = readdir(dir)) != NULL && count < MAX_FILES) {
        char *extension = strrchr(entry->d_name, '.');
        if (extension != NULL && strcmp(extension, ".tsv") == 0) { // Order is important here: if extension == NULL, then strcmp never gets evaluated (due to short-circuit evaluation in C)
            strncpy(files[count], entry->d_name, MAX_NAME - 1);
            files[count][MAX_NAME - 1] = '\0';
            count++;
            printf("%d. %s\n", count, entry->d_name);
        }
    }
    printf("%d. Testing using file 1\n", count+1);
    closedir(dir);

    int choice;
    printf("\nNumber on the list: ");
    if (scanf("%d", &choice) != 1 || choice < 1 || choice > count +1) {
        printf("Invalid dataset\n");
        return NULL;
    }

    // Option 7: Same file as option 1, but enable testing
    if (choice == count + 1) {
        run_tests = 1;
        choice = 1;
    }

    // Build "children/<name>" from the file the user picked
    char path[MAX_NAME + 16];
    snprintf(path, sizeof path, "children/%s", files[choice - 1]);

    FILE *input_file = fopen(path, "r");
    if (input_file == NULL) {
        printf("Error: Could not open file %s\n", path);
        exit(EXIT_FAILURE);
    }
    return input_file;
}