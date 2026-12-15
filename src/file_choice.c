#include "main_header.h"

#define MAX_FILES 50
#define MAX_NAME 256

bool run_tests = false;

// Open file, set up variables
FILE *file_choice(void) {
    DIR *dir = opendir("children");
    struct dirent *entry;
    char files[MAX_FILES][MAX_NAME];
    // Error check
    if (dir == NULL) {
        perror("Could not open directory");
        exit(EXIT_FAILURE);
    }
    // Print guide and
    printf("\nSelect a dataset:\n\n");
    int count = 0;
    while ((entry = readdir(dir)) != NULL && count < MAX_FILES) {
        // Find the last "." in the name
        char *extension = strrchr(entry->d_name, '.');
        // Order is important here: if extension == NULL, then strcmp never gets evaluated (short circuit)
        if (extension != NULL && strcmp(extension, ".tsv") == 0) {
            //Copy name out
            strncpy(files[count], entry->d_name, MAX_NAME - 1);
            //Add \0
            files[count][MAX_NAME - 1] = '\0';
            count++; // Increment first, since file 0 is choice 1.
            printf("%d. %s\n", count, entry->d_name);
        }
    }
    printf("%d. Testing using file 1\n", count + 1);
    closedir(dir);

    int choice;
    printf("\nNumber on the list: ");
    //Scanf with built-in error check
    if (scanf("%d", &choice) != 1 || choice < 1 || choice > count + 1) {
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
    // snprintf never writes more than sizeof path bytes, so path can't overflow.
    snprintf(path, sizeof path, "children/%s", files[choice - 1]);

    FILE *input_file = fopen(path, "r"); //'r' = open for reading
    if (input_file == NULL) {//Error check
        printf("Error: Could not open file %s\n", path);
        exit(EXIT_FAILURE);
    }
    return input_file;
}