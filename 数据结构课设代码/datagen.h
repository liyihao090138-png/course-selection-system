#ifndef DATAGEN_H
#define DATAGEN_H

#include <stdlib.h>
#include <string.h>
#include <time.h>

const char *surnames[] = {
    "赵","钱","孙","李","周","吴","郑","王","冯","陈",
    "褚","卫","蒋","沈","韩","杨","朱","秦","尤","许"
};

const char *givenNames[] = {
    "伟","芳","娜","秀英","敏","静","丽","强","磊","军",
    "洋","勇","艳","杰","娟","涛","明","辉","超","鹏"
};

const char *courses[] = {
    "数据结构","C语言程序设计","计算机网络","操作系统",
    "数据库系统概论","软件工程","高等数学","线性代数",
    "概率论与数理统计","大学物理","人工智能导论",
    "Java程序设计","Python数据分析","编译原理","英语","体育"
};

static void initRand() {
    static int inited = 0;
    if (!inited) {
        srand((unsigned)time(NULL));
        inited = 1;
    }
}

void generateName(char *buf) {
    initRand();
    strcpy(buf, surnames[rand() % 20]);
    strcat(buf, givenNames[rand() % 20]);
}

void generateCourse(char *buf) {
    initRand();
    strcpy(buf, courses[rand() % 16]);
}

#endif
