#include <stdio.h>
#include <string.h>
#include "transcript.h"
#include "student.h"
#include "course.h"
#include "enrollment.h"
#include "grades.h"

static int findCourseCredits(const char *courseCode)
{
int i;

for (i = 0; i < courseCount; i++)
{
    if (strcmp(courses[i].code, courseCode) == 0)
        return courses[i].credits;
}

return 0;}

static int isGradeComplete(Enrollment enrollment)
{
return enrollment.assignmentSubmitted &&
enrollment.midtermSubmitted &&
enrollment.finalSubmitted;
}

float calculateSemesterGPA(const char *studentId, const char *semester)
{
int i;
int credits;
float totalPoints = 0.0f;
int totalCredits = 0;
GradeWeights weights = {30.0f, 30.0f, 40.0f};

for (i = 0; i < enrollmentCount; i++)
{
    if (strcmp(enrollments[i].studentId, studentId) != 0 ||
        strcmp(enrollments[i].semester, semester) != 0 ||
        enrollments[i].status != 1 ||
        !isGradeComplete(enrollments[i]))
        continue;

    credits = findCourseCredits(enrollments[i].courseCode);

    if (credits <= 0)
        continue;

    float score = calculateWeightedScore(enrollments[i], weights);
    char letter = calculateLetterGrade(score);
    float points = calculateGradePoint(letter);

    totalPoints += points * credits;
    totalCredits += credits;
}

if (totalCredits == 0)
    return 0.0f;

return totalPoints / totalCredits;}

float calculateCumulativeGPA(const char *studentId)
{
int i;
int credits;
float totalPoints = 0.0f;
int totalCredits = 0;
GradeWeights weights = {30.0f, 30.0f, 40.0f};

for (i = 0; i < enrollmentCount; i++)
{
    if (strcmp(enrollments[i].studentId, studentId) != 0 ||
        enrollments[i].status != 1 ||
        !isGradeComplete(enrollments[i]))
        continue;

    credits = findCourseCredits(enrollments[i].courseCode);

    if (credits <= 0)
        continue;

    float score = calculateWeightedScore(enrollments[i], weights);
    char letter = calculateLetterGrade(score);
    float points = calculateGradePoint(letter);

    totalPoints += points * credits;
    totalCredits += credits;
}

if (totalCredits == 0)
    return 0.0f;

return totalPoints / totalCredits;}

void displayTranscript(void)
{
char studentId[20];
int i;
int found = 0;
GradeWeights weights = {30.0f, 30.0f, 40.0f};

printf("Enter Student ID: ");
scanf("%19s", studentId);

for (i = 0; i < enrollmentCount; i++)
{
    if (strcmp(enrollments[i].studentId, studentId) != 0)
        continue;

    found = 1;

    printf("\nCourse Code: %s\n", enrollments[i].courseCode);
    printf("Semester: %s\n", enrollments[i].semester);

    if (enrollments[i].status == 0)
    {
        printf("Status: Withdrawn\n");
        continue;
    }

    printf("Status: Active\n");

    if (!isGradeComplete(enrollments[i]))
    {
        printf("Grade: Incomplete\n");
        continue;
    }

    float score = calculateWeightedScore(enrollments[i], weights);
    char letter = calculateLetterGrade(score);

    printf("Weighted Score: %.2f\n", score);
    printf("Letter Grade: %c\n", letter);
    printf("Grade Point: %.2f\n", calculateGradePoint(letter));
}

if (!found)
{
    printf("No transcript records found.\n");
    return;
}

printf("\nCumulative GPA: %.2f\n",
       calculateCumulativeGPA(studentId));}

void displayStudentGPA(void)
{
char studentId[20];
char semester[30];

printf("Enter Student ID: ");
scanf("%19s", studentId);

printf("Enter Semester: ");
scanf("%29s", semester);

printf("Semester GPA: %.2f\n",
       calculateSemesterGPA(studentId, semester));

printf("Cumulative GPA: %.2f\n",
       calculateCumulativeGPA(studentId));}
