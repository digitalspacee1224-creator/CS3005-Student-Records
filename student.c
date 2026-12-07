#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "student.h"
#include "enrollment.h"
#include "persistence.h"

Student *students = NULL;
int studentCount = 0;
int studentCapacity = 0;

static int readLine(const char *prompt, char *buffer, int size)
{
    int ch;
    size_t length;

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
        ch = getchar();

        if (ch != '\n' && ch != EOF)
        {
            while ((ch = getchar()) != '\n' && ch != EOF)
            {
            }

            printf("Input is too long.\n");
            return 0;
        }
    }

    return buffer[0] != '\0';
}

static int readYear(const char *prompt, int *year)
{
    char buffer[32];
    char *endPointer;
    long value;

    if (!readLine(prompt, buffer, sizeof(buffer)))
        return 0;

    value = strtol(buffer, &endPointer, 10);

    if (endPointer == buffer || *endPointer != '\0' ||
        value < 1 || value > 4)
        return 0;

    *year = (int)value;
    return 1;
}

static int validEmail(const char *email)
{
    const char *at;
    const char *dot;
    const char *p;

    at = strchr(email, '@');

    if (at == NULL || at == email)
        return 0;

    if (strchr(at + 1, '@') != NULL)
        return 0;

    dot = strrchr(at + 1, '.');

    if (dot == NULL || dot == at + 1 || dot[1] == '\0')
        return 0;

    for (p = email; *p != '\0'; p++)
    {
        if (isspace((unsigned char)*p))
            return 0;
    }

    return 1;
}

static int validField(const char *value)
{
    return value[0] != '\0' && strchr(value, '|') == NULL;
}

static int growStudentArray(void)
{
    int newCapacity;
    Student *temp;

    if (studentCapacity == 0)
        newCapacity = 10;
    else
    {
        if (studentCapacity > 2147483647 / 2)
        {
            printf("Student capacity limit reached.\n");
            return 0;
        }

        newCapacity = studentCapacity * 2;
    }

    temp = realloc(students,
                   (size_t)newCapacity * sizeof(Student));

    if (temp == NULL)
    {
        printf("Memory allocation failed.\n");
        return 0;
    }

    students = temp;
    studentCapacity = newCapacity;

    return 1;
}

static int findStudent(const char *id)
{
    int i;

    for (i = 0; i < studentCount; i++)
    {
        if (strcmp(students[i].id, id) == 0)
            return i;
    }

    return -1;
}

static int hasEnrollmentHistory(const char *studentId)
{
    int i;

    for (i = 0; i < enrollmentCount; i++)
    {
        if (strcmp(enrollments[i].studentId, studentId) == 0)
            return 1;
    }

    return 0;
}

static void displayStudent(const Student *student)
{
    printf("\nID: %s\n", student->id);
    printf("Name: %s\n", student->name);
    printf("Department: %s\n", student->department);
    printf("Year: %d\n", student->year);
    printf("Email: %s\n", student->email);
    printf("Status: %s\n",
           student->active ? "Active" : "Inactive");
}

void addStudent(void)
{
    Student newStudent;

    if (!readLine("Enter Student ID: ",
                  newStudent.id, sizeof(newStudent.id)) ||
        !validField(newStudent.id))
    {
        printf("Invalid student ID.\n");
        return;
    }

    if (findStudent(newStudent.id) != -1)
    {
        printf("Student ID already exists.\n");
        return;
    }

    if (!readLine("Enter Full Name: ",
                  newStudent.name, sizeof(newStudent.name)) ||
        !validField(newStudent.name))
    {
        printf("Invalid name.\n");
        return;
    }

    if (!readLine("Enter Department: ",
                  newStudent.department,
                  sizeof(newStudent.department)) ||
        !validField(newStudent.department))
    {
        printf("Invalid department.\n");
        return;
    }

    if (!readYear("Enter Year of Study (1-4): ",
                  &newStudent.year))
    {
        printf("Invalid year.\n");
        return;
    }

    if (!readLine("Enter Email: ",
                  newStudent.email, sizeof(newStudent.email)) ||
        !validField(newStudent.email) ||
        !validEmail(newStudent.email))
    {
        printf("Invalid email.\n");
        return;
    }

    newStudent.active = 1;

    if (studentCount == studentCapacity)
    {
        if (!growStudentArray())
            return;
    }

    students[studentCount++] = newStudent;
    markDatabaseAsChanged();

    printf("Student added successfully.\n");
}

void viewStudents(void)
{
    int i;

    if (studentCount == 0)
    {
        printf("No students available.\n");
        return;
    }

    for (i = 0; i < studentCount; i++)
        displayStudent(&students[i]);
}

void searchStudent(void)
{
    char id[20];
    int index;

    if (!readLine("Enter Student ID: ", id, sizeof(id)))
    {
        printf("Invalid ID.\n");
        return;
    }

    index = findStudent(id);

    if (index == -1)
    {
        printf("Student not found.\n");
        return;
    }

    displayStudent(&students[index]);
}

void updateStudent(void)
{
    char id[20];
    Student updatedStudent;
    int index;

    if (!readLine("Enter Student ID to update: ",
                  id, sizeof(id)))
    {
        printf("Invalid ID.\n");
        return;
    }

    index = findStudent(id);

    if (index == -1)
    {
        printf("Student not found.\n");
        return;
    }

    updatedStudent = students[index];

    if (!readLine("Enter new Full Name: ",
                  updatedStudent.name,
                  sizeof(updatedStudent.name)) ||
        !validField(updatedStudent.name))
    {
        printf("Invalid name.\n");
        return;
    }

    if (!readLine("Enter new Department: ",
                  updatedStudent.department,
                  sizeof(updatedStudent.department)) ||
        !validField(updatedStudent.department))
    {
        printf("Invalid department.\n");
        return;
    }

    if (!readYear("Enter new Year (1-4): ",
                  &updatedStudent.year))
    {
        printf("Invalid year.\n");
        return;
    }

    if (!readLine("Enter new Email: ",
                  updatedStudent.email,
                  sizeof(updatedStudent.email)) ||
        !validField(updatedStudent.email) ||
        !validEmail(updatedStudent.email))
    {
        printf("Invalid email.\n");
        return;
    }

    students[index] = updatedStudent;
    markDatabaseAsChanged();

    printf("Student updated successfully.\n");
}

void deleteStudent(void)
{
    char id[20];
    int index;
    int i;

    if (!readLine("Enter Student ID to delete: ",
                  id, sizeof(id)))
    {
        printf("Invalid ID.\n");
        return;
    }

    index = findStudent(id);

    if (index == -1)
    {
        printf("Student not found.\n");
        return;
    }

    if (hasEnrollmentHistory(id))
    {
        printf("Cannot delete this student because enrollment history exists.\n");
        printf("You can change the student's status to inactive instead.\n");
        return;
    }

    for (i = index; i < studentCount - 1; i++)
        students[i] = students[i + 1];

    studentCount--;
    markDatabaseAsChanged();

    printf("Student deleted successfully.\n");
}

void changeStudentStatus(void)
{
    char id[20];
    char statusInput[16];
    int index;
    int status;

    if (!readLine("Enter Student ID: ", id, sizeof(id)))
    {
        printf("Invalid ID.\n");
        return;
    }

    index = findStudent(id);

    if (index == -1)
    {
        printf("Student not found.\n");
        return;
    }

    if (!readLine("Enter 1 for Active or 0 for Inactive: ",
                  statusInput, sizeof(statusInput)) ||
        (strcmp(statusInput, "0") != 0 &&
         strcmp(statusInput, "1") != 0))
    {
        printf("Invalid status.\n");
        return;
    }

    status = statusInput[0] - '0';

    if (students[index].active == status)
    {
        printf("Student already has this status.\n");
        return;
    }

    students[index].active = status;
    markDatabaseAsChanged();

    printf("Student status updated successfully.\n");
}

void freeStudents(void)
{
    free(students);
    students = NULL;
    studentCount = 0;
    studentCapacity = 0;
}
