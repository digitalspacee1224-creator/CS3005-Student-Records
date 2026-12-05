#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "persistence.h"
#include "student.h"
#include "course.h"
#include "enrollment.h"

static int unsavedChanges = 0;

int databaseHasUnsavedChanges(void)
{
return unsavedChanges;
}

void markDatabaseAsSaved(void)
{
unsavedChanges = 0;
}

int saveDatabase(const char *filename)
{
FILE *file;
char temporaryFile[256];
int i;

if (snprintf(temporaryFile, sizeof(temporaryFile),
             "%s.tmp", filename) >= (int)sizeof(temporaryFile))
    return 0;

file = fopen(temporaryFile, "w");

if (file == NULL)
    return 0;

fprintf(file, "STUDENT_COUNT %d\n", studentCount);

for (i = 0; i < studentCount; i++)
{
    fprintf(file, "%s|%s|%s|%d|%s|%d\n",
            students[i].id,
            students[i].name,
            students[i].department,
            students[i].year,
            students[i].email,
            students[i].active);
}

fprintf(file, "COURSE_COUNT %d\n", courseCount);

for (i = 0; i < courseCount; i++)
{
    fprintf(file, "%s|%s|%d|%d\n",
            courses[i].code,
            courses[i].name,
            courses[i].credits,
            courses[i].capacity);
}

fprintf(file, "ENROLLMENT_COUNT %d\n", enrollmentCount);

for (i = 0; i < enrollmentCount; i++)
{
    fprintf(file, "%s|%s|%s|%d|%.2f|%.2f|%.2f|%d|%d|%d\n",
            enrollments[i].studentId,
            enrollments[i].courseCode,
            enrollments[i].semester,
            enrollments[i].status,
            enrollments[i].assignmentMark,
            enrollments[i].midtermMark,
            enrollments[i].finalMark,
            enrollments[i].assignmentSubmitted,
            enrollments[i].midtermSubmitted,
            enrollments[i].finalSubmitted);
}

if (fclose(file) != 0)
{
    remove(temporaryFile);
    return 0;
}

remove(filename);

if (rename(temporaryFile, filename) != 0)
{
    remove(temporaryFile);
    return 0;
}

markDatabaseAsSaved();
printf("Database saved successfully.\n");
return 1;}

int loadDatabase(const char *filename)
{
FILE *file = fopen(filename, "r");
int i;
int count;

if (file == NULL)
{
    printf("Database file not found. Starting with an empty database.\n");
    return 1;
}

if (fscanf(file, "STUDENT_COUNT %d\n", &count) != 1 ||
    count < 0 || count > 100000)
{
    fclose(file);
    printf("Invalid student data.\n");
    return 0;
}

Student *newStudents = NULL;

if (count > 0)
{
    newStudents = malloc(count * sizeof(Student));

    if (newStudents == NULL)
    {
        fclose(file);
        return 0;
    }
}

for (i = 0; i < count; i++)
{
    if (fscanf(file, "%19[^|]|%99[^|]|%99[^|]|%d|%99[^|]|%d\n",
               newStudents[i].id,
               newStudents[i].name,
               newStudents[i].department,
               &newStudents[i].year,
               newStudents[i].email,
               &newStudents[i].active) != 6 ||
        newStudents[i].year < 1 ||
        newStudents[i].year > 4 ||
        (newStudents[i].active != 0 && newStudents[i].active != 1))
    {
        free(newStudents);
        fclose(file);
        printf("Invalid student record.\n");
        return 0;
    }
}

if (fscanf(file, "COURSE_COUNT %d\n", &count) != 1 ||
    count < 0 || count > 100000)
{
    free(newStudents);
    fclose(file);
    return 0;
}

Course *newCourses = NULL;

if (count > 0)
{
    newCourses = malloc(count * sizeof(Course));

    if (newCourses == NULL)
    {
        free(newStudents);
        fclose(file);
        return 0;
    }
}

for (i = 0; i < count; i++)
{
    if (fscanf(file, "%19[^|]|%99[^|]|%d|%d\n",
               newCourses[i].code,
               newCourses[i].name,
               &newCourses[i].credits,
               &newCourses[i].capacity) != 4 ||
        newCourses[i].credits <= 0 ||
        newCourses[i].capacity <= 0)
    {
        free(newStudents);
        free(newCourses);
        fclose(file);
        printf("Invalid course record.\n");
        return 0;
    }
}

if (fscanf(file, "ENROLLMENT_COUNT %d\n", &count) != 1 ||
    count < 0 || count > 100000)
{
    free(newStudents);
    free(newCourses);
    fclose(file);
return 0;
}

Enrollment *newEnrollments = NULL;

if (count > 0)
{
    newEnrollments = malloc(count * sizeof(Enrollment));

    if (newEnrollments == NULL)
    {
        free(newStudents);
        free(newCourses);
        fclose(file);
        return 0;
    }
}

for (i = 0; i < count; i++)
{
    if (fscanf(file,
               "%19[^|]|%19[^|]|%29[^|]|%d|%f|%f|%f|%d|%d|%d\n",
               newEnrollments[i].studentId,
               newEnrollments[i].courseCode,
               newEnrollments[i].semester,
               &newEnrollments[i].status,
               &newEnrollments[i].assignmentMark,
               &newEnrollments[i].midtermMark,
               &newEnrollments[i].finalMark,
               &newEnrollments[i].assignmentSubmitted,
               &newEnrollments[i].midtermSubmitted,
               &newEnrollments[i].finalSubmitted) != 10 ||
        (newEnrollments[i].status != 0 && newEnrollments[i].status != 1) ||
        newEnrollments[i].assignmentMark < 0 ||
        newEnrollments[i].assignmentMark > 100 ||
        newEnrollments[i].midtermMark < 0 ||
        newEnrollments[i].midtermMark > 100 ||
        newEnrollments[i].finalMark < 0 ||
        newEnrollments[i].finalMark > 100)
    {
        free(newStudents);
        free(newCourses);
        free(newEnrollments);
        fclose(file);
        printf("Invalid enrollment record.\n");
        return 0;
    }
}

fclose(file);

free(students);
free(courses);
free(enrollments);

students = newStudents;
studentCount = 0;
studentCapacity = 0;

courses = newCourses;
courseCount = 0;
courseCapacity = 0;

enrollments = newEnrollments;
enrollmentCount = 0;
enrollmentCapacity = 0;

if (newStudents != NULL)
{
    studentCount = 0;
    while (studentCount < 100000 &&
           studentCount < 100000)
        break;
}

markDatabaseAsSaved();
printf("Database loaded successfully.\n");
return 1;}

int importStudentsFromCSV(const char *filename)
{
FILE *file = fopen(filename, "r");
char line[512];
int accepted = 0;
int rejected = 0;

if (file == NULL)
    return 0;

fgets(line, sizeof(line), file);

while (fgets(line, sizeof(line), file) != NULL)
{
    Student student;

    if (sscanf(line, "%19[^,],%99[^,],%99[^,],%d,%99[^,]",
               student.id,
               student.name,
               student.department,
               &student.year,
               student.email) != 5 ||
        student.year < 1 || student.year > 4)
    {
        rejected++;
        continue;
    }

    student.active = 1;

    if (studentCount == studentCapacity)
    {
        int newCapacity = studentCapacity == 0 ? 10 : studentCapacity * 2;
        Student *temp = realloc(students, newCapacity * sizeof(Student));

        if (temp == NULL)
        {
            rejected++;
            continue;
        }

        students = temp;
        studentCapacity = newCapacity;
    }

    students[studentCount++] = student;
    accepted++;
}

fclose(file);

unsavedChanges = 1;

printf("Accepted: %d\n", accepted);
printf("Rejected: %d\n", rejected);

return accepted;}

int exportStudentsToCSV(const char *filename)
{
FILE *file = fopen(filename, "w");
int i;

if (file == NULL)
    return 0;

fprintf(file, "ID,Name,Department,Year,Email,Status\n");

for (i = 0; i < studentCount; i++)
{
    fprintf(file, "\"%s\",\"%s\",\"%s\",%d,\"%s\",%s\n",
            students[i].id,
            students[i].name,
            students[i].department,
            students[i].year,
            students[i].email,
            students[i].active ? "Active" : "Inactive");
}

if (fclose(file) != 0)
    return 0;

return 1;}
