#include "linkedlist.h"
#include "hashtable.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Node *head = NULL;

void initList() {
    head = NULL;
}

void insertRecord(Record r) {
    Node *node;
    node = (Node *)malloc(sizeof(Node));
    node->data = r;
    node->next = head;
    head = node;
    hashInsert(r);
}

int deleteRecord(const char *studentId, const char *courseId) {
    Node *cur, *pre;
    cur = head;
    pre = NULL;

    while (cur != NULL) {
        if (strcmp(cur->data.studentId, studentId) == 0 &&
            strcmp(cur->data.courseId, courseId) == 0) {
            if (pre == NULL)
                head = cur->next;
            else
                pre->next = cur->next;
            free(cur);
            hashDelete(studentId, courseId);
            return 1;
        }
        pre = cur;
        cur = cur->next;
    }
    return 0;
}

int updateScore(const char *studentId, const char *courseId, int newScore) {
    Node *cur;
    cur = head;

    while (cur != NULL) {
        if (strcmp(cur->data.studentId, studentId) == 0 &&
            strcmp(cur->data.courseId, courseId) == 0) {
            cur->data.score = newScore;
            return 1;
        }
        cur = cur->next;
    }
    return 0;
}

Node* searchRecord(const char *studentId, const char *courseId) {
    Node *cur;
    cur = head;

    while (cur != NULL) {
        if (strcmp(cur->data.studentId, studentId) == 0 &&
            strcmp(cur->data.courseId, courseId) == 0)
            return cur;
        cur = cur->next;
    }
    return NULL;
}

void displayAll() {
    Node *cur;
    cur = head;

    if (cur == NULL) {
        printf("ÔÝÎÞ¼ÇÂ¼¡£\n");
        return;
    }

    while (cur != NULL) {
        printf("%s %s %s %s %.1f %d\n",
               cur->data.studentId,
               cur->data.name,
               cur->data.courseName,
               cur->data.college,
               cur->data.credit,
               cur->data.score);
        cur = cur->next;
    }
}

int countNodes() {
    int cnt = 0;
    Node *cur;
    cur = head;

    while (cur != NULL) {
        cnt++;
        cur = cur->next;
    }
    return cnt;
}

int isDateBefore3Years(const char *dateStr) {
    return strcmp(dateStr, "2023-01-01") < 0;
}

void saveToCSV(const char *filename) {
    FILE *fp;
    Node *cur;

    fp = fopen(filename, "w");
    if (fp == NULL)
        return;

    cur = head;
    while (cur != NULL) {
        fprintf(fp, "%s,%s,%s,%s,%s,%.1f,%s,%s,%d\n",
                cur->data.studentId,
                cur->data.name,
                cur->data.college,
                cur->data.courseId,
                cur->data.courseName,
                cur->data.credit,
                cur->data.semester,
                cur->data.selectDate,
                cur->data.score);
        cur = cur->next;
    }
    fclose(fp);
}

void loadFromCSV(const char *filename) {
    FILE *fp;
    char line[256];
    Record r;

    fp = fopen(filename, "r");
    if (fp == NULL)
        return;

    while (fgets(line, sizeof(line), fp)) {
        if (sscanf(line, "%[^,],%[^,],%[^,],%[^,],%[^,],%f,%[^,],%[^,],%d",
                   r.studentId,
                   r.name,
                   r.college,
                   r.courseId,
                   r.courseName,
                   &r.credit,
                   r.semester,
                   r.selectDate,
                   &r.score) == 9) {
            insertRecord(r);
        }
    }
    fclose(fp);
}
