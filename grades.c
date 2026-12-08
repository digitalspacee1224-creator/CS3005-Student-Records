#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <ctype.h>
#include <errno.h>
#include "grades.h"
#include "persistence.h"

static int readLine(const char *prompt, char *buffer, size_t size)
{
size_t length;
int ch;

printf("%s", prompt);

if (fgets(buffer, (int)size, stdin) == NULL)
    return 0;

length = strlen(buffer);

if (length > 0 && buffer[length - 1] == '\n')
{
    buffer[length - 1] = '\0';
}
else if (!feof(stdin))
{
    ch = getchar();

    if (ch != '\n' && ch != EOF)
    {
        while ((ch = getchar()) != '\n' && ch != EOF)
        {
        }
        return 0;
    }
}

return 1;}

static int readFloat(const char *prompt, float *value)
{
char buffer[64];
char *end;
float number;

if (!readLine(prompt, buffer, sizeof(buffer)))
    return 0;

errno = 0;
number = strtof(buffer, &end);

while (isspace((unsigned char)*end))
    end++;

if (buffer == end || *end != '\0' ||
    errno == ERANGE || !isfinite(number))
    return 0;

*value = number;
return 1;}

static int readInteger(const char *prompt, int *value)
{
char buffer[32];
char *end;
long number;

if (!readLine(prompt, buffer, sizeof(buffer)))
    return 0;

errno = 0;
number = strtol(buffer, &end, 10);

while (isspace((unsigned char)*end))
    end++;

if (buffer == end

if (length > 0 &&     errno == ERANGE  number < 0  
number > 1)
    return 0;

*value = (int)number;
return 1;}

static int readToken(const char *prompt, char *buffer, size_t size)
{
size_t i;

if (!readLine(prompt, buffer, size))
    return 0;

if (buffer[0] == '\0' || strchr(buffer, '|') != NULL)
    return 0;

for (i = 0; buffer[i] != '\0'; i++)
{
    if (isspace((unsigned char)buffer[i]))
        return 0;
}

return 1;}

static int readMark(const char *prompt, float *mark)
{
if (!readFloat(prompt, mark))
return 0;

return *mark >= 0.0f && *mark <= 100.0f;}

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

return score;}

char calculateLetterGrade(float score)
{
if (score >= 90.0f) return 'A';
if (score >= 80.0f) return 'B';
if (score >= 70.0f) return 'C';
if (score >= 60.0f) return 'D';

return 'F';}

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

if (!readToken("Enter Student ID: ",
               studentId, sizeof(studentId)) ||
    !readToken("Enter Course Code: ",
               courseCode, sizeof(courseCode)) ||
    !readToken("Enter Semester: ",
               semester, sizeof(semester)))
{
    printf("Invalid input.\n");
    return;
}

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
    weights.assignmentWeight > 100.0f ||
    weights.midtermWeight > 100.0f ||
    weights.
    finalWeight > 100.0f ||
    fabsf(weights.assignmentWeight +
          weights.midtermWeight +
          weights.finalWeight - 100.0f) > 0.001f)
{
    printf("Weights must be between 0 and 100 and total 100.\n");
    return;
}

updatedEnrollment = enrollments[found];

if (!readInteger(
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

if (!readInteger(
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

if (!readInteger(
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

printf("Grades updated successfully.\n");}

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
}}
midtermWeight > 100.0f ||
    weights.finalWeight > 100.0f ||
    fabsf(weights.assignmentWeight +
          weights.midtermWeight +
          weights.finalWeight - 100.0f) > 0.001f)
{
    printf("Weights must be between 0 and 100 and total 100.\n");
    return;
}

updatedEnrollment = enrollments[found];

if (!readInteger(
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

if (!readInteger(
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

if (!readInteger(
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

printf("Grades updated successfully.\n");}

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

    weights.assignmentWeight = enrollments[i].assignmentWeight;
    weights.midtermWeight = enrollments[i].midtermWeight;
    weights.finalWeight = enrollments[i].finalWeight;

    score = calculateWeightedScore(enrollments[i], weights);
    letter = calculateLetterGrade(score);

    printf("Weighted Score: %.2f\n", score);
    printf("Letter Grade: %c\n", letter);
    printf("Grade Point: %.2f\n",
           calculateGradePoint(letter));
}}
