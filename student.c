#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "student.h"

Student *students = NULL;
int studentCount = 0;
int studentCapacity = 0;

static int growStudentArray(void)
{
int newCapacity = (studentCapacity == 0) ? 10 : studentCapacity * 2;

Student *temp = realloc(students, newCapacity * sizeof(Student));

if (temp == NULL)
{
    printf("Memory allocation failed!\n");
    return 0;
}

students = temp;
studentCapacity = newCapacity;
return 1;}

static int findStudent(const char *id)
{
int i;

for (i = 0; i < studentCount; i++)
{
    if (strcmp(students[i].id, id) == 0)
        return i;
}

return -1;}

void addStudent(void)
{
Student newStudent;

printf("Enter Student ID: ");
scanf("%19s", newStudent.id);

if (findStudent(newStudent.id) != -1)
{
    printf("Student ID already exists!\n");
    return;
}

printf("Enter Full Name: ");
scanf(" %99[^\n]", newStudent.name);

printf("Enter Department: ");
scanf(" %99[^\n]", newStudent.department);

printf("Enter Year of Study (1-4): ");

if (scanf("%d", &newStudent.year) != 1 ||
    newStudent.year < 1 || newStudent.year > 4)
{
    printf("Invalid year!\n");
    return;
}

printf("Enter Email: ");
scanf("%99s", newStudent.email);

if (strchr(newStudent.email, '@') == NULL ||
    strchr(newStudent.email, '.') == NULL)
{
    printf("Invalid email!\n");
    return;
}

newStudent.active = 1;

if (studentCount == studentCapacity)
{
    if (!growStudentArray())
        return;
}

students[studentCount++] = newStudent;

printf("Student added successfully!\n");}

void viewStudents(void)
{
int i;

if (studentCount == 0)
{
    printf("No students available.\n");
    return;
}

for (i = 0; i < studentCount; i++)
{
    printf("\nID: %s\n", students[i].id);
    printf("Name: %s\n", students[i].name);
    printf("Department: %s\n", students[i].department);
    printf("Year: %d\n", students[i].year);
    printf("Email: %s\n", students[i].email);
    printf("Status: %s\n",
           students[i].active ? "Active" : "Inactive");
}}

void searchStudent(void)
{
char id[20];
int index;

printf("Enter Student ID: ");
scanf("%19s", id);

index = findStudent(id);

if (index == -1)
{
    printf("Student not found.\n");
    return;
}

printf("\nID: %s\n", students[index].id);
printf("Name: %s\n", students[index].name);
printf("Department: %s\n", students[index].department);
printf("Year: %d\n", students[index].year);
printf("Email: %s\n", students[index].email);
printf("Status: %s\n",
       students[index].active ? "Active" : "Inactive");}

void updateStudent(void)
{
char id[20];
char newEmail[100];
int index;
int newYear;

printf("Enter Student ID to update: ");
scanf("%19s", id);

index = findStudent(id);

if (index == -1)
{
    printf("Student not found.\n");
    return;
}

printf("Enter new Full Name: ");
scanf(" %99[^\n]", students[index].name);

printf("Enter new Department: ");
scanf(" %99[^\n]", students[index].department);

printf("Enter new Year (1-4): ");

if (scanf("%d", &newYear) != 1 ||
    newYear < 1 || newYear > 4)
{
    printf("Invalid year!\n");
    return;
}

printf("Enter new Email: ");
scanf("%99s", newEmail);

if (strchr(newEmail, '@') == NULL ||
    strchr(newEmail, '.') == NULL)
{
    printf("Invalid email!\n");
    return;
}

students[index].year = newYear;
strcpy(students[index].email, newEmail);

printf("Student updated successfully!\n");}

void deleteStudent(void)
{
char id[20];
int index;
int i;

printf("Enter Student ID to delete: ");
scanf("%19s", id);

index = findStudent(id);

if (index == -1)
{
    printf("Student not found.\n");
    return;
}

for (i = index; i < studentCount - 1; i++)
    students[i] = students[i + 1];

studentCount--;

printf("Student deleted successfully.\n");}

void changeStudentStatus(void)
{
char id[20];
int index;
int status;

printf("Enter Student ID: ");
scanf("%19s", id);

index = findStudent(id);

if (index == -1)
{
    printf("Student not found.\n");
    return;
}

printf("Enter 1 for Active or 0 for Inactive: ");

if (scanf("%d", &status) != 1 ||
    (status != 0 && status != 1))
{
printf("Invalid status!\n");
    return;
}

students[index].active = status;

printf("Student status updated successfully.\n");}

void freeStudents(void)
{
free(students);
students = NULL;
studentCount = 0;
studentCapacity = 0;
}
