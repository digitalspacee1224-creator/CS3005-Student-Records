
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "enrollment.h"
#include "student.h"
#include "course.h"

Enrollment *enrollments = NULL;
int enrollmentCount = 0;
int enrollmentCapacity = 0;

static int growEnrollmentArray(void)
{
    int newCapacity = enrollmentCapacity == 0 ? 10 : enrollmentCapacity * 2;
    Enrollment *temp = realloc(enrollments, newCapacity * sizeof(Enrollment));

    if (temp == NULL)
    {
        printf("Memory allocation failed!\n");
        return 0;
    }

    enrollments = temp;
    enrollmentCapacity = newCapacity;
    return 1;
}

static int findEnrollment(const char *studentId, const char *courseCode, const char *semester)
{
    int i;

    for (i = 0; i < enrollmentCount; i++)
    {
        if (strcmp(enrollments[i].studentId, studentId) == 0 &&
            strcmp(enrollments[i].courseCode, courseCode) == 0 &&
            strcmp(enrollments[i].semester, semester) == 0)
            return i;
    }

    return -1;
}

static int findStudentForEnrollment(const char *id)
{
    int i;

    for (i = 0; i < studentCount; i++)
    {
        if (strcmp(students[i].id, id) == 0 && students[i].active)
            return i;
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

static int countActiveEnrollments(const char *courseCode, const char *semester)
{
    int i;
    int count = 0;

    for (i = 0; i < enrollmentCount; i++)
    {
        if (strcmp(enrollments[i].courseCode, courseCode) == 0 &&
            strcmp(enrollments[i].semester, semester) == 0 &&
            enrollments[i].status == 1)
            count++;
    }

    return count;
}

void addEnrollment(void)
{
    Enrollment newEnrollment;
    int courseIndex;

    printf("Enter Student ID: ");
    scanf("%19s", newEnrollment.studentId);

    if (findStudentForEnrollment(newEnrollment.studentId) == -1)
    {
        printf("Active student not found.\n");
        return;
    }

    printf("Enter Course Code: ");
    scanf("%19s", newEnrollment.courseCode);

    courseIndex = findCourseForEnrollment(newEnrollment.courseCode);

    if (courseIndex == -1)
    {
        printf("Course not found.\n");
        return;
    }

    printf("Enter Semester: ");
    scanf("%29s", newEnrollment.semester);

    if (findEnrollment(newEnrollment.studentId, newEnrollment.courseCode,
                       newEnrollment.semester) != -1)
    {
        printf("An enrollment record already exists for this semester. Use the status option to reactivate it if withdrawn.\n");
        return;
    }

    if (countActiveEnrollments(newEnrollment.courseCode, newEnrollment.semester)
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

    if (enrollmentCount == enrollmentCapacity && !growEnrollmentArray())
        return;

    enrollments[enrollmentCount++] = newEnrollment;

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
    {
        printf("\nStudent ID: %s\n", enrollments[i].studentId);
        printf("Course Code: %s\n", enrollments[i].courseCode);
        printf("Semester: %s\n", enrollments[i].semester);
        printf("Status: %s\n", enrollments[i].status == 1 ? "Active" : "Withdrawn");
    }
}

void searchEnrollment(void)
{
    char studentId[20];
    char courseCode[20];
    char semester[30];
    int index;

    printf("Enter Student ID: ");
    scanf("%19s", studentId);

    printf("Enter Course Code: ");
    scanf("%19s", courseCode);

    printf("Enter Semester: ");
    scanf("%29s", semester);

    index = findEnrollment(studentId, courseCode, semester);

    if (index == -1)
    {
        printf("Enrollment not found.\n");
        return;
    }

    printf("Student ID: %s\n", enrollments[index].studentId);
    printf("Course Code: %s\n", enrollments[index].courseCode);
    printf("Semester: %s\n", enrollments[index].semester);
    printf("Status: %s\n", enrollments[index].status == 1 ? "Active" : "Withdrawn");
}

void updateEnrollmentStatus(void)
{
    char studentId[20];
    char courseCode[20];
    char semester[30];
    int index;
    int status;

    printf("Enter Student ID: ");
    scanf("%19s", studentId);

    printf("Enter Course Code: ");
    scanf("%19s", courseCode);

    printf("Enter Semester: ");
    scanf("%29s", semester);

    index = findEnrollment(studentId, courseCode, semester);

    if (index == -1)
    {
        printf("Enrollment not found.\n");
        return;
    }

    printf("Enter 1 for Active or 0 for Withdrawn: ");

    if (scanf("%d", &status) != 1 || (status != 0 && status != 1))
    {
        printf("Invalid status.\n");
        return;
    }

    if (status == 1 && enrollments[index].status == 0)
    {
        int courseIndex = findCourseForEnrollment(courseCode);

        if (findStudentForEnrollment(studentId) == -1)
        {
            printf("Student is inactive or does not exist.\n");
            return;
        }

        if (courseIndex == -1)
        {
            printf("Course does not exist.\n");
            return;
        }

        if (countActiveEnrollments(courseCode, semester) >= courses[courseIndex].capacity)
        {
            printf("Course capacity is full.\n");
            return;
        }
    }

    enrollments[index].status = status;

    printf("Enrollment status updated.\n");
}

void withdrawEnrollment(void)
{
    char studentId[20];
    char courseCode[20];
    char semester[30];
    int index;

    printf("Enter Student ID: ");
    scanf("%19s", studentId);

    printf("Enter Course Code: ");
    scanf("%19s", courseCode);

    printf("Enter Semester: ");
    scanf("%29s", semester);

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

    printf("Enrollment withdrawn successfully.\n");
}

void freeEnrollments(void)
{
    free(enrollments);
    enrollments = NULL;
    enrollmentCount = 0;
    enrollmentCapacity = 0;
}
