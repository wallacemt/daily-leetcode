#include <stdlib.h>
#include <stdbool.h>

typedef struct {
    int* data;
    int size;
    int capacity;
} Vector;

static void initVector(Vector* v) {
    v->capacity = 4;
    v->size = 0;
    v->data = (int*)malloc(v->capacity * sizeof(int));
}

static void pushVector(Vector* v, int val) {
    if (v->size == v->capacity) {
        int newCap = v->capacity * 2;
        int* newData = (int*)realloc(v->data, newCap * sizeof(int));
        if (newData) {
            v->data = newData;
            v->capacity = newCap;
        }
    }
    v->data[v->size++] = val;
}

static void freeVector(Vector* v) {
    if (v->data) free(v->data);
}

static int* topoSort(Vector* graph, int* inDegree, int count, int* resultSize) {
    int* order = (int*)malloc(count * sizeof(int));
    int* queue = (int*)malloc(count * sizeof(int));
    int head = 0, tail = 0;

    for (int i = 0; i < count; i++) {
        if (inDegree[i] == 0) queue[tail++] = i;
    }

    int idx = 0;
    while (head < tail) {
        int curr = queue[head++];
        order[idx++] = curr;
        for (int i = 0; i < graph[curr].size; i++) {
            int neighbor = graph[curr].data[i];
            if (--inDegree[neighbor] == 0) {
                queue[tail++] = neighbor;
            }
        }
    }

    free(queue);
    if (idx == count) {
        *resultSize = count;
        return order;
    }
    free(order);
    *resultSize = 0;
    return NULL;
}

int* sortItems(int n, int m, int* group, int groupSize, int** beforeItems, int beforeItemsSize, int* beforeItemsColSize, int* returnSize) {
    int groupCount = m;
    for (int i = 0; i < n; i++) {
        if (group[i] == -1) group[i] = groupCount++;
    }

    Vector* itemGraph = (Vector*)malloc(n * sizeof(Vector));
    Vector* groupGraph = (Vector*)malloc(groupCount * sizeof(Vector));
    int* itemInDegree = (int*)calloc(n, sizeof(int));
    int* groupInDegree = (int*)calloc(groupCount, sizeof(int));

    for (int i = 0; i < n; i++) initVector(&itemGraph[i]);
    for (int i = 0; i < groupCount; i++) initVector(&groupGraph[i]);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < beforeItemsColSize[i]; j++) {
            int prev = beforeItems[i][j];
            pushVector(&itemGraph[prev], i);
            itemInDegree[i]++;
            if (group[prev] != group[i]) {
                pushVector(&groupGraph[group[prev]], group[i]);
                groupInDegree[group[i]]++;
            }
        }
    }

    int itemOrderSize = 0, groupOrderSize = 0;
    int* itemOrder = topoSort(itemGraph, itemInDegree, n, &itemOrderSize);
    int* groupOrder = topoSort(groupGraph, groupInDegree, groupCount, &groupOrderSize);

    if (!itemOrder || !groupOrder) {
        *returnSize = 0;
        goto cleanup;
    }

    Vector* itemsInGroup = (Vector*)malloc(groupCount * sizeof(Vector));
    for (int i = 0; i < groupCount; i++) initVector(&itemsInGroup[i]);

    // Agrupa os itens já respeitando a ordem topológica interna
    for (int i = 0; i < n; i++) {
        int item = itemOrder[i];
        pushVector(&itemsInGroup[group[item]], item);
    }

    int* result = (int*)malloc(n * sizeof(int));
    int resIdx = 0;
    for (int i = 0; i < groupOrderSize; i++) {
        int g = groupOrder[i];
        for (int j = 0; j < itemsInGroup[g].size; j++) {
            result[resIdx++] = itemsInGroup[g].data[j];
        }
    }
    *returnSize = n;

    for (int i = 0; i < groupCount; i++) freeVector(&itemsInGroup[i]);
    free(itemsInGroup);

cleanup:
    for (int i = 0; i < n; i++) freeVector(&itemGraph[i]);
    for (int i = 0; i < groupCount; i++) freeVector(&groupGraph[i]);
    free(itemGraph); free(groupGraph);
    free(itemInDegree); free(groupInDegree);
    if (itemOrder) free(itemOrder);
    if (groupOrder) free(groupOrder);

    return (*returnSize == n) ? result : NULL;
}