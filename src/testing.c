#include "main_header.h"

// Scans the children and institutions from files into structs.
void testing() {
    printf("\nTesting started");
    int countFiles(const char *folderPath);
    char line1[1024];
    char line2[1024];

printf("\nBeginning comparrisons:");

    int rounds = countFiles("round_results") - 2;
    printf("\nNumber of round files: %d\n", rounds);
    FILE *premade_results = fopen("AIsort.tsv", "r");
    DIR *dir = opendir("round_results");
    if (dir == NULL) {
        perror("Could not open folder"); // Print an error message
    }
    char name_of_file[1024];
    snprintf(name_of_file, sizeof(name_of_file),"round_results/round_%d_results.tsv", rounds);
    FILE *final_results = fopen(name_of_file, "r");

    if (premade_results == NULL || final_results == NULL)
    {
        printf("Error opening files.\n");

        if (premade_results != NULL) fclose(premade_results);
        if (final_results != NULL) fclose(final_results);
    }

    int line_number = 1;
    while (1) {
        char *result1 = fgets(line1, sizeof(line1), premade_results);
        char *result2 = fgets(line2, sizeof(line2), final_results);
        if (result1 == NULL && result2 == NULL)
            break;
        if (result1 == NULL || result2 == NULL)
        {
            printf("Files have different lengths at line %d\n",
                   line_number);
            break;
        }
        if (strcmp(line1, line2) != 0) {
            printf("Difference at line %d:\n", line_number);
            printf("File 1: %s", line1);
            printf("File 2: %s", line2);
            printf("\n");
        }
        if (strcmp(line1, line2) == 0) {
            printf("Line %d is the same:\n", line_number);
            printf("File 1: %sFile 2: %s", line1, line2);
            printf("\n");
        }
        line_number++;
    }
    fclose(premade_results);
    fclose(final_results);
    printf("\nTesting ended");
}


int countFiles(const char *folderPath) {

    // Open the folder specified by folderPath
    DIR *dir = opendir(folderPath);

    // Check whether the folder was successfully opened
    if (dir == NULL) {
        perror("Could not open folder"); // Print an error message
        return -1;                       // Return -1 to indicate an error
    }

    struct dirent *entry; // Pointer to store information about each folder entry
    int count = 0;        // Initialize the counter to 0

    // Read the folder entries one by one until there are no more entries
    while ((entry = readdir(dir)) != NULL) {

        // Ignore the current directory (.) and parent directory (..)
        if (entry->d_name[0] == '.' &&
            (entry->d_name[1] == '\0' ||
             (entry->d_name[1] == '.' && entry->d_name[2] == '\0'))) {
            continue; // Skip this entry and continue to the next one
             }

        count++; // Increment the counter for every other entry
    }

    closedir(dir); // Close the folder after finishing reading it

    return count; // Return the total number of entries found
}
