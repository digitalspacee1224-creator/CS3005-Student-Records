#ifndef STUDENT_H
#define STUDENT_H

typedef struct {
    char id[20];
    char name[100];
    char department[100];
    int year;
    char email[100];
    int active;
} Student;

void addStudent(void);
void viewStudents(void);
void searchStudent(void);
void updateStudent(void);
void deleteStudent(void);
void changeStudentStatus(void);

#endif
