#include "main_header.h"
int number_of_days(int date);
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
// Denne funktion skal til eksamen og projektskrivning gerne bruge afleveringsdato i stedet for dags dato
// grundet vi gerne vil kunne genskabe præcise resultater, og derved samme point.
//  Function to calculate number of days since application date
int number_of_days(int date) {
    time_t now = time(NULL); // Getting the current time
    // char date_string[11];     // Creating a char to hold the time
    // Added the localtime(&now) directly to the struct
    struct tm app_date = *localtime(&now); // Creating a time struct for the date
    // int day, month, year;
    // sscanf(date_string, "%2d%2d%4d", &day, &month, &year);
    /* The application date made into
   a day a month and a year*/

    // Replaced date string sscanf with three seperate variables
    int year = date % 10000;
    int month = (date / 10000) % 100;
    int day = date / 1000000;

    // time_t rawTime;
    // time(&rawTime);
    // app_date = *localtime(&now); // We convert it into our localtime
    app_date.tm_year = year - 1900;
    app_date.tm_mon = month - 1;
    app_date.tm_mday = day;
    app_date.tm_isdst = -1;
    // We convert it into the time since 1900 to match with unix

    time_t the_app_date = mktime(&app_date); // Converted into unix seconds

    time_t diff = now - the_app_date; // The difference between the day today, and the application date is found

    return diff / 86400; // Unix seconds are converted into days, and returned as an int of days since app.
}