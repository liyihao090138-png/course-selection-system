#include "hashtable.h"
#include <string.h>
#include <stdlib.h>

HashNode *hashTable[TABLE_SIZE] = {NULL};

void hashInit() {
    int i;
    for (i = 0; i < TABLE_SIZE; i++) {
        hashTable[i] = NULL;
    }
}

unsigned int hashFunc(const char *studentId, const char *courseId) {
    unsigned int h = 0;
    while (*studentId)
        h = h * 31 + (*studentId++);
    while (*courseId)
        h = h * 31 + (*courseId++);
    return h % TABLE_SIZE;
}

void hashInsert(Record r) {
    unsigned int h;
    HashNode *node;

    h = hashFunc(r.studentId, r.courseId);
    node = (HashNode *)malloc(sizeof(HashNode));
    node->data = r;
    node->next = hashTable[h];
    hashTable[h] = node;
}

void hashDelete(const char *studentId, const char *courseId) {
    unsigned int h;
    HashNode *cur, *pre;

    h = hashFunc(studentId, courseId);
    cur = hashTable[h];
    pre = NULL;

    while (cur != NULL) {
        if (strcmp(cur->data.studentId, studentId) == 0 &&
            strcmp(cur->data.courseId, courseId) == 0) {
            if (pre == NULL)
                hashTable[h] = cur->next;
            else
                pre->next = cur->next;
            free(cur);
            return;
        }
        pre = cur;
        cur = cur->next;
    }
}
