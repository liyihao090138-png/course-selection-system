#ifndef RECORD_H
#define RECORD_H

typedef struct {
    char studentId[20];   // 学号
    char name[20];        // 姓名
    char college[30];     // 学院
    char courseId[20];    // 课程号
    char courseName[30];  // 课程名
    float credit;         // 学分
    char semester[20];    // 学期
    char selectDate[20];  // 选课日期
    int score;            // 成绩
} Record;

#endif
