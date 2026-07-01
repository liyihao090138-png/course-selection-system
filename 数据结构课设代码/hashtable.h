#ifndef HASHTABLE_H
#define HASHTABLE_H

#include "record.h"

#define TABLE_SIZE 1009

typedef struct HashNode {
    Record data;
    struct HashNode *next;
} HashNode;

extern HashNode *hashTable[TABLE_SIZE];

void hashInit();
unsigned int hashFunc(const char *studentId, const char *courseId);
void hashInsert(Record r);
void hashDelete(const char *studentId, const char *courseId);

#endif
