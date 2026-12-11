#include "main_header.h"

// Calculates number of days between child application date and exam date.
int number_of_days(int date);

// Assigns each child points at every institution.
void point_system(institution_t institutions[], int number_of_institutions, child_t child[], int number_of_children) {
    number_of_days(child[0].application_date);
    // For each institution we need to make a list of students
    int i = 0; // Runs of institutions
    int j = 0; // Runs of children
    int k = 0; // Number of preferences

    while (i < number_of_institutions) {
        // For each child, we need to run once for each of their preferences
        j = 0;
        int current_child = 0;
        while (j < number_of_children) {
            // For each preference we add points
            k = 0;
            while (k < MAX_PREFERENCES) {
                if (child[j].preferences[k] == institutions[i].index) { // We check if the institution matches one of the childs prefs
                    institutions[i].child_with_points[current_child].cpr = child[j].cpr;
                    institutions[i].number_of_applicants++; // The institutions number of applicants go up
                    if (child[j].specialneeds != 0) {       // Children with special needs get points.
                        // Note: specialneeds gets scanned from the dataset as an integer, so it could potentially be greather than one,
                        // even though it functions as boolean, therefore we account for not equals 0.
                        institutions[i].child_with_points[current_child].points += 10000;
                    }
                    if (child[j].siblings == institutions[i].index) { // Children with siblings get points
                        institutions[i].child_with_points[current_child].points += 5000;
                    }
                    institutions[i].child_with_points[current_child].points += number_of_days(child[j].application_date);
                    // Here we call number of days, to get a return value meant to be the number of days passed since their application.
                    current_child++;
                }
                k++;
            }
            j++;
        }
        i++;
    }
}

int number_of_days(int date) {
    struct tm exam_date = {
        .tm_year = 2026 - 1900, // tm.year is years since 1900, therefore -1900
        .tm_mon = 12 - 1, // -1 because .tm_mon is zero-indexed
        .tm_mday = 22,
        .tm_isdst = -1 // Let mktime determine daylight saving time.
    };

    struct tm app_date = {
        // Uses modulo to extract the years, months, days etc.. fx 06042024 % 10000 = 2024
        .tm_year = date % 10000 - 1900,
        .tm_mon = (date / 10000) % 100 - 1,
        .tm_mday = date / 1000000,
        .tm_isdst = -1
    };

    // mktime converts the filled struct tm back to a time_t
    time_t start = mktime(&app_date);
    time_t end = mktime(&exam_date);

    /*
    lround rounds a decimal up to the nearest integer,
    mktime figures out whether or not DST is true,
    difftime gives the number of seconds between the two timestamps
    This is divided by the number of seconds in 24 hours
    If one of the dates happens to be on a DST switch date, then difftime returns a decimal,
    which gets rounded up..
    */
    return (int)lround(difftime(end, start) / 86400.0);
}
