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

/* TODO:
1. Brug eksamensdato i stedet for dags dato, så resultater kan genskabes
2. Et normalt døgn består af 86400 sekunder, men ved skift til sommertid er det kun 82.800
   og skift til vintertid er 90.000. Dette skal tages højde for (Michals 7. bemærkning i hans git issue)
*/
int number_of_days(int date) {
    time_t now = time(NULL); // Gets the current time
    // *localtime(&now) converts the time to a time struct (struct tm), which contains years, months, days, etc etc.
    struct tm app_date = *localtime(&now);
    // and copies the entire struct to app_date...

    // Extract the date from DDMMYYYY-format.. fx 06042024 % 10000 = 2024
    int year = date % 10000;
    int month = (date / 10000) % 100;
    int day = date / 1000000;

    // Inputs the date into the struct
    app_date.tm_year = year - 1900;
    app_date.tm_mon = month - 1;
    app_date.tm_mday = day;
    app_date.tm_isdst = -1; // Let mktime determine daylight saving time.

    // mktime converts the filled struct tm back to a time_t
    time_t the_app_date = mktime(&app_date);
    // these two timestamps in the same format can therefore be subtracted from each other
    time_t diff = now - the_app_date;


    // There are 86400 seconds in 24 hours. int division removes the decimals,
    // so this returns the number of entire days.
    return diff / 86400;
}
