#include <string.h>
 
char* replaceDigits(char* s) {
    if (!s) return s;
 
    int n = (int)strlen(s);

    for (int i = 1; i < n; i += 2) { 
        s[i] = (char)(s[i - 1] + (s[i] - '0'));
    }

    return s;
}