#ifndef GRADES_H
#define GRADES_H

#include "enrollment.h"

typedef struct {
    float assignmentWeight;
    float midtermWeight;
    float finalWeight;
} GradeWeights;

void enterGrades(void);
float calculateWeightedScore(Enrollment enrollment, GradeWeights weights);
char calculateLetterGrade(float score);
float calculateGradePoint(char letterGrade);
void displayGrades(void);

#endif
