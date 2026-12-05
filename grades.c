
#include <stdio.h>
#include <string.h>
#include <math.h>
#include "grades.h"

float calculateWeightedScore(Enrollment enrollment, GradeWeights weights)
{
    float score = 0.0f;

    if (enrollment.assignmentSubmitted)
        score += enrollment.assignmentMark * weights.assignmentWeight / 100.0f;

    if (enrollment.midtermSubmitted)
        score += enrollment.midtermMark * weights.midtermWeight / 100.0f;

    if (enrollment.finalSubmitted)
        score += enrollment.finalMark * weights.finalWeight / 100.0f;

    return score;
}

char calculateLetterGrade(float score)
{
    if (score >= 90.0f) return 'A';
    if (score >= 80.0f) return 'B';
    if (score >= 70.0f) return 'C';
    if (score >= 60.0f) return 'D';
    return 'F';
}

float calculateGradePoint(char letterGrade)
{
    switch (letterGrade)
    {
        case 'A': return 4.0f;
        case 'B': return 3.0f;
        case 'C': return 2.0f;
        case 'D': return 1.0f;
        default: return 0.0f;
    }
}

static int readMark(const char *message, float *mark)
{
    float value;

    printf("%s", message);

    if (scanf("%f", &value) != 1 ||
        !isfinite(value) || value < 0.0f || value > 100.0f)
    {
        printf("Invalid mark. Enter a value from 0 to 100.\n");
        return 0;
    }

    *mark = value;
    return 1;
}

void enterGrades(void)
{
    int i;
    int found = -1;
    char studentId[20];
    char courseCode[20];
    char semester[30];
    GradeWeights weights;
    Enrollment updatedEnrollment;

    printf("Enter Student ID: ");
    scanf("%19s", studentId);

    printf("Enter Course Code: ");
    scanf("%19s", courseCode);

    printf("Enter Semester: ");
    scanf("%29s", semester);

    for (i = 0; i < enrollmentCount; i++)
    {
        if (enrollments[i].status == 1 &&
            strcmp(enrollments[i].studentId, studentId) == 0 &&
            strcmp(enrollments[i].courseCode, courseCode) == 0 &&
            strcmp(enrollments[i].semester, semester) == 0)
        {
            found = i;
            break;
        }
    }

    if (found == -1)
    {
        printf("Active enrollment not found.\n");
        return;
    }

    printf("Enter assignment weight: ");
    if (scanf("%f", &weights.assignmentWeight) != 1)
        return;

    printf("Enter midterm weight: ");
    if (scanf("%f", &weights.midtermWeight) != 1)
        return;

    printf("Enter final exam weight: ");
    if (scanf("%f", &weights.finalWeight) != 1)
        return;

    if (!isfinite(weights.assignmentWeight) ||
        !isfinite(weights.midtermWeight) ||
        !isfinite(weights.finalWeight) ||
        weights.assignmentWeight < 0.0f ||
        weights.midtermWeight < 0.0f ||
        weights.finalWeight < 0.0f ||
        fabsf(weights.assignmentWeight +
              weights.midtermWeight +
              weights.finalWeight - 100.0f) > 0.001f)
    {
        printf("Weights must be non-negative and total 100.\n");
        return;
    }

    updatedEnrollment = enrollments[found];

    if (!readMark("Enter assignment mark: ",
                  &updatedEnrollment.assignmentMark))
        return;

    if (!readMark("Enter midterm mark: ",
                  &updatedEnrollment.midtermMark))
        return;

    if (!readMark("Enter final exam mark: ",
                  &updatedEnrollment.finalMark))
        return;

    updatedEnrollment.assignmentSubmitted = 1;
    updatedEnrollment.midtermSubmitted = 1;
    updatedEnrollment.finalSubmitted = 1;

    updatedEnrollment.assignmentWeight = weights.assignmentWeight;
    updatedEnrollment.midtermWeight = weights.midtermWeight;
    updatedEnrollment.finalWeight = weights.finalWeight;

    enrollments[found] = updatedEnrollment;

    printf("Grades entered successfully.\n");
}

void displayGrades(void)
{
    int i;

    if (enrollmentCount == 0)
    {
        printf("No enrollment records available.\n");
        return;
    }

    for (i = 0; i < enrollmentCount; i++)
    {
        float score;
        char letter;
        GradeWeights weights;

        if (enrollments[i].status != 1)
            continue;

        printf("\nStudent ID: %s\n", enrollments[i].studentId);
        printf("Course Code: %s\n", enrollments[i].courseCode);
        printf("Semester: %s\n", enrollments[i].semester);

        if (!enrollments[i].assignmentSubmitted ||
            !enrollments[i].midtermSubmitted ||
            !enrollments[i].finalSubmitted)
        {
            printf("Grade Status: Incomplete\n");
            continue;
        }

        weights.assignmentWeight = enrollments[i].assignmentWeight;
        weights.midtermWeight = enrollments[i].midtermWeight;
        weights.finalWeight = enrollments[i].finalWeight;

        score = calculateWeightedScore(enrollments[i], weights);
        letter = calculateLetterGrade(score);

        printf("Weighted Score: %.2f\n", score);
        printf("Letter Grade: %c\n", letter);
        printf("Grade Point: %.2f\n", calculateGradePoint(letter));
    }
}
