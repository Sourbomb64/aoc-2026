#ifndef UTILS_H
#define UTILS_H

typedef struct node {
    char *key;
    int *value;
    struct node *next;
} node;

typedef struct hashMap {
    int numOfElements, capacity;
    struct node **arr;
} hashMap;

enum SortOrder { ASCENDING, DESCENDING };

void initializeHashMap(hashMap *mp);
void insert(hashMap *mp, char *key, int *value);
void delete (hashMap *mp, char *key);
int *search(hashMap *mp, char *key);
node *sort(hashMap *mp, enum SortOrder order);

#endif // UTILS_H
