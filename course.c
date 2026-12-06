
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "course.h"
#include "enrollment.h"
#include "persistence.h"

Course *courses = NULL;
int courseCount = 0;
int courseCapacity = 0;

static void clearInputLine(void)
{
    int ch;

    while ((ch = getchar()) != '\n' && ch != EOF)
    {
    }
}

static int readPositiveInt(const char *prompt, int *value)
{
    int result;

    printf("%s", prompt);
    result = scanf("%d", value);

    if (result != 1)
    {
        clearInputLine();
        return 0;
    }

    clearInputLine();

    if (*value <= 0)
        return 0;

    return 1;
}

static int validText(const char *text)
{
    return text[0] != '\0' && strchr(text, '|') == NULL;
}

static int growCourseArray(void)
{
    int newCapacity;
    Course *temp;

    newCapacity = courseCapacity == 0 ? 10 : courseCapacity * 2;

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

    printf("Enter Course Code: ");

    if (scanf("%19s", newCourse.code) != 1)
    {
        clearInputLine();
        printf("Invalid course code.\n");
        return;
    }

    clearInputLine();

    if (!validText(newCourse.code))
    {
        printf("Invalid course code.\n");
        return;
    }

    if (findCourse(newCourse.code) != -1)
    {
        printf("Course already exists.\n");
        return;
    }

    printf("Enter Course Name: ");

    if (scanf(" %99[^\n]", newCourse.name) != 1)
    {
        clearInputLine();
        printf("Invalid course name.\n");
        return;
    }

    clearInputLine();

    if (!validText(newCourse.name))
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

    if (courseCount == courseCapacity)
    {
        if (!growCourseArray())
            return;
    }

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

    printf("Enter Course Code: ");

    if (scanf("%19s", code) != 1)
    {
        clearInputLine();
        printf("Invalid course code.\n");
        return;
    }

    clearInputLine();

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

    printf("Enter Course Code to update: ");

    if (scanf("%19s", code) != 1)
    {
        clearInputLine();
        printf("Invalid course code.\n");
        return;
    }

    clearInputLine();

    index = findCourse(code);

    if (index == -1)
    {
        printf("Course not found.\n");
        return;
    }

    printf("Enter new Course Name: ");

    if (scanf(" %99[^\n]", newName) != 1)
    {
        clearInputLine();
        printf("Invalid course name.\n");
        return;
    }

    clearInputLine();

    if (!validText(newName))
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

    printf("Enter Course Code to delete: ");

    if (scanf("%19s", code) != 1)
    {
        clearInputLine();
        printf("Invalid course code.\n");
        return;
    }

    clearInputLine();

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
