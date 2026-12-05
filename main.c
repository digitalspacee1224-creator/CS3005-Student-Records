#include <stdio.h>
#include <stdlib.h>
#include "student.h"
#include "course.h"
#include "enrollment.h"
#include "grades.h"
#include "transcript.h"
#include "reports.h"
#include "search_sort.h"
#include "persistence.h"

void displayMenu(void)
{
    printf("\n========== STUDENT RECORDS SYSTEM ==========\n");
    printf("1. Add Student\n");
    printf("2. View Students\n");
    printf("3. Search Student\n");
    printf("4. Update Student\n");
    printf("5. Delete Student\n");
    printf("6. Change Student Status\n");
    printf("7. Add Course\n");
    printf("8. View Courses\n");
    printf("9. Search Course\n");
    printf("10. Update Course\n");
    printf("11. Delete Course\n");
    printf("12. Add Enrollment\n");
    printf("13. View Enrollments\n");
    printf("14. Search Enrollment\n");
    printf("15. Withdraw Enrollment\n");
    printf("16. Enter Grades\n");
    printf("17. Display Grades\n");
    printf("18. Display Transcript\n");
    printf("19. Display Student GPA\n");
    printf("20. Academic Reports\n");
    printf("21. Search and Sort\n");
    printf("22. Save Database\n");
    printf("23. Load Database\n");
    printf("0. Exit\n");
    printf("Select an option: ");
}

void academicReportsMenu(void)
{
    int choice;

    printf("\n========== ACADEMIC REPORTS ==========\n");
    printf("1. Student Counts\n");
    printf("2. Course Capacity\n");
    printf("3. Course Statistics\n");
    printf("4. Pass and Fail Report\n");
    printf("5. Students Below GPA\n");
    printf("6. Incomplete Grades\n");
    printf("7. Top Students by Department\n");
    printf("8. Export Reports to CSV\n");
    printf("0. Back\n");
    printf("Select an option: ");

    if (scanf("%d", &choice) != 1)
        return;

    switch (choice)
    {
        case 1: reportStudentCounts(); break;
        case 2: reportCourseCapacity(); break;
        case 3: reportCourseStatistics(); break;
        case 4: reportPassFail(); break;
        case 5: reportStudentsBelowGPA(); break;
        case 6: reportIncompleteGrades(); break;
        case 7: reportTopStudentsByDepartment(); break;
        case 8: exportReportsToCSV(); break;
        case 0: break;
        default: printf("Invalid option.\n");
    }
}

void searchSortMenu(void)
{
    int choice;
    char id[20];
    char name[100];
    char department[100];
    int year;

    printf("\n========== SEARCH AND SORT ==========\n");
    printf("1. Linear Search by ID\n");
    printf("2. Binary Search by ID\n");
    printf("3. Search by Name\n");
    printf("4. Filter by Department\n");
    printf("5. Filter by Year\n");
    printf("6. Sort by ID\n");
    printf("7. Sort by Name\n");
    printf("8. Sort by GPA\n");
    printf("0. Back\n");
    printf("Select an option: ");

    if (scanf("%d", &choice) != 1)
        return;

    switch (choice)
    {
        case 1:
        {
            printf("Enter Student ID: ");
            scanf("%19s", id);
            int index = linearSearchStudentById(id);
            if (index >= 0)
                printf("Found: %s\n", students[index].name);
            else
                printf("Student not found.\n");
            break;
        }

        case 2:
        {
            printf("Enter Student ID: ");
            scanf("%19s", id);
            int *index = buildStudentIdIndex();
            int result = binarySearchStudentById(id, index);
            if (result >= 0)
                printf("Found: %s\n", students[result].name);
            else
                printf("Student not found.\n");
            free(index);
            break;
        }

        case 3:
            printf("Enter name or part of name: ");
            scanf(" %99[^\n]", name);
            searchStudentsByName(name);
            break;

        case 4:
            printf("Enter department: ");
            scanf(" %99[^\n]", department);
            filterStudentsByDepartment(department);
            break;

        case 5:
            printf("Enter year: ");
            if (scanf("%d", &year) == 1)
                filterStudentsByYear(year);
            break;

        case 6:
            insertionSortStudentsById();
            viewStudents();
            break;

        case 7:
            mergeSortStudentsByName();
            viewStudents();
            break;

        case 8:
            sortStudentsByGPA();
            viewStudents();
            break;

        case 0:
            break;

        default:
            printf("Invalid option.\n");
    }
}

int main(void)
{
    int choice;

    loadDatabase("database.txt");

    do
    {
        displayMenu();

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input.\n");
            break;
        }

        switch (choice)
        {
            case 1: addStudent(); break;
            case 2: viewStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: changeStudentStatus(); break;
            case 7: addCourse(); break;
            case 8: viewCourses(); break;
            case 9: searchCourse(); break;
            case 10: updateCourse(); break;
            case 11: deleteCourse(); break;
            case 12: addEnrollment(); break;
            case 13: viewEnrollments(); break;
            case 14: searchEnrollment(); break;
            case 15: withdrawEnrollment(); break;
            case 16: enterGrades(); break;
            case 17: displayGrades(); break;
            case 18: displayTranscript(); break;
            case 19: displayStudentGPA(); break;
            case 20: academicReportsMenu(); break;
            case 21: searchSortMenu(); break;
            case 22: saveDatabase("database.txt"); break;
            case 23: loadDatabase("database.txt"); break;
            case 0:
                if (databaseHasUnsavedChanges())
                    saveDatabase("database.txt");
                break;
            default:
                printf("Invalid option.\n");
        }

    } while (choice != 0);

    freeStudents();
    freeCourses();
    freeEnrollments();

    printf("Program closed.\n");

    return 0;
}
