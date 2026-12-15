#include <stdlib.h>
 
int** findFarmland(int** land, int landSize, int* landColSize, int* returnSize, int** returnColumnSizes) {
    int rows = landSize;
    int cols = landColSize[0];
     
    int capacity = 1000; 
    int** output = malloc(capacity * sizeof(int*));
    *returnColumnSizes = malloc(capacity * sizeof(int));
    *returnSize = 0;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) { 
            if (land[i][j] == 1) {
                int r2 = i;
                int c2 = j;
 
                while (r2 + 1 < rows && land[r2 + 1][j] == 1) {
                    r2++;
                } 
                while (c2 + 1 < cols && land[i][c2 + 1] == 1) {
                    c2++;
                }
 
                for (int r = i; r <= r2; r++) {
                    for (int c = j; c <= c2; c++) {
                        land[r][c] = 0;
                    }
                }
 
                if (*returnSize >= capacity) {
                    capacity *= 2;
                    output = realloc(output, capacity * sizeof(int*));
                    *returnColumnSizes = realloc(*returnColumnSizes, capacity * sizeof(int));
                }

                int* farm = malloc(4 * sizeof(int));
                farm[0] = i;
                farm[1] = j;
                farm[2] = r2;
                farm[3] = c2;

                output[*returnSize] = farm;
                (*returnColumnSizes)[*returnSize] = 4;
                (*returnSize)++;
            }
        }
    }

    return output;
}