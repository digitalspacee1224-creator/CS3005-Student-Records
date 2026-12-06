#include <stdio.h>
#include <string.h>
#include <math.h>
#include "grades.h"
#include "persistence.h"

static void clearInputLine(void)
{
    int ch;

    while ((ch = getchar()) != '\n' && ch != EOF)
    {
    }
}

static int readFloat(const char *prompt, float *value)
{
    int result;

    printf("%s", prompt);
    result = scanf("%f", value);
    clearInputLine();

    if (result != 1 || !isfinite(*value))
        return 0;

    return 1;
}

static int readSubmitted(const char *prompt, int *submitted)
{
    int result;

    printf("%s", prompt);
    result = scanf("%d", submitted);
    clearInputLine();

    if (result != 1 || (*submitted != 0 && *submitted != 1))
        return 0;

    return 1;
}

static int readMark(const char *prompt, float *mark)
{
    if (!readFloat(prompt, mark))
        return 0;

    if (*mark < 0.0f || *mark > 100.0f)
        return 0;

    return 1;
}

float calculateWeightedScore(Enrollment enrollment,
                             GradeWeights weights)
{
    float score = 0.0f;

    if (enrollment.assignmentSubmitted)
    {
        score += enrollment.assignmentMark *
                 weights.assignmentWeight / 100.0f;
    }

    if (enrollment.midtermSubmitted)
    {
        score += enrollment.midtermMark *
                 weights.midtermWeight / 100.0f;
    }

    if (enrollment.finalSubmitted)
    {
        score += enrollment.finalMark *
                 weights.finalWeight / 100.0f;
    }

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

void enterGrades(void)
{
    int i;
    int found = -1;
    int submitted;
    char studentId[20];
    char courseCode[20];
    char semester[30];

    GradeWeights weights;
    Enrollment updatedEnrollment;

    printf("Enter Student ID: ");

    if (scanf("%19s", studentId) != 1)
    {
        clearInputLine();
        printf("Invalid student ID.\n");
        return;
    }

    clearInputLine();

    printf("Enter Course Code: ");

    if (scanf("%19s", courseCode) != 1)
    {
        clearInputLine();
        printf("Invalid course code.\n");
        return;
    }

    clearInputLine();

    printf("Enter Semester: ");

    if (scanf("%29s", semester) != 1)
    {
        clearInputLine();
        printf("Invalid semester.\n");
        return;
    }

    clearInputLine();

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

    if (!readFloat("Enter assignment weight: ",
                   &weights.assignmentWeight) ||
        !readFloat("Enter midterm weight: ",
                   &weights.midtermWeight) ||
        !readFloat("Enter final exam weight: ",
                   &weights.finalWeight))
    {
        printf("Invalid weight input.\n");
        return;
    }

    if (weights.assignmentWeight < 0.0f ||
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

    if (!readSubmitted(
            "Has the assignment been submitted? (1 Yes / 0 No): ",
            &submitted))
    {
        printf("Invalid submission status.\n");
        return;
    }

    updatedEnrollment.assignmentSubmitted = submitted;

    if (submitted)
    {
        if (!readMark("Enter assignment mark: ",
                      &updatedEnrollment.assignmentMark))
        {
            printf("Invalid assignment mark.\n");
            return;
        }
    }
    else
    {
        updatedEnrollment.assignmentMark = 0.0f;
    }

    if (!readSubmitted(
            "Has the midterm been submitted? (1 Yes / 0 No): ",
            &submitted))
    {
        printf("Invalid submission status.\n");
        return;
    }

    updatedEnrollment.midtermSubmitted = submitted;

    if (submitted)
    {
        if (!readMark("Enter midterm mark: ",
                      &updatedEnrollment.midtermMark))
        {
            printf("Invalid midterm mark.\n");
            return;
        }
    }
    else
    {
        updatedEnrollment.midtermMark = 0.0f;
    }

    if (!readSubmitted(
            "Has the final exam been submitted? (1 Yes / 0 No): ",
            &submitted))
    {
        printf("Invalid submission status.\n");
        return;
    }

    updatedEnrollment.finalSubmitted = submitted;

    if (submitted)
    {
        if (!readMark("Enter final exam mark: ",
                      &updatedEnrollment.finalMark))
        {
            printf("Invalid final exam mark.\n");
            return;
        }
    }
    else
    {
        updatedEnrollment.finalMark = 0.0f;
    }

    updatedEnrollment.assignmentWeight = weights.assignmentWeight;
    updatedEnrollment.midtermWeight = weights.midtermWeight;
    updatedEnrollment.finalWeight = weights.finalWeight;

    enrollments[found] = updatedEnrollment;
    markDatabaseAsChanged();

    printf("Grades updated successfully.\n");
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

        printf("Assignment: ");

        if (enrollments[i].assignmentSubmitted)
            printf("%.2f\n", enrollments[i].assignmentMark);
        else
            printf("Not submitted\n");

        printf("Midterm: ");

        if (enrollments[i].midtermSubmitted)
            printf("%.2f\n", enrollments[i].midtermMark);
        else
            printf("Not submitted\n");

        printf("Final Exam: ");

        if (enrollments[i].finalSubmitted)
            printf("%.2f\n", enrollments[i].finalMark);
        else
            printf("Not submitted\n");

        if (!enrollments[i].assignmentSubmitted ||
            !enrollments[i].midtermSubmitted ||
            !enrollments[i].finalSubmitted)
        {
            printf("Grade Status: Incomplete\n");
            continue;
        }

        weights.assignmentWeight =
            enrollments[i].assignmentWeight;

        weights.midtermWeight =
            enrollments[i].midtermWeight;

        weights.finalWeight =
            enrollments[i].finalWeight;

        score = calculateWeightedScore(enrollments[i], weights);
        letter = calculateLetterGrade(score);

        printf("Weighted Score: %.2f\n", score);
        printf("Letter Grade: %c\n", letter);
        printf("Grade Point: %.2f\n",
               calculateGradePoint(letter));
    }
}
