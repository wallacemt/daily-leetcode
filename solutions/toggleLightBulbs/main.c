#include <stdlib.h>

/**
 * Alterna lâmpadas baseadas nos índices fornecidos e retorna quais ficaram acesas.
 * Note: O array retornado deve ser liberado pelo chamador.
 */
int* toggleLightBulbs(int* bulbs, int bulbsSize, int* returnSize) {
    if (bulbsSize == 0) {
        *returnSize = 0;
        return NULL;
    }
 
    int maxBulb = 0;
    for (int i = 0; i < bulbsSize; i++) {
        if (bulbs[i] > maxBulb) maxBulb = bulbs[i];
    }
 
    char* state = (char*)calloc(maxBulb, sizeof(char));
    if (!state) {
        *returnSize = 0;
        return NULL;
    }
 
    for (int i = 0; i < bulbsSize; i++) {
        // bulbs[i] - 1 converte para índice 0-based
        state[bulbs[i] - 1] ^= 1;
    }
 
    int* result = (int*)malloc(maxBulb * sizeof(int));
    if (!result) {
        free(state);
        *returnSize = 0;
        return NULL;
    }

    int count = 0;
    for (int i = 0; i < maxBulb; i++) {
        if (state[i] == 1) {
            result[count++] = i + 1; // Retorna para índice 1-based
        }
    }

    // 5. Otimizar o tamanho do array de retorno (opcional, mas boa prática)
    if (count == 0) {
        free(result);
        result = NULL;
    } else {
        result = (int*)realloc(result, count * sizeof(int));
    }

    free(state);
    *returnSize = count;
    return result;
}