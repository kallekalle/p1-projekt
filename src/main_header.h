/* This library is to contain all libraries used throughout our allocation program collected in one file
 * It also contains our structs. It should tie all our different functions together.
 */

#ifndef P1_PROJEKT_HEADERFILE_H
#define P1_PROJEKT_HEADERFILE_H

#define MAX_NAME_LENGTH 64
#define MAX_CAPACITY 200
#define MAX_PREFERENCES 5
#define MAX_ID_PLUS_TWO 12
#define MAX_CHILDREN 1000 // It needs to be loaded from the file.
#define MAX_INSTITUTIONS 100

#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <time.h>

/* Struct for each child registered for allocation */
typedef struct
{
    char name[MAX_NAME_LENGTH];
    long long cpr; //Regner cifre og minusser med 10 og tilføjer antal 0'er
    int siblings;              // Institution index, or -1 if the child has no siblings in an institution.
    int preferences[MAX_PREFERENCES]; // Preferences listed from 0-4
    int points[MAX_PREFERENCES]; // Parallel array to preferences with points for each
    int next_choice; // Count of how many of their preferences they already have applied to. Will always start at 0.
    int specialneeds; // True/1 or false/0 - doesn't say "how" special needs
    int application_date;
    int assigned; // Which institution the child is currently assigned to
} child_t;



typedef struct {
    long long cpr;
    int points;
    bool is_assigned;
} child_assigned_t;

typedef struct
{
    int index;
    char name[MAX_NAME_LENGTH];
    int capacity;
    int assigned[MAX_CAPACITY]; // Can be removed as children are stored in ranking with a is_assigned boolean
    int assigned_count;
    int number_of_applicants;
    //child_t point[MAX_CHILDREN];   // How many points each child gets
    int applicants[MAX_CHILDREN];
    child_assigned_t ranking[MAX_CHILDREN]; // Will contain CPR numbers, is the institution priority list of the children
    child_assigned_t child_with_points[MAX_CHILDREN];
    // child_t tentative_array[MAX_CAPACITY]
} institution_t;

/* Function prototypes below here */

bool tiebreaker();
int count_children(FILE *fc);
int count_institutions(FILE *fi);
void accept_or_reject (child_t children[], int number_of_children, child_t *prop_child, institution_t *institution);
FILE *file_choice();
void read_from_file(FILE *fc, FILE *fi, child_t children[], institution_t institutions[], int number_of_children, int number_of_institutions);
void print_child(child_t child);
void institution_list_child(institution_t institutions[], int number_of_institutions, int number_of_children);
bool versus_lowest_rank(child_t children[], int number_of_children, child_t *prop_child, institution_t *institution);
void print_rounds_results(institution_t institutions[], int number_of_institutions, int round_count);
void print_unassigned(child_t children[], int number_of_children);
void point_system(institution_t institutions[], int number_of_institutions, child_t child[], int number_of_children);
bool all_assigned(child_t child[], institution_t institutions[], int number_of_children, int number_of_institutions);
void deferred_acceptance(child_t children[], int number_of_children, institution_t institutions[], int number_of_institutions);
void print_stats(child_t children[], institution_t institutions[], int number_of_children, int number_of_institutions);
#endif // P1_PROJEKT_HEADERFILE_H
