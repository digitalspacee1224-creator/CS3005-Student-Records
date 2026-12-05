#ifndef COURSE_H
#define COURSE_H

typedef struct {
    char code[20];
    char name[100];
    int credits;
    int capacity;
} Course;

extern Course *courses;
extern int courseCount;
extern int courseCapacity;

void addCourse(void);
void viewCourses(void);
void searchCourse(void);
void updateCourse(void);
void deleteCourse(void);
void freeCourses(void);

#endif
