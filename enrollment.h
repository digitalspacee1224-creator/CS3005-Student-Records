#ifndef ENROLLMENT_H
#define ENROLLMENT_H

typedef struct {
    char studentId[20];
    char courseCode[20];
    char semester[30];
    int status;
    float assignmentMark;
    float midtermMark;
    float finalMark;
    int assignmentSubmitted;
    int midtermSubmitted;
    int finalSubmitted;
    float assignmentWeight;
    float midtermWeight;
    float finalWeight;
} Enrollment;

extern Enrollment *enrollments;
extern int enrollmentCount;
extern int enrollmentCapacity;

void addEnrollment(void);
void viewEnrollments(void);
void searchEnrollment(void);
void updateEnrollmentStatus(void);
void withdrawEnrollment(void);
void freeEnrollments(void);

#endif
