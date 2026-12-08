#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include "enrollment.h"
#include "student.h"
#include "course.h"
#include "persistence.h"

Enrollment *enrollments = NULL;
int enrollmentCount = 0;
int enrollmentCapacity = 0;

static int readToken(const char *prompt, char *buffer, size_t size)
{
    size_t length;
    int ch;
    size_t i;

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

    if (buffer[0] == '\0' || strchr(buffer, '|') != NULL)
        return 0;

    for (i = 0; buffer[i] != '\0'; i++)
    {
        if (isspace((unsigned char)buffer[i]))
            return 0;
    }

    return 1;
}

static int readStatus(const char *prompt, int *status)
{
    char buffer[32];
    char *end;
    long value;

    if (!readToken(prompt, buffer, sizeof(buffer)))
        return 0;

    errno = 0;
    value = strtol(buffer, &end, 10);

    if (errno == ERANGE || *end != '\0' ||
        (value != 0 && value != 1))
        return 0;

    *status = (int)value;
    return 1;
}

static int growEnrollmentArray(void)
{
    int newCapacity;
    Enrollment *temp;

    if (enrollmentCapacity > INT_MAX / 2)
    {
        printf("Enrollment storage limit reached.\n");
        return 0;
    }

    newCapacity = enrollmentCapacity == 0
                    ? 10
                    : enrollmentCapacity * 2;

    if ((size_t)newCapacity > (size_t)-1 / sizeof(Enrollment))
        return 0;

    temp = realloc(enrollments,
                   (size_t)newCapacity * sizeof(Enrollment));

    if (temp == NULL)
    {
        printf("Memory allocation failed.\n");
        return 0;
    }

    enrollments = temp;
    enrollmentCapacity = newCapacity;

    return 1;
}

static int findEnrollment(const char *studentId,
                          const char *courseCode,
                          const char *semester)
{
    int i;

    for (i = 0; i < enrollmentCount; i++)
    {
        if (strcmp(enrollments[i].studentId, studentId) == 0 &&
            strcmp(enrollments[i].courseCode, courseCode) == 0 &&
            strcmp(enrollments[i].semester, semester) == 0)
        {
            return i;
        }
    }

    return -1;
}

static int findStudentForEnrollment(const char *id)
{
    int i;

    for (i = 0; i < studentCount; i++)
    {
        if (strcmp(students[i].id, id) == 0 &&
            students[i].active)
        {
            return i;
        }
    }

    return -1;
}

static int findCourseForEnrollment(const char *code)
{
    int i;

    for (i = 0; i < courseCount; i++)
    {
        if (strcmp(courses[i].code, code) == 0)
            return i;
    }

    return -1;
}

static int countActiveEnrollments(const char *courseCode,
                                  const char *semester)
{
    int i;
    int count = 0;

    for (i = 0; i < enrollmentCount; i++)
    {
        if (strcmp(enrollments[i].courseCode, courseCode) == 0 &&
            strcmp(enrollments[i].semester, semester) == 0 &&
            enrollments[i].status == 1)
        {
            count++;
        }
    }

    return count;
}

static void displayEnrollment(const Enrollment *enrollment)
{
    printf("\nStudent ID: %s\n", enrollment->studentId);
    printf("Course Code: %s\n", enrollment->courseCode);
    printf("Semester: %s\n", enrollment->semester);
    printf("Status: %s\n",
           enrollment->status == 1 ? "Active" : "Withdrawn");
}

void addEnrollment(void)
{
    Enrollment newEnrollment;
    int courseIndex;

    if (!readToken("Enter Student ID: ",
                   newEnrollment.studentId,
                   sizeof(newEnrollment.studentId)))
    {
        printf("Invalid student ID.\n");
        return;
    }

    if (findStudentForEnrollment(newEnrollment.studentId) == -1)
    {
        printf("Active student not found.\n");
        return;
    }

    if (!readToken("Enter Course Code: ",
                   newEnrollment.courseCode,
                   sizeof(newEnrollment.courseCode)))
    {
        printf("Invalid course code.\n");
        return;
    }

    courseIndex = findCourseForEnrollment(newEnrollment.courseCode);

    if (courseIndex == -1)
    {
        printf("Course not found.\n");
        return;
    }

    if (!readToken("Enter Semester: ",
                   newEnrollment.semester,
                   sizeof(newEnrollment.semester)))
    {
        printf("Invalid semester.\n");
        return;
    }

    if (findEnrollment(newEnrollment.studentId,
                       newEnrollment.courseCode,
                       newEnrollment.semester) != -1)
    {
        printf("An enrollment record already exists for this semester.\n");
        printf("Use the status option to reactivate it if withdrawn.\n");
        return;
    }

    if (countActiveEnrollments(newEnrollment.courseCode,
                               newEnrollment.semester)
        >= courses[courseIndex].capacity)
    {
        printf("Course capacity is full.\n");
        return;
    }

    newEnrollment.status = 1;

    newEnrollment.assignmentMark = 0.0f;
    newEnrollment.midtermMark = 0.0f;
    newEnrollment.finalMark = 0.0f;

    newEnrollment.assignmentSubmitted = 0;
    newEnrollment.midtermSubmitted = 0;
    newEnrollment.finalSubmitted = 0;

    newEnrollment.assignmentWeight = 30.0f;
    newEnrollment.midtermWeight = 30.0f;
    newEnrollment.finalWeight = 40.0f;

    if (enrollmentCount == enrollmentCapacity)
    {
        if (!growEnrollmentArray())
            return;
    }

    enrollments[enrollmentCount++] = newEnrollment;
    markDatabaseAsChanged();

    printf("Enrollment added successfully.\n");
}

void viewEnrollments(void)
{
    int i;

    if (enrollmentCount == 0)
    {
        printf("No enrollments available.\n");
        return;
    }

    for (i = 0; i < enrollmentCount; i++)
        displayEnrollment(&enrollments[i]);
}

void searchEnrollment(void)
{
    char studentId[20];
    char courseCode[20];
    char semester[30];
    int index;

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

    index = findEnrollment(studentId, courseCode, semester);

    if (index == -1)
    {
        printf("Enrollment not found.\n");
        return;
    }

    displayEnrollment(&enrollments[index]);
}

void updateEnrollmentStatus(void)
{
    char studentId[20];
    char courseCode[20];
    char semester[30];
    int index;
    int status;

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

    index = findEnrollment(studentId, courseCode, semester);

    if (index == -1)
    {
        printf("Enrollment not found.\n");
        return;
    }

    if (!readStatus("Enter 1 for Active or 0 for Withdrawn: ",
                    &status))
    {
        printf("Invalid status.\n");
        return;
    }

    if (status == enrollments[index].status)
    {
        printf("Enrollment already has this status.\n");
        return;
    }

    if (status == 1)
    {
        int courseIndex;

        if (findStudentForEnrollment(studentId) == -1)
        {
            printf("Student is inactive or does not exist.\n");
            return;
        }

        courseIndex = findCourseForEnrollment(courseCode);

        if (courseIndex == -1)
        {
            printf("Course does not exist.\n");
            return;
        }

        if (countActiveEnrollments(courseCode, semester)
            >= courses[courseIndex].capacity)
        {
            printf("Course capacity is full.\n");
            return;
        }
    }

    enrollments[index].status = status;
    markDatabaseAsChanged();

    printf("Enrollment status updated successfully.\n");
}

void withdrawEnrollment(void)
{
    char studentId[20];
    char courseCode[20];
    char semester[30];
    int index;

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

    index = findEnrollment(studentId, courseCode, semester);

    if (index == -1)
    {
        printf("Enrollment not found.\n");
        return;
    }

    if (enrollments[index].status == 0)
    {
        printf("This enrollment is already withdrawn.\n");
        return;
    }

    enrollments[index].status = 0;
    markDatabaseAsChanged();

    printf("Enrollment withdrawn successfully.\n");
}

void freeEnrollments(void)
{
    free(enrollments);
    enrollments = NULL;
    enrollmentCount = 0;
    enrollmentCapacity = 0;
}
