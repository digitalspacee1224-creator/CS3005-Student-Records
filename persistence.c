#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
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

static int findStudentInArray(Student *array, int count, const char *id)
{
    int i;

    for (i = 0; i < count; i++)
    {
        if (strcmp(array[i].id, id) == 0)
            return i;
    }

    return -1;
}

static int findCourseInArray(Course *array, int count, const char *code)
{
    int i;

    for (i = 0; i < count; i++)
    {
        if (strcmp(array[i].code, code) == 0)
            return i;
    }

    return -1;
}

int saveDatabase(const char *filename)
{
    FILE *file;
    FILE *existing;
    char temporaryFile[256];
    char backupFile[256];
    int i;

    if (snprintf(temporaryFile, sizeof(temporaryFile),
                 "%s.tmp", filename) >= (int)sizeof(temporaryFile))
        return 0;

    if (snprintf(backupFile, sizeof(backupFile),
                 "%s.bak", filename) >= (int)sizeof(backupFile))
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

   int writeError = ferror(file);
   int closeError = fclose(file);

   if (writeError || closeError != 0)
{
    remove(temporaryFile);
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
            return 0;
        }
    }

    if (rename(temporaryFile, filename) != 0)
    {
        rename(backupFile, filename);
        remove(temporaryFile);
        return 0;
    }

    markDatabaseAsSaved();
    printf("Database saved successfully.\n");
    return 1;
}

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
    int count;
    int activeCount;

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
        newStudents = malloc(newStudentCount * sizeof(Student));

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
            newStudents[i].id[0] == '\0' ||
            newStudents[i].name[0] == '\0' ||
            newStudents[i].department[0] == '\0' ||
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
        newCourses = malloc(newCourseCount * sizeof(Course));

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
            newCourses[i].code[0] == '\0' ||
            newCourses[i].name[0] == '\0' ||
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
        newEnrollments = malloc(newEnrollmentCount * sizeof(Enrollment));

        if (newEnrollments == NULL)
            goto memoryError;
    }

    for (i = 0; i < newEnrollmentCount; i++)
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
            (newEnrollments[i].status != 0 &&
             newEnrollments[i].status != 1) ||
            !isfinite(newEnrollments[i].assignmentMark) ||
            !isfinite(newEnrollments[i].midtermMark) ||
            !isfinite(newEnrollments[i].finalMark) ||
            newEnrollments[i].assignmentMark < 0 ||
            newEnrollments[i].assignmentMark > 100 ||
            newEnrollments[i].midtermMark < 0 ||
            newEnrollments[i].midtermMark > 100 ||
            newEnrollments[i].finalMark < 0 ||
            newEnrollments[i].finalMark > 100 ||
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

    if (fclose(file) != 0)
        goto invalidAfterClose;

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

invalidData:
    fclose(file);
    free(newStudents);
    free(newCourses);
    free(newEnrollments);
    printf("Invalid database data. Existing records were preserved.\n");
    return 0;

memoryError:
    fclose(file);
    free(newStudents);
    free(newCourses);
    free(newEnrollments);
    printf("Memory allocation failed.\n");
    return 0;

invalidAfterClose:
    free(newStudents);
    free(newCourses);
    free(newEnrollments);
    printf("Error closing database file.\n");
    return 0;
}

int importStudentsFromCSV(const char *filename)
{
    FILE *file = fopen(filename, "r");
    char line[512];
    int accepted = 0;
    int rejected = 0;

    if (file == NULL)
        return 0;

    if (fgets(line, sizeof(line), file) == NULL)
    {
        fclose(file);
        return 0;
    }

    while (fgets(line, sizeof(line), file) != NULL)
    {
        Student student;

        if (sscanf(line, "%19[^,],%99[^,],%99[^,],%d,%99[^,\r\n]",
                   student.id,
                   student.name,
                   student.department,
                   &student.year,
                   student.email) != 5 ||
            student.year < 1 || student.year > 4 ||
            student.id[0] == '\0' ||
            findStudentInArray(students, studentCount, student.id) != -1)
        {
            rejected++;
            continue;
        }

        student.active = 1;

        if (studentCount == studentCapacity)
        {
            int newCapacity = studentCapacity == 0 ?
                              10 : studentCapacity * 2;

            Student *temp = realloc(
                students,
                newCapacity * sizeof(Student)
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

    fclose(file);

    if (accepted > 0)
        unsavedChanges = 1;

    printf("Accepted: %d\n", accepted);
    printf("Rejected: %d\n", rejected);

    return accepted;
}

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

    return 1;
}
