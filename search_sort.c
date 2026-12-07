#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "search_sort.h"
#include "student.h"
#include "transcript.h"

int linearSearchStudentById(const char *id)
{
int i;

if (id == NULL)
    return -1;

for (i = 0; i < studentCount; i++)
{
    if (strcmp(students[i].id, id) == 0)
        return i;
}

return -1;}

int *buildStudentIdIndex(void)
{
int *index;
int i;
int j;
int key;

if (studentCount <= 0)
    return NULL;

index = malloc((size_t)studentCount * sizeof(*index));

if (index == NULL)
    return NULL;

for (i = 0; i < studentCount; i++)
    index[i] = i;

for (i = 1; i < studentCount; i++)
{
    key = index[i];
    j = i - 1;

    while (j >= 0 &&
           strcmp(students[index[j]].id,
                  students[key].id) > 0)
    {
        index[j + 1] = index[j];
        j--;
    }

    index[j + 1] = key;
}

return index;}

int binarySearchStudentById(const char *id, int *sortedIndex)
{
int left = 0;
int right = studentCount - 1;
int middle;
int comparison;

if (id == NULL || sortedIndex == NULL)
    return -1;

while (left <= right)
{
    middle = left + (right - left) / 2;

    comparison = strcmp(
        students[sortedIndex[middle]].id, id);

    if (comparison == 0)
        return sortedIndex[middle];

    if (comparison < 0)
        left = middle + 1;
    else
        right = middle - 1;
}

return -1;}

void searchStudentsByName(const char *name)
{
int i;
int found = 0;

if (name == NULL || name[0] == '\0')
{
    printf("Invalid student name.\n");
    return;
}

for (i = 0; i < studentCount; i++)
{
    if (strstr(students[i].name, name) != NULL)
    {
        printf("%s - %s - %s\n",
               students[i].id,
               students[i].name,
               students[i].department);
        found = 1;
    }
}

if (!found)
    printf("No matching students found.\n");}

void filterStudentsByDepartment(const char *department)
{
int i;
int found = 0;

if (department == NULL || department[0] == '\0')
{
    printf("Invalid department.\n");
    return;
}

for (i = 0; i < studentCount; i++)
{
    if (strcmp(students[i].department, department) == 0)
    {
        printf("%s - %s\n",
               students[i].id,
               students[i].name);
        found = 1;
    }
}

if (!found)
    printf("No students found in this department.\n");}

void filterStudentsByYear(int year)
{
int i;
int found = 0;

if (year < 1 || year > 10)
{
    printf("Invalid academic year.\n");
    return;
}

for (i = 0; i < studentCount; i++)
{
    if (students[i].year == year)
    {
        printf("%s - %s\n",
               students[i].id,
               students[i].name);
        found = 1;
    }
}

if (!found)
    printf("No students found for this year.\n");}

void filterStudentsByStatus(int status)
{
int i;
int found = 0;

if (status != 0 && status != 1)
{
    printf("Invalid status.\n");
    return;
}

for (i = 0; i < studentCount; i++)
{
    if (students[i].active == status)
    {
        printf("%s - %s - %s\n",
               students[i].id,
               students[i].name,
               status ? "Active" : "Inactive");
        found = 1;
    }
}

if (!found)
    printf("No students found with this status.\n");}

void insertionSortStudentsById(void)
{
int i;
int j;
Student key;

for (i = 1; i < studentCount; i++)
{
    key = students[i];
    j = i - 1;

    while (j >= 0 &&
           strcmp(students[j].id, key.id) > 0)
    {
        students[j + 1] = students[j];
        j--;
    }

    students[j + 1] = key;
}}

static void merge(Student array[], Student temp[],
int left, int middle, int right)
{
int i = left;
int j = middle + 1;
int k = left;

while (i <= middle && j <= right)
{
    if (strcmp(array[i].name, array[j].name) <= 0)
        temp[k++] = array[i++];
    else
        temp[k++] = array[j++];
}

while (i <= middle)
    temp[k++] = array[i++];

while (j <= right)
    temp[k++] = array[j++];

for (i = left; i <= right; i++)
    array[i] = temp[i];}

static void mergeSort(Student array[], Student temp[],
int left, int right)
{
int middle;

if (left >= right)
    return;
middle = left + (right - left) / 2;

mergeSort(array, temp, left, middle);
mergeSort(array, temp, middle + 1, right);

merge(array, temp, left, middle, right);}

void mergeSortStudentsByName(void)
{
Student *temp;

if (studentCount < 2)
    return;

temp = malloc((size_t)studentCount * sizeof(*temp));

if (temp == NULL)
{
    printf("Memory allocation failed. Sorting cancelled.\n");
    return;
}

mergeSort(students, temp, 0, studentCount - 1);

free(temp);}

void sortStudentsByGPA(void)
{
int i;
int j;
Student key;
float keyGPA;
float currentGPA;

for (i = 1; i < studentCount; i++)
{
    key = students[i];
    keyGPA = calculateCumulativeGPA(key.id);
    j = i - 1;

    while (j >= 0)
    {
        currentGPA =
            calculateCumulativeGPA(students[j].id);

        if (keyGPA < 0.0f)
            break;

        if (currentGPA >= 0.0f &&
            currentGPA >= keyGPA)
            break;

        students[j + 1] = students[j];
        j--;
    }

    students[j + 1] = key;
}}
    
