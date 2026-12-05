#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "course.h"

Course *courses = NULL;
int courseCount = 0;
int courseCapacity = 0;

static int growCourseArray(void)
{
int newCapacity = (courseCapacity == 0) ? 10 : courseCapacity * 2;

Course *temp = realloc(courses, newCapacity * sizeof(Course));

if (temp == NULL)
{
    printf("Memory allocation failed!\n");
    return 0;
}

courses = temp;
courseCapacity = newCapacity;
return 1;}

static int findCourse(const char *code)
{
int i;

for (i = 0; i < courseCount; i++)
{
    if (strcmp(courses[i].code, code) == 0)
        return i;
}

return -1;}

void addCourse(void)
{
Course newCourse;

printf("Enter Course Code: ");
scanf("%19s", newCourse.code);

if (findCourse(newCourse.code) != -1)
{
    printf("Course already exists!\n");
    return;
}

printf("Enter Course Name: ");
scanf(" %99[^\n]", newCourse.name);

printf("Enter Credits: ");

if (scanf("%d", &newCourse.credits) != 1 || newCourse.credits <= 0)
{
    printf("Invalid credits!\n");
    return;
}

printf("Enter Course Capacity: ");

if (scanf("%d", &newCourse.capacity) != 1 || newCourse.capacity <= 0)
{
    printf("Invalid capacity!\n");
    return;
}

if (courseCount == courseCapacity && !growCourseArray())
    return;

courses[courseCount++] = newCourse;

printf("Course added successfully!\n");}

void viewCourses(void)
{
int i;

if (courseCount == 0)
{
    printf("No courses available.\n");
    return;
}

for (i = 0; i < courseCount; i++)
{
    printf("\nCode: %s\n", courses[i].code);
    printf("Name: %s\n", courses[i].name);
    printf("Credits: %d\n", courses[i].credits);
    printf("Capacity: %d\n", courses[i].capacity);
}}

void searchCourse(void)
{
char code[20];
int index;

printf("Enter Course Code: ");
scanf("%19s", code);

index = findCourse(code);

if (index == -1)
{
    printf("Course not found.\n");
    return;
}

printf("\nCode: %s\n", courses[index].code);
printf("Name: %s\n", courses[index].name);
printf("Credits: %d\n", courses[index].credits);
printf("Capacity: %d\n", courses[index].capacity);}

void updateCourse(void)
{
char code[20];
int index;
int credits;
int capacity;

printf("Enter Course Code to update: ");
scanf("%19s", code);

index = findCourse(code);

if (index == -1)
{
    printf("Course not found.\n");
    return;
}

printf("Enter new Course Name: ");
scanf(" %99[^\n]", courses[index].name);

printf("Enter new Credits: ");

if (scanf("%d", &credits) != 1 || credits <= 0)
{
    printf("Invalid credits!\n");
    return;
}

printf("Enter new Capacity: ");

if (scanf("%d", &capacity) != 1 || capacity <= 0)
{
    printf("Invalid capacity!\n");
    return;
}

courses[index].credits = credits;
courses[index].capacity = capacity;

printf("Course updated successfully!\n");}

void deleteCourse(void)
{
char code[20];
int index;
int i;

printf("Enter Course Code to delete: ");
scanf("%19s", code);

index = findCourse(code);

if (index == -1)
{
    printf("Course not found.\n");
    return;
}

for (i = index; i < courseCount - 1; i++)
    courses[i] = courses[i + 1];

courseCount--;

printf("Course deleted successfully.\n");}

void freeCourses(void)
{
free(courses);
courses = NULL;
courseCount = 0;
courseCapacity = 0;
}
