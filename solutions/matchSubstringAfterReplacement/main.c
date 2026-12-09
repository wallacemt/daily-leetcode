#include <stdbool.h>
#include <string.h>
 
bool matchReplacement(char* s, char* sub, char** mappings, int mappingsSize, int* mappingsColSize) { 
    bool allowed[256][256];
    memset(allowed, 0, sizeof(allowed));

    for (int i = 0; i < mappingsSize; i++) {
        unsigned char oldChar = (unsigned char)mappings[i][0];
        unsigned char newChar = (unsigned char)mappings[i][1];
        allowed[oldChar][newChar] = true;
    }

    int n = (int)strlen(s);
    int m = (int)strlen(sub);

    if (m > n) return false;

    for (int i = 0; i <= n - m; i++) {
        bool possible = true;
        for (int j = 0; j < m; j++) {
            unsigned char target = (unsigned char)s[i + j];
            unsigned char original = (unsigned char)sub[j];
 
            if (target != original && !allowed[original][target]) {
                possible = false;
                break;
            }
        }
        if (possible) return true;
    }

    return false;
}