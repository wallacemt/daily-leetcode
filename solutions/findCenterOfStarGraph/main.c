/**
 * Em um grafo em estrela, o nó central aparece em todas as arestas.
 * Portanto, o centro é o nó comum entre as duas primeiras arestas.
 */
int findCenter(int** edges, int edgesSize, int* edgesColSize) {
    int u1 = edges[0][0];
    int v1 = edges[0][1];
    int u2 = edges[1][0];
    int v2 = edges[1][1];

    if (u1 == u2 || u1 == v2) {
        return u1;
    }
    
    return v1;
}