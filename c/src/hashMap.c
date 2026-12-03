#include <stdlib.h>
#include <string.h>
#include "utils.h"

// privet constructor - user wont need to make a node
void setNode(struct node *node, char *key, int *value) {
    node->key = key;
    node->value = value;
    node->next = NULL;
    return;
}

// public constructor
void initializeHashMap(struct hashMap *mp) {
    mp->capacity = 100;
    mp->numOfElements = 0;
    mp->arr = (struct node **)malloc(sizeof(struct node *) * mp->capacity);
    return;
}

int hashFunction(struct hashMap *mp, char *key) {
    int bucketIndex;
    int sum = 0, factor = 31;
    for (unsigned long i = 0; i < strlen(key); i++) {
        sum = ((sum % mp->capacity) + (((int)key[i]) * factor) % mp->capacity) % mp->capacity;
        factor = ((factor % __INT16_MAX__) * (31 % __INT16_MAX__)) % __INT16_MAX__;
    }
    bucketIndex = sum;
    return bucketIndex;
}

void insert(struct hashMap *mp, char *key, int *value) {
    int bucketIndex = hashFunction(mp, key);
    struct node *newNode = (struct node *)malloc(sizeof(struct node));
    setNode(newNode, key, value);
    if (mp->arr[bucketIndex] == NULL) {
        mp->arr[bucketIndex] = newNode;
    } else {
        newNode->next = mp->arr[bucketIndex];
        mp->arr[bucketIndex] = newNode;
    }
    return;
}

void delete(struct hashMap *mp, char *key) {
    int bucketIndex = hashFunction(mp, key);
    struct node *prevNode = NULL;
    struct node *currNode = mp->arr[bucketIndex];
    while (currNode != NULL) {
        if (strcmp(key, currNode->key) == 0) {
            if (currNode == mp->arr[bucketIndex]) {
                mp->arr[bucketIndex] = currNode->next;
            } else {
                prevNode->next = currNode->next;
            }
            free(currNode);
            break;
        }
        prevNode = currNode;
        currNode = currNode->next;
    }
    return;
}

int *search(struct hashMap *mp, char *key) {

  int bucketIndex = hashFunction(mp, key);
    struct node *bucketHead = mp->arr[bucketIndex];
    while (bucketHead != NULL) {
        if (bucketHead->key == key) {
            return bucketHead->value;
        }
        bucketHead = bucketHead->next;
    }
    return NULL;
}

int compDesc(const void *a, const void *b) {
    int x = *(const int *)a;
    int y = *(const int *)b;

    if (x < y)
        return 1;
    if (x > y)
        return -1;
    return 0;
}
int compAsend(const void *a, const void *b) {
    int x = *(const int *)a;
    int y = *(const int *)b;

    if (x < y)
        return -1;
    if (x > y)
        return 1;
    return 0;
}

node *sort(struct hashMap *mp, enum SortOrder order) {

    node *entryArray = malloc(mp->numOfElements * sizeof(node));
    int index = 0;

    for (int i = 0; i < mp->capacity; i++) {
        node *currentNode = mp->arr[i];
        while (currentNode != NULL) {
            entryArray[index].key = currentNode->key;
            entryArray[index].value = currentNode->value;
            index++;
            currentNode = currentNode->next;
        }
    }

    switch (order) {
    case ASCENDING:
        qsort(entryArray, mp->numOfElements, sizeof(node), compAsend);
        break;
    case DESCENDING:
        qsort(entryArray, mp->numOfElements, sizeof(node), compDesc);
        break;
    }
    return entryArray;
}
