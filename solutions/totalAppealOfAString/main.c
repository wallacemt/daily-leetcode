#include <string.h>

/**
 * Calcula a soma do apelo de todos os substrings.
 * O(n) tempo, O(1) espaço adicional.
 */
long long appealSum(char* s) {
    if (!s || s[0] == '\0') return 0;
 
    int lastPos[26] = {0};
    long long currentAppealSum = 0;
    long long totalAppeal = 0;

    for (int i = 0; s[i] != '\0'; i++) {
        int charIdx = s[i] - 'a';

        currentAppealSum += (i + 1) - lastPos[charIdx];
        
        totalAppeal += currentAppealSum;
         lastPos[charIdx] = i + 1;
    }

    return totalAppeal;
}