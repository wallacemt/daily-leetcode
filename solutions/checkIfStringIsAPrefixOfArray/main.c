bool isPrefixString(char* s, char** words, int wordsSize) {
    int i = 0, n = strlen(s);
    for (int j = 0; j < wordsSize; j++) {
        for (int k = 0; words[j][k] != '\0'; k++) {
            if (i >= n || s[i++] != words[j][k])
                return false;
        }
        if (i == n) return true;
    }
    return false;
}