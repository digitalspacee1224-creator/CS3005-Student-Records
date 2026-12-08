#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include "course.h"
#include "enrollment.h"
#include "persistence.h"

Course *courses = NULL;
int courseCount = 0;
int courseCapacity = 0;

static int readLine(const char *prompt, char *buffer, size_t size)
{
    size_t length;
    int ch;

    printf("%s", prompt);

    if (fgets(buffer, (int)size, stdin) == NULL)
        return 0;

    length = strlen(buffer);

    if (length > 0 && buffer[length - 1] == '\n')
        buffer[length - 1] = '\0';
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

    return 1;
}

static int readPositiveInt(const char *prompt, int *value)
{
    char buffer[64];
    char *end;
    long number;

    if (!readLine(prompt, buffer, sizeof(buffer)))
        return 0;

    errno = 0;
    number = strtol(buffer, &end, 10);

    while (isspace((unsigned char)*end))
        end++;

    if (buffer == end || *end != '\0' ||
        errno == ERANGE || number <= 0 || number > INT_MAX)
        return 0;

    *value = (int)number;
    return 1;
}

static int validText(const char *text)
{
    int hasContent = 0;

    if (text == NULL || strchr(text, '|') != NULL)
        return 0;

    while (*text)
    {
        if (!isspace((unsigned char)*text))
            hasContent = 1;

        text++;
    }

    return hasContent;
}

static int validCourseCode(const char *code)
{
    const unsigned char *p = (const unsigned char *)code;

    if (!validText(code))
        return 0;

    while (*p)
    {
        if (isspace(*p))
            return 0;

        p++;
    }

    return 1;
}

static int growCourseArray(void)
{
    int newCapacity;
    Course *temp;

    if (courseCapacity > INT_MAX / 2)
    {
        printf("Course storage limit reached.\n");
        return 0;
    }

    newCapacity = courseCapacity == 0 ? 10 : courseCapacity * 2;

    if ((size_t)newCapacity > (size_t)-1 / sizeof(Course))
        return 0;

    temp = realloc(courses, (size_t)newCapacity * sizeof(Course));

    if (temp == NULL)
    {
        printf("Memory allocation failed.\n");
        return 0;
    }

    courses = temp;
    courseCapacity = newCapacity;

    return 1;
}

static int findCourse(const char *code)
{
    int i;

    for (i = 0; i < courseCount; i++)
    {
        if (strcmp(courses[i].code, code) == 0)
            return i;
    }

    return -1;
}

static int countActiveEnrollments(const char *courseCode)
{
    int i, j;
    int count;
    int maxCount = 0;

    for (i = 0; i < enrollmentCount; i++)
    {
        if (strcmp(enrollments[i].courseCode, courseCode) != 0 ||
            enrollments[i].status != 1)
            continue;

        count = 0;

        for (j = 0; j < enrollmentCount; j++)
        {
            if (strcmp(enrollments[j].courseCode, courseCode) == 0 &&
                strcmp(enrollments[j].semester, enrollments[i].semester) == 0 &&
                enrollments[j].status == 1)
            {
                count++;
            }
        }

        if (count > maxCount)
            maxCount = count;
    }

    return maxCount;
}

static int hasEnrollmentHistory(const char *courseCode)
{
    int i;

    for (i = 0; i < enrollmentCount; i++)
    {
        if (strcmp(enrollments[i].courseCode, courseCode) == 0)
            return 1;
    }

    return 0;
}

static void displayCourse(const Course *course)
{
    printf("\nCode: %s\n", course->code);
    printf("Name: %s\n", course->name);
    printf("Credits: %d\n", course->credits);
    printf("Capacity: %d\n", course->capacity);
}

void addCourse(void)
{
    Course newCourse;

    if (!readLine("Enter Course Code: ",
                  newCourse.code, sizeof(newCourse.code)) ||
        !validCourseCode(newCourse.code))
    {
        printf("Invalid course code.\n");
        return;
    }

    if (findCourse(newCourse.code) != -1)
    {
        printf("Course already exists.\n");
        return;
    }

    if (!readLine("Enter Course Name: ",
                  newCourse.name, sizeof(newCourse.name)) ||
        !validText(newCourse.name))
    {
        printf("Invalid course name.\n");
        return;
    }

    if (!readPositiveInt("Enter Credits: ", &newCourse.credits))
    {
        printf("Invalid credits.\n");
        return;
    }

    if (!readPositiveInt("Enter Course Capacity: ",
                         &newCourse.capacity))
    {
        printf("Invalid capacity.\n");
        return;
    }

    if (courseCount == courseCapacity && !growCourseArray())
        return;

    courses[courseCount++] = newCourse;
    markDatabaseAsChanged();

    printf("Course added successfully.\n");
}

void viewCourses(void)
{
    int i;

    if (courseCount == 0)
    {
        printf("No courses available.\n");
        return;
    }

    for (i = 0; i < courseCount; i++)
        displayCourse(&courses[i]);
}

void searchCourse(void)
{
    char code[20];
    int index;

    if (!readLine("Enter Course Code: ", code, sizeof(code)) ||
        !validCourseCode(code))
    {
        printf("Invalid course code.\n");
        return;
    }

    index = findCourse(code);

    if (index == -1)
    {
        printf("Course not found.\n");
        return;
    }

    displayCourse(&courses[index]);
}

void updateCourse(void)
{
    char code[20];
    char newName[100];
    int index;
    int newCredits;
    int newCapacity;
    int activeCount;

    if (!readLine("Enter Course Code to update: ",
                  code, sizeof(code)) ||
        !validCourseCode(code))
    {
        printf("Invalid course code.\n");
        return;
    }

    index = findCourse(code);

    if (index == -1)
    {
        printf("Course not found.\n");
        return;
    }

    if (!readLine("Enter new Course Name: ",
                  newName, sizeof(newName)) ||
        !validText(newName))
    {
        printf("Invalid course name.\n");
        return;
    }

    if (!readPositiveInt("Enter new Credits: ", &newCredits))
    {
        printf("Invalid credits.\n");
        return;
    }

    if (!readPositiveInt("Enter new Capacity: ", &newCapacity))
    {
        printf("Invalid capacity.\n");
        return;
    }

    activeCount = countActiveEnrollments(code);

    if (newCapacity < activeCount)
    {
        printf("Capacity cannot be lower than the maximum active enrollments in one semester (%d).\n",
               activeCount);
        return;
    }

    strcpy(courses[index].name, newName);
    courses[index].credits = newCredits;
    courses[index].capacity = newCapacity;

    markDatabaseAsChanged();

    printf("Course updated successfully.\n");
}

void deleteCourse(void)
{
    char code[20];
    int index;
    int i;

    if (!readLine("Enter Course Code to delete: ",
                  code, sizeof(code)) ||
        !validCourseCode(code))
    {
        printf("Invalid course code.\n");
        return;
    }

    index = findCourse(code);

    if (index == -1)
    {
        printf("Course not found.\n");
        return;
    }

    if (hasEnrollmentHistory(code))
    {
        printf("Cannot delete this course because enrollment history exists.\n");
        return;
    }

    for (i = index; i < courseCount - 1; i++)
        courses[i] = courses[i + 1];

    courseCount--;
    markDatabaseAsChanged();

    printf("Course deleted successfully.\n");
}

void freeCourses(void)
{
    free(courses);
    courses = NULL;
    courseCount = 0;
    courseCapacity = 0;
}
