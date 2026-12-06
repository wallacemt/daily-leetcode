int** validArrangement(int** pairs, int pairsSize, int* pairsColSize, int* returnSize, int** returnColumnSizes) {
    int n = pairsSize;
    int* x = (int*)malloc(2 * n * sizeof(int));
    int* c = (int*)malloc(2 * n * sizeof(int));
    int m = 0;

    {
        int* a = (int*)malloc(1048576 * sizeof(int));
        int* b = (int*)malloc(1048576 * sizeof(int));
        memset(b, -1, 1048576 * sizeof(int));
        for (int i = 0; i < 2 * n; i++) {
            int k = pairs[i / 2][i % 2];
            unsigned int j = ((unsigned int)k * 2654435761u) >> 12;
            while (b[j] != -1 && a[j] != k) {
                j = (j + 1) & 1048575;
            }
            if (b[j] == -1) {
                a[j] = k;
                b[j] = m;
                c[m] = k;
                m++;
            }
            x[i] = b[j];
        }
        free(a);
        free(b);
    }

    int* y = (int*)malloc(m * sizeof(int));
    int* z = (int*)calloc(m, sizeof(int));
    int* p = (int*)malloc(n * sizeof(int));
    memset(y, -1, m * sizeof(int));
    for (int i = 0; i < n; i++) {
        p[i] = y[x[2 * i]];
        y[x[2 * i]] = i;
        z[x[2 * i]]++;
        z[x[2 * i + 1]]--;
    }

    int* r = (int*)malloc((n + 1) * sizeof(int));
    int* s = (int*)malloc((n + 1) * sizeof(int));
    int q = 1;
    int k = 0;
    r[0] = x[0];
    for (int i = 0; i < m; i++) {
        if (z[i] == 1) {
            r[0] = i;
            break;
        }
    }

    while (q > 0) {
        int i = r[q - 1];
        if (y[i] != -1) {
            int j = y[i];
            y[i] = p[j];
            r[q++] = x[2 * j + 1];
        } else {
            s[k++] = r[--q];
        }
    }

    int** a = (int**)malloc(n * sizeof(int*));
    *returnColumnSizes = (int*)malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) {
        a[i] = (int*)malloc(2 * sizeof(int));
        a[i][0] = c[s[k - 1 - i]];
        a[i][1] = c[s[k - 2 - i]];
        (*returnColumnSizes)[i] = 2;
    }
    *returnSize = n;
    return a;
}