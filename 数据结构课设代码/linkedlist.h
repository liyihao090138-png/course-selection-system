#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include "record.h"

typedef struct Node {
    Record data;
    struct Node *next;
} Node;

extern Node *head;

void initList();
void insertRecord(Record r);
int deleteRecord(const char *studentId, const char *courseId);
int updateScore(const char *studentId, const char *courseId, int newScore);
Node* searchRecord(const char *studentId, const char *courseId);

void displayAll();
int countNodes();
int isDateBefore3Years(const char *dateStr);

void saveToCSV(const char *filename);
void loadFromCSV(const char *filename);

#endif
