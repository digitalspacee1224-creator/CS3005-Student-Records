#include <stdio.h>
#include <string.h>
#include <ctype.h>

#include "transcript.h"
#include "student.h"
#include "course.h"
#include "enrollment.h"
#include "grades.h"

static int readToken(const char *prompt, char *buffer, int size)
{
int ch;
size_t length;
int i;

printf("%s", prompt);

if (fgets(buffer, size, stdin) == NULL)
    return 0;

length = strlen(buffer);

if (length > 0 && buffer[length - 1] == '\n')
{
    buffer[length - 1] = '\0';
}
else
{
    while ((ch = getchar()) != '\n' && ch != EOF)
    {
    }

    printf("Input is too long.\n");
    return 0;
}

if (buffer[0] == '\0')
{
    printf("Input cannot be empty.\n");
    return 0;
}

for (i = 0; buffer[i] != '\0'; i++)
{
    if (isspace((unsigned char)buffer[i]) || buffer[i] == '|')
    {
        printf("Invalid input.\n");
        return 0;
    }
}

return 1;}

static int findCourseIndex(const char *courseCode)
{
int i;

for (i = 0; i < courseCount; i++)
{
    if (strcmp(courses[i].code, courseCode) == 0)
        return i;
}

return -1;}

static int isGradeComplete(Enrollment enrollment)
{
return enrollment.assignmentSubmitted &&
enrollment.midtermSubmitted &&
enrollment.finalSubmitted;
}

static float calculateEnrollmentGPA(Enrollment enrollment)
{
GradeWeights weights;
float score;
char letter;

weights.assignmentWeight = enrollment.assignmentWeight;
weights.midtermWeight = enrollment.midtermWeight;
weights.finalWeight = enrollment.finalWeight;

score = calculateWeightedScore(enrollment, weights);
letter = calculateLetterGrade(score);

return calculateGradePoint(letter);}

float calculateSemesterGPA(const char *studentId, const char *semester)
{
int i;
int courseIndex;
int totalCredits = 0;
float totalPoints = 0.0f;

for (i = 0; i < enrollmentCount; i++)
{
    if (strcmp(enrollments[i].studentId, studentId) != 0 ||
        strcmp(enrollments[i].semester, semester) != 0 ||
        enrollments[i].status != 1 ||
        !isGradeComplete(enrollments[i]))
    {
        continue;
    }

    courseIndex = findCourseIndex(enrollments[i].courseCode);

    if (courseIndex < 0)
        continue;

    totalPoints += calculateEnrollmentGPA(enrollments[i]) *
                   courses[courseIndex].credits;

    totalCredits += courses[courseIndex].credits;
}

if (totalCredits == 0)
    return -1.0f;

return totalPoints / totalCredits;}

float calculateCumulativeGPA(const char *studentId)
{
int i;
int courseIndex;
int totalCredits = 0;
float totalPoints = 0.0f;

for (i = 0; i < enrollmentCount; i++)
{
    if (strcmp(enrollments[i].studentId, studentId) != 0 ||
        enrollments[i].status != 1 ||
        !isGradeComplete(enrollments[i]))
    {
        continue;
    }

    courseIndex = findCourseIndex(enrollments[i].courseCode);

    if (courseIndex < 0)
        continue;

    totalPoints += calculateEnrollmentGPA(enrollments[i]) *
                   courses[courseIndex].credits;

    totalCredits += courses[courseIndex].credits;
}

if (totalCredits == 0)
    return -1.0f;

return totalPoints / totalCredits;}

void displayTranscript(void)
{
char studentId[20];
int i;
int studentFound = 0;
int courseIndex;
int completeRecords = 0;

if (!readToken("Enter Student ID: ", studentId, sizeof(studentId)))
    return;

for (i = 0; i < studentCount; i++)
{
    if (strcmp(students[i].id, studentId) == 0)
    {
        studentFound = 1;

        printf("\nStudent: %s\n", students[i].name);
        printf("Department: %s\n", students[i].department);
        printf("Student ID: %s\n", students[i].id);

        break;
    }
}

if (!studentFound)
{
    printf("Student not found.\n");
    return;
}

printf("\n========== ACADEMIC TRANSCRIPT ==========\n");

for (i = 0; i < enrollmentCount; i++)
{
    GradeWeights weights;
    float score;
    char letter;

    if (strcmp(enrollments[i].studentId, studentId) != 0)
        continue;

    courseIndex = findCourseIndex(enrollments[i].courseCode);

    printf("\nCourse Code: %s\n", enrollments[i].courseCode);

    if (courseIndex >= 0)
    {
        printf("Course Name: %s\n", courses[courseIndex].name);
printf("Credits: %d\n", courses[courseIndex].credits);
    }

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

    weights.assignmentWeight = enrollments[i].assignmentWeight;
    weights.midtermWeight = enrollments[i].midtermWeight;
    weights.finalWeight = enrollments[i].finalWeight;

    score = calculateWeightedScore(enrollments[i], weights);
    letter = calculateLetterGrade(score);

    printf("Weighted Score: %.2f\n", score);
    printf("Letter Grade: %c\n", letter);
    printf("Grade Point: %.2f\n", calculateGradePoint(letter));

    completeRecords++;
}

if (completeRecords == 0)
{
    printf("\nCumulative GPA: N/A (no completed courses)\n");
}
else
{
    printf("\nCumulative GPA: %.2f\n",
           calculateCumulativeGPA(studentId));
}}

void displayStudentGPA(void)
{
char studentId[20];
char semester[30];
int studentFound = 0;
int i;
float semesterGPA;
float cumulativeGPA;

if (!readToken("Enter Student ID: ", studentId, sizeof(studentId)))
    return;

for (i = 0; i < studentCount; i++)
{
    if (strcmp(students[i].id, studentId) == 0)
    {
        studentFound = 1;
        break;
    }
}

if (!studentFound)
{
    printf("Student not found.\n");
    return;
}

if (!readToken("Enter Semester: ", semester, sizeof(semester)))
    return;

semesterGPA = calculateSemesterGPA(studentId, semester);
cumulativeGPA = calculateCumulativeGPA(studentId);

if (semesterGPA < 0.0f)
    printf("Semester GPA: N/A (no completed courses)\n");
else
    printf("Semester GPA: %.2f\n", semesterGPA);

if (cumulativeGPA < 0.0f)
    printf("Cumulative GPA: N/A (no completed courses)\n");
else
    printf("Cumulative GPA: %.2f\n", cumulativeGPA);}
