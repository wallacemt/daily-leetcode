#include <string.h>
#include <stdbool.h>

/**
 * Retorna a k-ésima string distinta no array.
 * Se não houver k strings distintas, retorna uma string vazia.
 */
char* kthDistinct(char** arr, int arrSize, int k) {
    if (arr == NULL || arrSize == 0) return "";

    for (int i = 0; i < arrSize; i++) {
        bool isDistinct = true;
 
        for (int j = 0; j < arrSize; j++) {
            if (i != j && strcmp(arr[i], arr[j]) == 0) {
                isDistinct = false;
                break;
            }
        }

        if (isDistinct) {
            k--;
            if (k == 0) {
                return arr[i];
            }
        }
    }

    return "";
}