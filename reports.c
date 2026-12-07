
#include <stdio.h>
#include <string.h>
#include "reports.h"
#include "student.h"
#include "course.h"
#include "enrollment.h"
#include "grades.h"
#include "transcript.h"

static void clearInputLine(void)
{
    int ch;

    while ((ch = getchar()) != '\n' && ch != EOF)
    {
    }
}

static int findCourseIndex(const char *code)
{
    int i;

    for (i = 0; i < courseCount; i++)
    {
        if (strcmp(courses[i].code, code) == 0)
            return i;
    }

    return -1;
}

static int isComplete(Enrollment enrollment)
{
    return enrollment.assignmentSubmitted &&
           enrollment.midtermSubmitted &&
           enrollment.finalSubmitted;
}

static float getScore(Enrollment enrollment)
{
    GradeWeights weights;

    weights.assignmentWeight = enrollment.assignmentWeight;
    weights.midtermWeight = enrollment.midtermWeight;
    weights.finalWeight = enrollment.finalWeight;

    return calculateWeightedScore(enrollment, weights);
}

static void writeCsvField(FILE *file, const char *value)
{
    const char *p;

    fputc('"', file);

    for (p = value; *p != '\0'; p++)
    {
        if (*p == '"')
            fputc('"', file);

        fputc(*p, file);
    }

    fputc('"', file);
}

void reportStudentCounts(void)
{
    int i;
    int j;
    int count;
    int active;
    int inactive;
    int alreadyPrinted;

    printf("\nSTUDENT COUNTS BY DEPARTMENT AND YEAR\n");

    for (i = 0; i < studentCount; i++)
    {
        alreadyPrinted = 0;

        for (j = 0; j < i; j++)
        {
            if (strcmp(students[i].department,
                       students[j].department) == 0 &&
                students[i].year == students[j].year)
            {
                alreadyPrinted = 1;
                break;
            }
        }

        if (alreadyPrinted)
            continue;

        count = 0;
        active = 0;
        inactive = 0;

        for (j = 0; j < studentCount; j++)
        {
            if (strcmp(students[i].department,
                       students[j].department) == 0 &&
                students[i].year == students[j].year)
            {
                count++;

                if (students[j].active)
                    active++;
                else
                    inactive++;
            }
        }

        printf("\n%s, Year %d\n",
               students[i].department, students[i].year);
        printf("Total: %d\n", count);
        printf("Active: %d\n", active);
        printf("Inactive: %d\n", inactive);
    }

    if (studentCount == 0)
        printf("No student records available.\n");
}

void reportCourseCapacity(void)
{
    int i;
    int j;
    int k;
    int enrolled;
    int alreadyPrinted;
    int foundSemester;

    printf("\nCOURSE ENROLLMENT AND REMAINING CAPACITY\n");

    for (i = 0; i < courseCount; i++)
    {
        foundSemester = 0;

        printf("\nCourse: %s - %s\n",
               courses[i].code, courses[i].name);

        for (j = 0; j < enrollmentCount; j++)
        {
            if (strcmp(courses[i].code,
                       enrollments[j].courseCode) != 0)
                continue;

            alreadyPrinted = 0;

            for (k = 0; k < j; k++)
            {
                if (strcmp(enrollments[j].courseCode,
                           enrollments[k].courseCode) == 0 &&
                    strcmp(enrollments[j].semester,
                           enrollments[k].semester) == 0)
                {
                    alreadyPrinted = 1;
                    break;
                }
            }

            if (alreadyPrinted)
                continue;

            enrolled = 0;

            for (k = 0; k < enrollmentCount; k++)
            {
                if (strcmp(courses[i].code,
                           enrollments[k].courseCode) == 0 &&
                    strcmp(enrollments[j].semester,
                           enrollments[k].semester) == 0 &&
                    enrollments[k].status == 1)
                {
                    enrolled++;
                }
            }

            printf("Semester: %s\n", enrollments[j].semester);
            printf("Enrolled: %d\n", enrolled);
            printf("Capacity: %d\n", courses[i].capacity);
            printf("Remaining capacity: %d\n",
                   courses[i].capacity - enrolled);

            foundSemester = 1;
        }

        if (!foundSemester)
            printf("No enrollment records available.\n");
    }

    if (courseCount == 0)
        printf("No course records available.\n");
}

void reportCourseStatistics(void)
{
    int i;
    int j;
    int count;
    float total;
    float minimum;
    float maximum;
    float score;

    printf("\nCOURSE SCORE STATISTICS\n");

    for (i = 0; i < courseCount; i++)
    {
        count = 0;
        total = 0.0f;
        minimum = 101.0f;
        maximum = -1.0f;

        for (j = 0; j < enrollmentCount; j++)
        {
            if (strcmp(courses[i].code,
                       enrollments[j].courseCode) != 0 ||
                enrollments[j].status != 1 ||
                !isComplete(enrollments[j]))
                continue;

            score = getScore(enrollments[j]);

            if (score < 0.0f || score > 100.0f)
                continue;

            total += score;

            if (score < minimum)
                minimum = score;

            if (score > maximum)
                maximum = score;

            count++;
        }

        printf("\nCourse: %s - %s\n",
               courses[i].code, courses[i].name);
        printf("Completed records: %d\n", count);

        if (count == 0)
        {
            printf("No completed grades available.\n");
            continue;
        }

        printf("Average: %.2f\n", total / count);
        printf("Minimum: %.2f\n", minimum);
        printf("Maximum: %.2f\n", maximum);
    }

    if (courseCount == 0)
        printf("No course records available.\n");
}

void reportPassFail(void)
{
    int i;
    int passed = 0;
    int failed = 0;
    int incomplete = 0;

    for (i = 0; i < enrollmentCount; i++)
    {
        if (enrollments[i].status != 1)
            continue;

        if (!isComplete(enrollments[i]))
        {
            incomplete++;
            continue;
        }

        if (getScore(enrollments[i]) >= 60.0f)
            passed++;
        else
            failed++;
    }

    printf("\nPASS/FAIL REPORT\n");
    printf("Passing records: %d\n", passed);
    printf("Failing records: %d\n", failed);
    printf("Incomplete records: %d\n", incomplete);
}

void reportStudentsBelowGPA(void)
{
    int i;
    float threshold;
    float gpa;
    int found = 0;

    printf("Enter minimum GPA threshold: ");

    if (scanf("%f", &threshold) != 1)
    {
        clearInputLine();
        printf("Invalid GPA threshold.\n");
        return;
    }

    clearInputLine();

    if (threshold < 0.0f || threshold > 4.0f)
    {
        printf("Invalid GPA threshold.\n");
        return;
    }

    printf("\nSTUDENTS BELOW GPA %.2f\n", threshold);

    for (i = 0; i < studentCount; i++)
    {
        gpa = calculateCumulativeGPA(students[i].id);

        if (gpa >= 0.0f && gpa < threshold)
        {
            printf("%s - %s - GPA: %.2f\n",
                   students[i].id,
                   students[i].name,
                   gpa);
            found = 1;
        }
    }

    if (!found)
        printf("No students found below this GPA threshold.\n");
}

void reportIncompleteGrades(void)
{
    int i;
    int found = 0;

    printf("\nINCOMPLETE GRADE REPORT\n");

    for (i = 0; i < enrollmentCount; i++)
    {
        if (enrollments[i].status == 1 &&
            !isComplete(enrollments[i]))
        {
            printf("Student: %s | Course: %s | Semester: %s\n",
                   enrollments[i].studentId,
                   enrollments[i].courseCode,
                   enrollments[i].semester);
            found = 1;
        }
    }

    if (!found)
        printf("No incomplete grades found.\n");
}

void reportTopStudentsByDepartment(void)
{
    char department[100];
    int i;
    int bestIndex = -1;
    float bestGPA = -1.0f;
    float gpa;

    printf("Enter Department: ");

    if (scanf(" %99[^\n]", department) != 1)
    {
        clearInputLine();
        printf("Invalid department.\n");
        return;
    }

    clearInputLine();

    for (i = 0; i < studentCount; i++)
    {
        if (strcmp(students[i].department, department) != 0)
            continue;

        gpa = calculateCumulativeGPA(students[i].id);

        if (gpa >= 0.0f && gpa > bestGPA)
        {
            bestGPA = gpa;
            bestIndex = i;
        }
    }

    printf("\nTOP STUDENT IN %s\n", department);

    if (bestIndex == -1)
    {
        printf("No students with completed grades found in this department.\n");
        return;
    }

    printf("ID: %s\n", students[bestIndex].id);
    printf("Name: %s\n", students[bestIndex].name);
    printf("GPA: %.2f\n", bestGPA);
}

void exportReportsToCSV(void)
{
    FILE *file;
    int i;
    float gpa;

    file = fopen("academic_report.csv", "w");

    if (file == NULL)
    {
        printf("Could not create CSV file.\n");
        return;
    }

    fprintf(file,
            "Student ID,Full Name,Department,Year,Status,Cumulative GPA\n");

    for (i = 0; i < studentCount; i++)
    {
        gpa = calculateCumulativeGPA(students[i].id);

        writeCsvField(file, students[i].id);
        fputc(',', file);

        writeCsvField(file, students[i].name);
        fputc(',', file);

        writeCsvField(file, students[i].department);
        fprintf(file, ",%d,", students[i].year);

        if (students[i].active)
            writeCsvField(file, "Active");
        else
            writeCsvField(file, "Inactive");

        fputc(',', file);

        if (gpa < 0.0f)
            fprintf(file, "N/A\n");
        else
            fprintf(file, "%.2f\n", gpa);
    }

    if (fclose(file) != 0)
    {
        printf("Error closing CSV file.\n");
        return;
    }

    printf("Academic report exported to academic_report.csv\n");
}
