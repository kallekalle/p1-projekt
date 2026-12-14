/*
This is the only header file of the program, and contains all libraries and structs.
It also lists function prototypes of the fundemental functions of the program,
along with most instrumental #define-macros.
*/

#ifndef P1_PROJEKT_HEADERFILE_H
#define P1_PROJEKT_HEADERFILE_H

#define MAX_NAME_LENGTH 64
#define MAX_CAPACITY 200
#define MAX_PREFERENCES 5
#define MAX_ID_PLUS_TWO 12
#define MAX_CHILDREN 200000
#define MAX_INSTITUTIONS 200

#include <stdlib.h> //exit, rand..
#include <stdio.h> //fgets, sscanf, fprintf..
#include <stdbool.h> // bool variable
#include <time.h> //option for complete randomness, number_of_days
#include <math.h> // lround in number_of_days
#include <dirent.h> // list files in children/
#include <string.h> // strcmp, strncpy..
#include <unistd.h> // Note: tror ikke denne bruges
#include <sys/stat.h> //mkdir

extern bool run_tests; // Used to make dataset option 7 in file choice

typedef struct {
    char name[MAX_NAME_LENGTH];
    long long cpr; // Can be stored as an integer because it is never used outside cases where %010 solves missing 0's in front
    int siblings;// Institution index they have a sibling at, or -1 if the child has no siblings in an institution.
    int preferences[MAX_PREFERENCES]; // Preferences listed by index in the array places 0-4 so "most preferred = 0". Doesn't work if unindexed institution is listed.
    int next_choice; // Count of how many times they have proposed, the index for their next proposal is "preferences[next_choice]" then
    int specialneeds; // True/1 or false/0 - no degrees of special needs implemented. Uses int as bools cannot be scanf'ed
    int application_date;
    int assigned; // Which institution the child is currently assigned to, -1 when unassigned.
} child_t;

typedef struct {
    long long cpr;
    int points;
    bool is_assigned;
    int tiebreaker_value; // This is a randomly given value that will be deciding factor if a tiebreaker occours
} child_assigned_t;

typedef struct {
    int index; //All institutions are ordered and given an index from 0-k where k is the number of institution
    char name[MAX_NAME_LENGTH];
    int capacity; //Institution cannot be included in dataset if capacity is 0.
    int assigned[MAX_CAPACITY]; // Can be removed as children are stored in ranking with a is_assigned boolean
    int assigned_count; //Amount of children currently assigned
    int number_of_applicants; //Is used for each institution to know how many children are in their ranking list
    child_assigned_t ranking[MAX_CHILDREN]; //The struct the "institution_sorting_list" uses to place the order of children through points
    child_assigned_t child_with_points[MAX_CHILDREN]; //The struct the "pointsystem.c" uses to store points and cpr
} institution_t;




///// Function prototypes listed in the order they are called:

// Functions for gathering the data of children and institutions.

FILE *file_choice(void);
int count_children(FILE *fc);
int count_institutions(FILE *fi);
void read_from_file(FILE *fc, FILE *fi, child_t children[], institution_t institutions[], int number_of_children, int number_of_institutions);
void check_preferences(child_t children[], int number_of_children, institution_t institution[], int number_of_institutions);


//Function for assigning each child points at every institution.

void point_system(institution_t institutions[], int number_of_institutions, child_t child[], int number_of_children);


//Function for making every institution's ranked list of all their applicants.

void institution_list_child(institution_t institutions[], int number_of_institutions, int number_of_children);


//Functions for deferred acceptance algorithm //Måske disse i stedet skal have prototype indeni "deferred_acceptance"?

void deferred_acceptance(child_t children[], int number_of_children, institution_t institutions[], int number_of_institutions);
bool all_assigned(child_t child[], int number_of_children);
void accept_or_reject (child_t children[], int number_of_children, child_t *prop_child, institution_t *institution);
bool versus_lowest_rank(child_t children[], int number_of_children, child_t *prop_child, institution_t *institution);
bool tiebreaker(child_assigned_t *child1, child_assigned_t *child2);


//Functions for writing round and final results into text files.

void print_rounds_results(institution_t institutions[], int number_of_institutions, int round_count);
void print_unassigned(child_t children[], int number_of_children);
void print_stats(child_t children[], institution_t institutions[], int number_of_children, int number_of_institutions);
void testing();


#endif // P1_PROJEKT_HEADERFILE_H
