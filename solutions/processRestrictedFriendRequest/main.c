#include <stdlib.h>
#include <stdbool.h>

/**
 * Encontra o representante do conjunto com compressão de caminho total.
 */
static int find(int* parent, int x) {
    if (parent[x] == x)
        return x;
    return parent[x] = find(parent, parent[x]);
}

/**
 * Processa pedidos de amizade respeitando restrições de não-conectividade.
 * Complexidade: O(Q * R * alpha(N)), onde Q = requestsSize, R = restrictionsSize.
 */
bool* friendRequests(int n, int** restrictions, int restrictionsSize,
                     int* restrictionsColSize, int** requests,
                     int requestsSize, int* requestsColSize,
                     int* returnSize) {
    
    int* parent = (int*)malloc(n * sizeof(int));
    int* rank = (int*)malloc(n * sizeof(int));
    bool* result = (bool*)malloc(requestsSize * sizeof(bool));
    
    if (!parent || !rank || !result) {
        free(parent); free(rank); free(result);
        return NULL;
    }

    for (int i = 0; i < n; i++) {
        parent[i] = i;
        rank[i] = 0;
    }

    for (int i = 0; i < requestsSize; i++) {
        int u = requests[i][0];
        int v = requests[i][1];
        
        int rootU = find(parent, u);
        int rootV = find(parent, v);

        if (rootU == rootV) {
            result[i] = true;
            continue;
        }

        bool canConnect = true;
        // Verifica se unir rootU e rootV viola alguma restrição
        for (int j = 0; j < restrictionsSize; j++) {
            int x = restrictions[j][0];
            int y = restrictions[j][1];
            
            int rootX = find(parent, x);
            int rootY = find(parent, y);

            if ((rootX == rootU && rootY == rootV) || 
                (rootX == rootV && rootY == rootU)) {
                canConnect = false;
                break;
            }
        }

        if (canConnect) {
            // Union by Rank
            if (rank[rootU] < rank[rootV]) {
                parent[rootU] = rootV;
            } else if (rank[rootU] > rank[rootV]) {
                parent[rootV] = rootU;
            } else {
                parent[rootV] = rootU;
                rank[rootU]++;
            }
            result[i] = true;
        } else {
            result[i] = false;
        }
    }

    *returnSize = requestsSize;
    free(parent);
    free(rank);
    return result;
}