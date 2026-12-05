id, students[i].name, gpa);
    }
}}

void reportIncompleteGrades(void)
{
int i;

printf("\nINCOMPLETE GRADE REPORT\n");

for (i = 0; i < enrollmentCount; i++)
{
    if (enrollments[i].status == 1 && !isComplete(enrollments[i]))
    {
        printf("Student: %s | Course: %s | Semester: %s\n",
               enrollments[i].studentId,
               enrollments[i].courseCode,
               enrollments[i].semester);
    }
}}

void reportTopStudentsByDepartment(void)
{
char department[100];
int i;
int found = 0;
int bestIndex = -1;
float bestGPA = -1.0f;
float gpa;

printf("Enter Department: ");
scanf(" %99[^\n]", department);

for (i = 0; i < studentCount; i++)
{
    if (strcmp(students[i].department, department) != 0)
        continue;

    gpa = calculateCumulativeGPA(students[i].id);

    if (gpa > bestGPA)
    {
        bestGPA = gpa;
        bestIndex = i;
        found = 1;
    }
}

printf("\nTOP STUDENT IN %s\n", department);

if (!found || bestIndex == -1)
{
    printf("No students found in this department.\n");
    return;
}

printf("ID: %s\n", students[bestIndex].id);
printf("Name: %s\n", students[bestIndex].name);
printf("GPA: %.2f\n", bestGPA);}

void exportReportsToCSV(void)
{
FILE *file;
int i;

file = fopen("academic_report.csv", "w");

if (file == NULL)
{
    printf("Could not create CSV file.\n");
    return;
}

fprintf(file, "Student ID,Full Name,Department,Year,Status,Cumulative GPA\n");

for (i = 0; i < studentCount; i++)
{
    fprintf(file, "\"%s\",\"%s\",\"%s\",%d,%s,%.2f\n",
            students[i].id,
            students[i].name,
            students[i].department,
            students[i].year,
            students[i].active ? "Active" : "Inactive",
            calculateCumulativeGPA(students[i].id));
}

if (fclose(file) != 0)
{
    printf("Error closing CSV file.\n");
    return;
}

printf("Academic report exported to academic_report.csv\n");}
