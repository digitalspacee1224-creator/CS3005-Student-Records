#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>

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

static int validText(const char *text)
{
    int i;

    if (text == NULL || text[0] == '\0' ||
        strchr(text, '|') != NULL)
        return 0;

    for (i = 0; text[i] != '\0'; i++)
    {
        if (!isspace((unsigned char)text[i]))
            return 1;
    }

    return 0;
}

static int validMark(float mark)
{
    return isfinite(mark) && mark >= 0.0f && mark <= 100.0f;
}

static int validWeights(float assignment, float midterm,
                        float finalWeight)
{
    float total;

    if (!isfinite(assignment) ||
        !isfinite(midterm) ||
        !isfinite(finalWeight))
        return 0;

    if (assignment < 0.0f || assignment > 100.0f ||
        midterm < 0.0f || midterm > 100.0f ||
        finalWeight < 0.0f || finalWeight > 100.0f)
        return 0;

    total = assignment + midterm + finalWeight;

    return total == 0.0f || fabsf(total - 100.0f) < 0.01f;
}

static int findStudentInArray(Student *array, int count,
                              const char *id)
{
    int i;

    for (i = 0; i < count; i++)
    {
        if (strcmp(array[i].id, id) == 0)
            return i;
    }

    return -1;
}

static int findCourseInArray(Course *array, int count,
                             const char *code)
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
    char temporaryFile[512];
    char backupFile[512];
    int i;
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

    if (ferror(file) || fclose(file) != 0)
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
    int i, j, activeCount;
    int extraChar;

    if (filename == NULL || filename[0] == '\0')
        return 0;

    file = fopen(filename, "r");

    if (file == NULL)
        return 0;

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
            (size_t)newEnrollmentCount * sizeof(Enrollment));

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
            !validWeights(newEnrollments[i].assignmentWeight,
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
                newCourses, newCourseCount,
                newEnrollments[i].courseCode);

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

    if (extraChar != EOF || ferror(file))
        goto invalidData;

    if (fclose(file) != 0)
    {
        free(newStudents);
        free(newCourses);
        free(newEnrollments);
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

    return 1;

invalidData:
    printf("Invalid database file. Data was not loaded.\n");
    fclose(file);
    free(newStudents);
    free(newCourses);
    free(newEnrollments);
    return 0;

memoryError:
    printf("Memory allocation error while loading database.\n");
    fclose(file);
    free(newStudents);
    free(newCourses);
    free(newEnrollments);
    return 0;
}

static int parseCSVLine(char *line, char fields[5][100])
{
    int field = 0;
    int position = 0;
    int quoted = 0;
    int afterQuote = 0;
    int i = 0;

    while (line[i] != '\0' && line[i] != '\n' && line[i] != '\r')
    {
        char ch = line[i];

        if (quoted)
        {
            if (ch == '"')
            {
                if (line[i + 1] == '"')
                {
                    if (position >= 99)
                        return 0;

                    fields[field][position++] = '"';
                    i++;
                }
                else
                {
                    quoted = 0;
                    afterQuote = 1;
                }
            }
            else
            {
                if (position >= 99)
                    return 0;

                fields[field][position++] = ch;
            }
        }
        else if (ch == ',' )
        {
            if (field >= 4)
                return 0;

            fields[field][position] = '\0';
            field++;
            position = 0;
            afterQuote = 0;
        }
        else if (ch == '"' && position == 0 && !afterQuote)
        {
            quoted = 1;
        }
        else
        {
            if (afterQuote || position >= 99)
                return 0;

            fields[field][position++] = ch;
        }

        i++;
    }

    if (quoted || field != 4)
        return 0;

    fields[field][position] = '\0';

    return 1;
}

static int writeCSVField(FILE *file, const char *value)
{
    int i;
    int needsQuotes = 0;

    for (i = 0; value[i] != '\0'; i++)
    {
        if (value[i] == ',' || value[i] == '"' ||
            value[i] == '\n' || value[i] == '\r')
        {
            needsQuotes = 1;
            break;
        }
    }

    if (needsQuotes && fputc('"', file) == EOF)
        return 0;

    for (i = 0; value[i] != '\0'; i++)
    {
        if (value[i] == '"' && fputc('"', file) == EOF)
            return 0;

        if (fputc(value[i], file) == EOF)
            return 0;
    }

    if (needsQuotes && fputc('"', file) == EOF)
        return 0;

    return 1;
}

int importStudentsFromCSV(const char *filename)
{
    FILE *file;
    char line[1024];
    int accepted = 0;
    int rejected = 0;

    if (filename == NULL || filename[0] == '\0')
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

        if (strchr(line, '\n') == NULL && !feof(file))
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

        if (errno != 0 || endPointer == fields[3] ||
            *endPointer != '\0' ||
            yearValue < 1 || yearValue > 4 ||
            !validText(fields[0]) ||
            !validText(fields[1]) ||
            !validText(fields[2]) ||
            !validText(fields[4]) ||
            findStudentInArray(students, studentCount, fields[0]) != -1)
        {
            rejected++;
            continue;
        }

        strcpy(student.id, fields[0]);
        strcpy(student.name, fields[1]);
        strcpy(student.department, fields[2]);
        strcpy(student.email, fields[4]);

        student.year = (int)yearValue;
        student.active = 1;

        if (studentCount == studentCapacity)
        {
            int newCapacity;
            Student *temp;

            if (studentCapacity > INT_MAX / 2)
            {
                rejected++;
                continue;
            }

            newCapacity = studentCapacity == 0 ?
                          10 : studentCapacity * 2;

            temp = realloc(students,
                           (size_t)newCapacity * sizeof(Student));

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
}

int exportStudentsToCSV(const char *filename)
{
    FILE *file;
    int i;

    if (filename == NULL || filename[0] == '\0')
        return 0;

    file = fopen(filename, "w");

    if (file == NULL)
    {
        printf("Could not create CSV file.\n");
        return 0;
    }

    fprintf(file, "StudentID,Name,Department,Year,Email\n");

    for (i = 0; i < studentCount; i++)
    {
        if (!writeCSVField(file, students[i].id) ||
            fputc(',', file) == EOF ||
            !writeCSVField(file, students[i].name) ||
            fputc(',', file) == EOF ||
            !writeCSVField(file, students[i].department) ||
            fprintf(file, ",%d,", students[i].year) < 0 ||
            !writeCSVField(file, students[i].email) ||
            fputc('\n', file) == EOF)
        {
            fclose(file);
            printf("Error writing CSV file.\n");
            return 0;
        }
    }

    if (ferror(file) || fclose(file) != 0)
    {
        printf("Error closing CSV file.\n");
        return 0;
    }

    printf("Students exported successfully.\n");
    return 1;
}
