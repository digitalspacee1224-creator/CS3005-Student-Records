#ifndef SEARCH_SORT_H
#define SEARCH_SORT_H

#include "student.h"

int linearSearchStudentById(const char *id);
int binarySearchStudentById(const char *id, int *sortedIndex);
int *buildStudentIdIndex(void);

void searchStudentsByName(const char *name);
void filterStudentsByDepartment(const char *department);
void filterStudentsByYear(int year);
void filterStudentsByStatus(int status);

void insertionSortStudentsById(void);
void mergeSortStudentsByName(void);
void sortStudentsByGPA(void);

void runSearchSortExperiment(void);

#endif

