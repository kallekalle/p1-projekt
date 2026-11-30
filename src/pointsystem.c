#include "main_header.h"

//child_t skal have en int point, og skal ikke være en const i inst sorting list
//adde en applicant count i institution_t

void point_system(institution_t institutions[], int number_of_institutions, child_t child[], int number_of_children) {
    for (int i = 0; i < number_of_institutions; i++) {
        int applicant_count = 0;
        for (int j = 0; j < number_of_children; j++) {
            for (int k = 0; k < MAX_PREFERENCES; k++) {
                if (child[j].preferences[k]==i) {
                    int point = 0;
                    if (child[j].siblings==i) {
                        point += 5000;
                    }
                    if (child[j].specialneeds==1) {
                        point +=10000;
                    }

                    //her skal koden med tid siden ansøgt være(point)
                    institutions[i].child[j].points = point;
                    institutions[i].point[applicant_count] = child[j];
                    applicant_count++;
                    break;
                }
            }
        }
        institutions[i].number_of_applicants = applicant_count;
    }


}