#include <string.h>

/**
 * Encontra o primeiro índice 'i' tal que s[i] == s[len - 1 - i].
 * Retorna -1 se nenhuma coincidência for encontrada até o meio da string.
 */
int firstMatchingIndex(char* s) {
    if (!s || s[0] == '\0') {
        return -1;
    }

    int n = 0;
    while (s[n]) n++;

    int left = 0;
    int right = n - 1;

    while (left <= right) {
        if (s[left] == s[right]) {
            return left;
        }
        left++;
        right--;
    }

    return -1;
}