#include "main_header.h"
int number_of_days(int date);
void point_system(institution_t institutions[], int number_of_institutions, child_t child   [], int number_of_children) {
    number_of_days(child[0].application_date);
    // For each institution we need to make a list of students
    int i = 0; // Runs of institutions
    int j = 0; // Runs of children
    int k = 0; // Number of preferences

    while(i < number_of_institutions) {
        // For each child, we need to run once for each of their preferences
        while(j < number_of_children){
            // For each preference we add points
            while(k < MAX_PREFERENCES) {
                if (child[j].preferences[k] == i)
                {
                    institutions[i].number_of_applicants++;
                if (child[j].specialneeds == 1)
                    child[j].points[k] += 10000;
                if (child[j].siblings == i)
                    child[j].points[k] += 5000;
                child[j].points[k] += number_of_days(child[j].application_date); /* Here we call number of days, to get
                a return value meant to be the number of days passed since their application. */
                institutions[i].number_of_applicants++;
                }
                k++;
            }
            j++;
        }
        i++;
    }
}
// Function to calculate number of days since application date
int number_of_days(int date) {
    time_t now = time(NULL); // Getting the current time
    char date_string[11];
    struct tm app_date = {0};
    int day, month, year;
    sscanf(date_string, "%2d%2d%4d", &day, &month, &year);
    time_t rawTime;
    time(&rawTime);
    app_date = *localtime(&rawTime);
    app_date.tm_year = year - 1900;
    app_date.tm_mon = month - 1;
    app_date.tm_mday = day;


    time_t the_app_date = mktime(&app_date);

    printf("%lld", (long long)the_app_date);
    return the_app_date / 86400;
}