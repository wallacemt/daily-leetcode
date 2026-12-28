#include <stdlib.h>

/**
 * Calcula o mínimo de lâmpadas adicionais para cobrir todos os pontos.
 * Assume-se que uma lâmpada nova cobre um intervalo de 3 posições.
 */
int minLights(int* lights, int lightsSize) {
    if (lightsSize <= 0) return 0;

    int n = lightsSize; 
    int* diff = (int*)calloc(n + 1, sizeof(int));
    if (!diff) return 0;

    for (int i = 0; i < n; i++) {
        int radius = lights[i];
        if (radius > 0) {
            int left = (i - radius < 0) ? 0 : (i - radius);
            int right = (i + radius >= n) ? n - 1 : (i + radius);
            diff[left]++;
            diff[right + 1]--;
        }
    } 
    int currentCoverage = 0;
    for (int i = 0; i < n; i++) {
        currentCoverage += diff[i];
        diff[i] = currentCoverage;
    }

    int extraLights = 0;
    for (int i = 0; i < n; ) {
        if (diff[i] == 0) { 
            extraLights++;
            i += 3; 
        } else {
            i++;
        }
    }

    free(diff);
    return extraLights;
}