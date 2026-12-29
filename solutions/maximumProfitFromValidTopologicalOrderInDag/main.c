#include <stdlib.h>
#include <string.h>

// Memoização: mask é suficiente pois position = n - popcount(mask) + 1
static int solve(int mask, int n, int *pre, int *score, int *memo) {
    if (mask == 0) return 0;
    if (memo[mask] != -1) return memo[mask];

    // Calcula a posição atual baseada em quantos bits restam
    // __builtin_popcount é eficiente em arquiteturas modernas
    int position = n - __builtin_popcount(mask) + 1;
    
    int best = 0;
    int tempMask = mask;
    while (tempMask > 0) {
        // Pega o índice do bit menos significativo (LSB)
        int u = __builtin_ctz(tempMask);
        
        // Se algum pré-requisito de 'u' ainda está na máscara, não podemos fazer 'u' agora
        if (!(pre[u] & mask)) {
            int res = solve(mask ^ (1 << u), n, pre, score, memo);
            int currentProfit = score[u] * position + res;
            if (currentProfit > best) best = currentProfit;
        }
        
        // Limpa o LSB para a próxima iteração
        tempMask &= (tempMask - 1);
    }
    
    return memo[mask] = best;
}

int maxProfit(int n, int **edges, int edgesSize, int *edgesColSize,
              int *score, int scoreSize) {
    if (n <= 0) return 0;

    int pre[32] = {0};
    for (int i = 0; i < edgesSize; i++) {
        int u = edges[i][0];
        int v = edges[i][1];
        pre[v] |= (1 << u);
    }

    // Inicialização do memo com -1 (0 pode ser um lucro válido em alguns contextos)
    int memoSize = 1 << n;
    int *memo = (int *)malloc(memoSize * sizeof(int));
    if (!memo) return 0;
    memset(memo, -1, memoSize * sizeof(int));

    int answer = solve((1 << n) - 1, n, pre, score, memo);
    
    free(memo);
    return answer;
}