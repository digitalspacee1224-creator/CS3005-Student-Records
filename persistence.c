#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <errno.h>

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

void markDatabaseAsChanged(void)
{
unsavedChanges = 1;
}

static int findStudentInArray(Student *array, int count, const char *id)
{
int i;

for (i = 0; i < count; i++)
{
    if (strcmp(array[i].id, id) == 0)
        return i;
}

return -1;}

static int findCourseInArray(Course *array, int count, const char *code)
{
int i;

for (i = 0; i < count; i++)
{
    if (strcmp(array[i].code, code) == 0)
        return i;
}

return -1;}

static int validMark(float mark)
{
return isfinite(mark) && mark >= 0.0f && mark <= 100.0f;
}

static int validText(const char *text)
{
return text != NULL &&
text[0] != '\0' &&
strchr(text, '|') == NULL;
}

static int validWeights(float assignment, float midterm, float finalWeight)
{
float total;

if (!isfinite(assignment) ||
    !isfinite(midterm) ||
    !isfinite(finalWeight))
    return 0;

if (assignment < 0.0f || assignment > 100.0f ||
    midterm < 0.0f  midterm > 100.0f 
    finalWeight < 0.0f || finalWeight > 100.0f)
    return 0;

total = assignment + midterm + finalWeight;

if (total == 0.0f)
    return 1;

return fabsf(total - 100.0f) < 0.01f;}

int saveDatabase(const char *filename)
{
FILE *file;
FILE *existing;
char temporaryFile[512];
char backupFile[512];
int i;
int writeError;
int closeError;
int hadExistingFile = 0;

if (filename == NULL || filename[0] == '\0')
    return 0;

if (snprintf(temporaryFile, sizeof(temporaryFile),
             "%s.tmp", filename) >= (int)sizeof(temporaryFile))
    return 0;

if (snprintf(backupFile, sizeof(backupFile),
             "%s.bak", filename) >= (int)sizeof(backupFile))
    return 0;

file = fopen(temporaryFile, "w");

if (file == NULL)
{
    printf("Could not create temporary database file.\n");
    return 0;
}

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
    fprintf(file,
            "%s|%s|%s|%d|%.2f|%.2f|%.2f|%d|%d|%d|%.2f|%.2f|%.2f\n",
            enrollments[i].studentId,
            enrollments[i].courseCode,
            enrollments[i].semester,
            enrollments[i].status,
            enrollments[i].assignmentMark,
            enrollments[i].midtermMark,
            enrollments[i].finalMark,
            enrollments[i].assignmentSubmitted,
            enrollments[i].midtermSubmitted,
            enrollments[i].finalSubmitted,
            enrollments[i].assignmentWeight,
            enrollments[i].midtermWeight,
            enrollments[i].finalWeight);
}

writeError = ferror(file);
closeError = fclose(file);

if (writeError || closeError != 0)
{
    remove(temporaryFile);
    printf("Error writing database file.\n");
    return 0;
}

existing = fopen(filename, "r");

if (existing != NULL)
{
    fclose(existing);
    remove(backupFile);

    if (rename(filename, backupFile) != 0)
    {
        remove(temporaryFile);
        printf("Could not create database backup.\n");
        return 0;
    }

    hadExistingFile = 1;
}

if (rename(temporaryFile, filename) != 0)
{
    if (hadExistingFile)
        rename(backupFile, filename);

    remove(temporaryFile);
    printf("Could not replace database file.\n");
    return 0;
}

markDatabaseAsSaved();
printf("Database saved successfully.\n");
return 1;}

int loadDatabase(const char *filename)
{
FILE *file;
Student *newStudents = NULL;
Course *newCourses = NULL;
Enrollment *newEnrollments = NULL;

int newStudentCount = 0;
int newCourseCount = 0;
int newEnrollmentCount = 0;

int i;
int j;
int activeCount;
int extraChar;

if (filename == NULL || filename[0] == '\0')
    return 0;

file = fopen(filename, "r");

if (file == NULL)
{
    printf("Database file not found. Starting with an empty database.\n");
    return 1;
}

if (fscanf(file, "STUDENT_COUNT %d\n", &newStudentCount) != 1 ||
    newStudentCount < 0 || newStudentCount > 100000)
    goto invalidData;

if (newStudentCount > 0)
{
    newStudents = malloc((size_t)newStudentCount * sizeof(Student));

    if (newStudents == NULL)
        goto memoryError;
}

for (i = 0; i < newStudentCount; i++)
{
    if (fscanf(file, "%19[^|]|%99[^|]|%99[^|]|%d|%99[^|]|%d\n",
               newStudents[i].id,
               newStudents[i].name,
               newStudents[i].department,
               &newStudents[i].year,
               newStudents[i].email,
               &newStudents[i].active) != 6 ||
        !validText(newStudents[i].id) ||
        !validText(newStudents[i].name) ||
        !validText(newStudents[i].department) ||
        !validText(newStudents[i].email) ||
        newStudents[i].year < 1 ||
        newStudents[i].year > 4 ||
        (newStudents[i].active != 0 &&
         newStudents[i].active != 1))
        goto invalidData;

    for (j = 0; j < i; j++)
    {
        if (strcmp(newStudents[i].id, newStudents[j].id) == 0)
            goto invalidData;
    }
}

if (fscanf(file, "COURSE_COUNT %d\n", &newCourseCount) != 1 ||
    newCourseCount < 0 || newCourseCount > 100000)
    goto invalidData;

if (newCourseCount > 0)
{
    newCourses = malloc((size_t)newCourseCount * sizeof(Course));

    if (newCourses == NULL)
        goto memoryError;
}

for (i = 0; i < newCourseCount; i++)
{
    if (fscanf(file, "%19[^|]|%99[^|]|%d|%d\n",
               newCourses[i].code,
               newCourses[i].name,
               &newCourses[i].credits,
               &newCourses[i].capacity) != 4 ||
        !validText(newCourses[i].code) ||
        !validText(newCourses[i].name) ||
        newCourses[i].credits <= 0 ||
        newCourses[i].capacity <= 0)
        goto invalidData;

    for (j = 0; j < i; j++)
    {
        if (strcmp(newCourses[i].code, newCourses[j].code) == 0)
            goto invalidData;
    }
}

if (fscanf(file, "ENROLLMENT_COUNT %d\n",
           &newEnrollmentCount) != 1 ||
    newEnrollmentCount < 0 || newEnrollmentCount > 100000)
    goto invalidData;

if (newEnrollmentCount > 0)
{
    newEnrollments = malloc(
        (size_t)newEnrollmentCount * sizeof(Enrollment)
    );

    if (newEnrollments == NULL)
        goto memoryError;
}

for (i = 0; i < newEnrollmentCount; i++)
{
    if (fscanf(file,
               "%19[^|]|%19[^|]|%29[^|]|%d|%f|%f|%f|%d|%d|%d|%f|%f|%f\n",
               newEnrollments[i].studentId,
               newEnrollments[i].courseCode,
               newEnrollments[i].semester,
               &newEnrollments[i].status,
               &newEnrollments[i].assignmentMark,
               &newEnrollments[i].midtermMark,
               &newEnrollments[i].finalMark,
               &newEnrollments[i].assignmentSubmitted,
               &newEnrollments[i].midtermSubmitted,
               &newEnrollments[i].finalSubmitted,
               &newEnrollments[i].assignmentWeight,
               &newEnrollments[i].midtermWeight,
               &newEnrollments[i].finalWeight) != 13 ||
        !validText(newEnrollments[i].studentId) ||
        !validText(newEnrollments[i].courseCode) ||
        !validText(newEnrollments[i].semester) ||
        (newEnrollments[i].status != 0 &&
         newEnrollments[i].status != 1) ||
        !validMark(newEnrollments[i].assignmentMark) ||
        !validMark(newEnrollments[i].midtermMark) ||
        !validMark(newEnrollments[i].finalMark) ||
        !validWeights(
            newEnrollments[i].assignmentWeight,
            newEnrollments[i].midtermWeight,
        newEnrollments[i].finalWeight) ||
        (newEnrollments[i].assignmentSubmitted != 0 &&
         newEnrollments[i].assignmentSubmitted != 1) ||
        (newEnrollments[i].midtermSubmitted != 0 &&
         newEnrollments[i].midtermSubmitted != 1) ||
        (newEnrollments[i].finalSubmitted != 0 &&
         newEnrollments[i].finalSubmitted != 1))
        goto invalidData;

    if (findStudentInArray(newStudents, newStudentCount,
                           newEnrollments[i].studentId) == -1 ||
        findCourseInArray(newCourses, newCourseCount,
                          newEnrollments[i].courseCode) == -1)
        goto invalidData;

    for (j = 0; j < i; j++)
    {
        if (strcmp(newEnrollments[i].studentId,
                   newEnrollments[j].studentId) == 0 &&
            strcmp(newEnrollments[i].courseCode,
                   newEnrollments[j].courseCode) == 0 &&
            strcmp(newEnrollments[i].semester,
                   newEnrollments[j].semester) == 0)
            goto invalidData;
    }

    if (newEnrollments[i].status == 1)
    {
        int courseIndex = findCourseInArray(
            newCourses,
            newCourseCount,
            newEnrollments[i].courseCode
        );

        activeCount = 0;

        for (j = 0; j <= i; j++)
        {
            if (newEnrollments[j].status == 1 &&
                strcmp(newEnrollments[j].courseCode,
                       newEnrollments[i].courseCode) == 0 &&
                strcmp(newEnrollments[j].semester,
                       newEnrollments[i].semester) == 0)
                activeCount++;
        }

        if (activeCount > newCourses[courseIndex].capacity)
            goto invalidData;
    }
}

extraChar = fgetc(file);

if (extraChar != EOF)
    goto invalidData;

if (ferror(file))
    goto invalidData;

if (fclose(file) != 0)
{
    free(newStudents);
    free(newCourses);
    free(newEnrollments);
    printf("Error closing database file.\n");
    return 0;
}

free(students);
free(courses);
free(enrollments);

students = newStudents;
studentCount = newStudentCount;
studentCapacity = newStudentCount;

courses = newCourses;
courseCount = newCourseCount;
courseCapacity = newCourseCount;

enrollments = newEnrollments;
enrollmentCount = newEnrollmentCount;
enrollmentCapacity = newEnrollmentCount;

markDatabaseAsSaved();
printf("Database loaded successfully.\n");

return 1;
return 0;

file = fopen(filename, "r");

if (file == NULL)
{
    printf("Could not open CSV file.\n");
    return 0;
}

if (fgets(line, sizeof(line), file) == NULL)
{
    fclose(file);
    return 0;
}

while (fgets(line, sizeof(line), file) != NULL)
{
    char fields[5][100] = {{0}};
    char *endPointer;
    long yearValue;
    Student student;

    if (!strchr(line, '\n') && !feof(file))
    {
        int ch;

        while ((ch = fgetc(file)) != '\n' && ch != EOF)
        {
        }

        rejected++;
        continue;
    }

    if (!parseCSVLine(line, fields))
    {
        rejected++;
        continue;
    }

    errno = 0;
    yearValue = strtol(fields[3], &endPointer, 10);

    if (errno != 0 ||
        endPointer == fields[3] ||
        *endPointer != '\0' ||
        yearValue < 1 ||
        yearValue > 4 ||
        !validText(fields[0]) ||
        !validText(fields[1]) ||
        !validText(fields[2]) ||
        !validText(fields[4]) ||
        strlen(fields[0]) >= sizeof(student.id) ||
        strlen(fields[1]) >= sizeof(student.name) ||
        strlen(fields[2]) >= sizeof(student.department) ||
        strlen(fields[4]) >= sizeof(student.email) ||
        findStudentInArray(students, studentCount, fields[0]) != -1)
    {
        rejected++;
        continue;
    }

    strcpy(student.id, fields[0]);
    strcpy(student.name, fields[1]);
    strcpy(student.department, fields[2]);
    student.year = (int)yearValue;
    strcpy(student.email, fields[4]);
    student.active = 1;

    if (studentCount == studentCapacity)
    {
        int newCapacity = studentCapacity == 0 ?
                          10 : studentCapacity * 2;
        Student *temp;

        temp = realloc(
            students,
            (size_t)newCapacity * sizeof(Student)
        );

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

if (ferror(file))
{
    fclose(file);
    printf("Error reading CSV file.\n");
    return accepted;
}

fclose(file);

if (accepted > 0)
    markDatabaseAsChanged();

printf("Accepted: %d\n", accepted);
printf("Rejected: %d\n", rejected);

return accepted;
