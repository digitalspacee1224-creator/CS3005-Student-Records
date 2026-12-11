#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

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

    return -1;
}

int *buildStudentIdIndex(void)
{
    int *index;
    int i, j, key;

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

    return index;
}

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

    return -1;
}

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
        printf("No matching students found.\n");
}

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
        printf("No students found in this department.\n");
}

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
        printf("No students found for this year.\n");
}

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
        printf("No students found with this status.\n");
}

void insertionSortStudentsById(void)
{
    int i, j;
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
    }
}

static void merge(
    Student array[],
    Student temp[],
    int left,
    int middle,
    int right)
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
        array[i] = temp[i];
}

static void mergeSort(
    Student array[],
    Student temp[],
    int left,
    int right)
{
    int middle;

    if (left >= right)
        return;

    middle = left + (right - left) / 2;

    mergeSort(array, temp, left, middle);
    mergeSort(array, temp, middle + 1, right);

    merge(array, temp, left, middle, right);
}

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

    free(temp);
}

void sortStudentsByGPA(void)
{
    int i, j;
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
    }
}

static int experimentCompareIds(
    const Student *a,
    const Student *b,
    long long *comparisons)
{
    (*comparisons)++;
    return strcmp(a->id, b->id);
}

static void experimentInsertionSort(
    Student array[],
    int n,
    long long *comparisons)
{
    int i, j;
    Student key;

    for (i = 1; i < n; i++)
    {
        key = array[i];
        j = i - 1;

        while (j >= 0)
        {
            if (experimentCompareIds(
                    &array[j], &key, comparisons) <= 0)
                break;

            array[j + 1] = array[j];
            j--;
        }

        array[j + 1] = key;
    }
}

static void experimentMerge(
    Student array[],
    Student temp[],
    int left,
    int middle,
    int right,
    long long *comparisons)
{
    int i = left;
    int j = middle + 1;
    int k = left;

    while (i <= middle && j <= right)
    {
        if (experimentCompareIds(
                &array[i], &array[j], comparisons) <= 0)
            temp[k++] = array[i++];
        else
            temp[k++] = array[j++];
    }

    while (i <= middle)
        temp[k++] = array[i++];

    while (j <= right)
        temp[k++] = array[j++];

    for (i = left; i <= right; i++)
        array[i] = temp[i];
}

static void experimentMergeSort(
    Student array[],
    Student temp[],
    int left,
    int right,
    long long *comparisons)
{
    int middle;

    if (left >= right)
        return;

    middle = left + (right - left) / 2;

    experimentMergeSort(
        array, temp, left, middle, comparisons);

    experimentMergeSort(
        array, temp, middle + 1, right, comparisons);

    experimentMerge(
        array, temp, left, middle, right, comparisons);
}

static int experimentLinearSearch(
    Student array[],
    int n,
    const char *id,
    long long *comparisons)
{
    int i;

    for (i = 0; i < n; i++)
    {
        (*comparisons)++;

        if (strcmp(array[i].id, id) == 0)
            return i;
    }

    return -1;
}

static int *experimentBuildIndex(
    Student array[],
    int n,
    long long *comparisons)
{
    int *index;
    int i, j, key;

    index = malloc((size_t)n * sizeof(*index));

    if (index == NULL)
        return NULL;

    for (i = 0; i < n; i++)
        index[i] = i;

    for (i = 1; i < n; i++)
    {
        key = index[i];
        j = i - 1;

        while (j >= 0)
        {
            (*comparisons)++;

            if (strcmp(array[index[j]].id,
                       array[key].id) <= 0)
                break;

            index[j + 1] = index[j];
            j--;
        }

        index[j + 1] = key;
    }

    return index;
}

static int experimentBinarySearch(
    Student array[],
    int index[],
    int n,
    const char *id,
    long long *comparisons)
{
    int left = 0;
    int right = n - 1;
    int middle;
    int result;

    while (left <= right)
    {
        middle = left + (right - left) / 2;

        (*comparisons)++;
        result = strcmp(array[index[middle]].id, id);

        if (result == 0)
            return index[middle];

        if (result < 0)
            left = middle + 1;
        else
            right = middle - 1;
    }

    return -1;
}

static Student *createExperimentData(int n)
{
    Student *data;
    int i;

    data = malloc((size_t)n * sizeof(Student));

    if (data == NULL)
        return NULL;

    for (i = 0; i < n; i++)
    {
        snprintf(data[i].id, sizeof(data[i].id),
                 "STU%06d", n - i);

        snprintf(data[i].name, sizeof(data[i].name),
                 "Test Student %d", i + 1);

        strcpy(data[i].department, "Computer Engineering");

        data[i].year = (i % 4) + 1;

        snprintf(data[i].email, sizeof(data[i].email),
                 "student%d@example.com", i + 1);

        data[i].active = 1;
    }

    return data;
}

static void runExperimentForSize(int n)
{
    Student *data;
    Student *linearCopy;
    Student *insertionCopy;
    Student *mergeCopy;
    Student *temp;
    int *sortedIndex;

    long long linearComparisons = 0;
    long long binaryComparisons = 0;
    long long insertionComparisons = 0;
    long long mergeComparisons = 0;
    long long preparationComparisons = 0;

    clock_t start, end;

    double linearTime;
    double binaryTime;
    double insertionTime;
    double mergeTime;
    double preparationTime;

    int i, repeat;
    int queries = 100;
    int repetitions = 10;
    char query[20];

    data = createExperimentData(n);

    if (data == NULL)
    {
        printf("Memory allocation failed for %d students.\n", n);
        return;
    }

    linearCopy = malloc((size_t)n * sizeof(Student));
    insertionCopy = malloc((size_t)n * sizeof(Student));
    mergeCopy = malloc((size_t)n * sizeof(Student));
    temp = malloc((size_t)n * sizeof(Student));

    if (linearCopy == NULL || insertionCopy == NULL ||
        mergeCopy == NULL || temp == NULL)
    {
        printf("Memory allocation failed for experiment.\n");

        free(data);
        free(linearCopy);
        free(insertionCopy);
        free(mergeCopy);
        free(temp);
        return;
    }

    memcpy(linearCopy, data, (size_t)n * sizeof(Student));
    memcpy(insertionCopy, data, (size_t)n * sizeof(Student));
    memcpy(mergeCopy, data, (size_t)n * sizeof(Student));

    printf("\n------------------------------------------\n");
    printf("Dataset size: %d students\n", n);
    printf("Search queries: %d queries x %d repetitions\n",
           queries, repetitions);
    printf("Half of the queries are successful.\n");

    start = clock();

    for (repeat = 0; repeat < repetitions; repeat++)
    {
        for (i = 0; i < queries; i++)
        {
            if (i % 2 == 0)
                snprintf(query, sizeof(query),
                         "STU%06d", n - (i % n));
            else
                strcpy(query, "STU999999");

            experimentLinearSearch(
                linearCopy, n, query, &linearComparisons);
        }
    }

    end = clock();

    linearTime =
        (double)(end - start) / CLOCKS_PER_SEC;

    start = clock();

    sortedIndex = experimentBuildIndex(
        data, n, &preparationComparisons);

    end = clock();

    preparationTime =
        (double)(end - start) / CLOCKS_PER_SEC;

    if (sortedIndex == NULL)
    {
        printf("Could not build binary search index.\n");

        free(data);
        free(linearCopy);
        free(insertionCopy);
        free(mergeCopy);
        free(temp);
        return;
    }

    start = clock();

    for (repeat = 0; repeat < repetitions; repeat++)
    {
        for (i = 0; i < queries; i++)
        {
            if (i % 2 == 0)
                snprintf(query, sizeof(query),
                         "STU%06d", n - (i % n));
            else
                strcpy(query, "STU999999");

            experimentBinarySearch(
                data, sortedIndex, n, query,
                &binaryComparisons);
        }
    }

    end = clock();

    binaryTime =
        (double)(end - start) / CLOCKS_PER_SEC;

    start = clock();

    experimentInsertionSort(
        insertionCopy, n, &insertionComparisons);

    end = clock();

    insertionTime =
        (double)(end - start) / CLOCKS_PER_SEC;

    start = clock();

    experimentMergeSort(
        mergeCopy, temp, 0, n - 1, &mergeComparisons);

    end = clock();

    mergeTime =
        (double)(end - start) / CLOCKS_PER_SEC;

    printf("\nSEARCH RESULTS\n");

    printf("Linear Search: %lld comparisons, %.6f seconds\n",
           linearComparisons, linearTime);

    printf("Binary Search: %lld comparisons, %.6f seconds\n",
           binaryComparisons, binaryTime);

    printf("\nBINARY SEARCH INDEX PREPARATION\n");

    printf("Index building comparisons: %lld\n",
           preparationComparisons);

    printf("Index building time: %.6f seconds\n",
           preparationTime);

    printf("\nSORTING RESULTS (BY ID)\n");

    printf("Insertion Sort: %lld comparisons, %.6f seconds\n",
           insertionComparisons, insertionTime);

    printf("Merge Sort: %lld comparisons, %.6f seconds\n",
           mergeComparisons, mergeTime);

    free(data);
    free(linearCopy);
    free(insertionCopy);
    free(mergeCopy);
    free(temp);
    free(sortedIndex);
}

void runSearchSortExperiment(void)
{
    printf("\n========== SEARCH AND SORT EXPERIMENT ==========\n");

    printf("Synthetic data will be used.\n");
    printf("The real student database will not be changed.\n");

    runExperimentForSize(100);
    runExperimentForSize(1000);
    runExperimentForSize(10000);

    printf("\nExperiment completed.\n");
}
