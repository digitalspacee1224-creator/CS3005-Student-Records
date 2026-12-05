#include <stdio.h>
#include <string.h>
#include "grades.h"

static GradeWeights gradeWeights = {30.0f, 30.0f, 40.0f};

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
    if (score >= 90) return 'A';
    if (score >= 80) return 'B';
    if (score >= 70) return 'C';
    if (score >= 60) return 'D';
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
    printf("%s", message);

    if (scanf("%f", mark) != 1 || *mark < 0 || *mark > 100)
    {
        printf("Invalid mark. Enter a value from 0 to 100.\n");
        return 0;
    }

    return 1;
}

void enterGrades(void)
{
    int i;
    int found = 0;
    char studentId[20];
    char courseCode[20];
    char semester[30];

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
            found = 1;
            break;
        }
    }

    if (!found)
    {
        printf("Active enrollment not found.\n");
        return;
    }

    printf("Enter assignment weight: ");
    if (scanf("%f", &gradeWeights.assignmentWeight) != 1)
        return;

    printf("Enter midterm weight: ");
    if (scanf("%f", &gradeWeights.midtermWeight) != 1)
        return;

    printf("Enter final exam weight: ");
    if (scanf("%f", &gradeWeights.finalWeight) != 1)
        return;

    if (gradeWeights.assignmentWeight < 0 ||
        gradeWeights.midtermWeight < 0 ||
        gradeWeights.finalWeight < 0 ||
        gradeWeights.assignmentWeight +
        gradeWeights.midtermWeight +
        gradeWeights.finalWeight != 100.0f)
    {
        printf("Weights must be non-negative and total 100.\n");
        return;
    }

    if (!readMark("Enter assignment mark: ",
                  &enrollments[i].assignmentMark))
        return;

    enrollments[i].assignmentSubmitted = 1;

    if (!readMark("Enter midterm mark: ",
                  &enrollments[i].midtermMark))
        return;

    enrollments[i].midtermSubmitted = 1;

    if (!readMark("Enter final exam mark: ",
                  &enrollments[i].finalMark))
        return;

    enrollments[i].finalSubmitted = 1;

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
        int complete;

        if (enrollments[i].status != 1)
            continue;

        complete = enrollments[i].assignmentSubmitted &&
                   enrollments[i].midtermSubmitted &&
                   enrollments[i].finalSubmitted;

        printf("\nStudent ID: %s\n", enrollments[i].studentId);
        printf("Course Code: %s\n", enrollments[i].courseCode);
        printf("Semester: %s\n", enrollments[i].semester);

        if (!complete)
        {
            printf("Grade Status: Incomplete\n");
            continue;
        }

        score = calculateWeightedScore(enrollments[i], gradeWeights);
        letter = calculateLetterGrade(score);

        printf("Weighted Score: %.2f\n", score);
        printf("Letter Grade: %c\n", letter);
        printf("Grade Point: %.2f\n", calculateGradePoint(letter));
    }
}
