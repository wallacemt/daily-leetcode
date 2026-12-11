#include <stdbool.h>
#include <string.h>
 
bool canMakeSubsequence(char* s, char* t) {
    if (!s || !t) return false;

    int i = 0, j = 0;
    int n = (int)strlen(s);
    
    // Se s for vazia, só é verdade se t também for (tratado pelo loop)
    if (n == 0) return t[0] == '\0';

    for (int k = 0; t[k] != '\0'; k++) {
        char ch = t[k];

        if (ch == s[i]) {
            i++;
            if (i == n) return true;

            if (j < i) {
                j = i;
                continue;
            }
        } else if (i == j) {
            j++;
            if (j == n) return true;
            continue;
        }

        if (ch == s[j]) {
            j++;
            if (j == n) return true;
        }
    }

    return false;
}